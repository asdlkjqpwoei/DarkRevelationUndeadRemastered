#include "Behavior.h"
#include "Desktop.h"
#include "Symbols.h"
#include <objidl.h>
#include <gdiplus.h>
#include <cmath>
#include <functional>
#include <cstring>

void Engine::DrawShortcut(GameValue Context, GameValue Slot, GameValue X, GameValue Y)
{
	static constexpr std::array<int, 5> Actions = {Digit9, Hash, Digit0, Star, Digit3};
	const Wide Label = Host.Bindings.Hint(Actions.at(Slot), Host.ControllerHints);
	DrawingContextLogic::DrawStyledText(*this, Context, Intern(L"\ue100" + Label), X + 7, Y, 17, 0, 0xffdf88);
}

void Engine::DrawStartup(GameValue Prompt)
{
	Presentation& Video = Host.Video;

	if (!Video.IsDetailed())
	{
		return;
	}

	if (!StartupCover)
	{
		StartupCover = LoadPicture(GameResource::StartupCoverPath);
	}

	if (!StartupCover || StartupCover->Width != 240 || StartupCover->Height != 320)
	{
		return;
	}

	// Only replace the presentation of the missing logos. The logical canvas, keys and loading order stay intact.
	Video.Track({});
	Video.Solid(0, 0, 240, 320, 0xff000000);
	Video.DrawTexture(0, 0, *StartupCover, {0, 0, 0, 240, 320, 0});
	constexpr int Divider = LayoutRules::StartupDividerY;
	constexpr int FadeStart = LayoutRules::StartupShadeY;
	constexpr int FadeEnd = Divider + 12;

	for (int Row = FadeStart; Row < FadeEnd; ++Row)
	{
		const uint32_t Opacity = uint32_t(255 * (Row - FadeStart) / (FadeEnd - FadeStart));
		Video.Solid(0, Row, 240, 1, (Opacity << 24) | Palette::StartupShadow);
	}

	Video.Solid(0, FadeEnd, 240, 320 - FadeEnd, 0xff000000 | Palette::StartupShadow);
	Video.Solid(23, Divider, 90, 1, 0xff000000 | Palette::StartupLine);
	Video.Solid(127, Divider, 90, 1, 0xff000000 | Palette::StartupLine);

	for (int Row = -3; Row <= 3; ++Row)
	{
		const int Half = 3 - std::abs(Row);
		Video.Solid(120 - Half, Divider + Row, 1 + 2 * Half, 1, 0xff000000 | Palette::StartupGold);
	}

	if (Field(Prompt, FieldId::SoundPromptSelection) == 1)
	{
		DrawStartupText(GameText::StartupQuestion,
			120,
			LayoutRules::StartupTitleY,
			LayoutRules::StartupTitleHeight,
			220,
			Palette::StartupPaper);
		DrawStartupChoice(120 - LayoutRules::StartupChoiceOffset, Confirm, GameText::StartupEnable);
		DrawStartupChoice(120 + LayoutRules::StartupChoiceOffset, Back, GameText::StartupMute);
	}
	else
	{
		const Wide Caption = ToString(Field(Prompt, FieldId::SoundPromptCaption));
		DrawStartupText(
			Caption, 120, LayoutRules::StartupTitleY, LayoutRules::StartupTitleHeight, 220, Palette::StartupPaper);
		constexpr int LastGroup = 6;
		const int Groups = std::clamp(int(Field(Prompt, FieldId::SoundPromptAnimationTicks)), 0, LastGroup);
		Video.Solid(24, LayoutRules::StartupChoicesY + 9, 192, 2, 0xff000000 | Palette::StartupKey);
		Video.Solid(
			24, LayoutRules::StartupChoicesY + 9, 192 * Groups / LastGroup, 2, 0xff000000 | Palette::StartupGold);
	}
}

Wide Engine::ExpandHints(const Wide& Line, bool Controller) const
{
	static constexpr std::array<int, 16> Actions = {
		Up, Down, Left, Right, Attack, Confirm, Back, FastForward, Skip, Digit7, Digit3, Digit9, Hash, Digit0, Star, 0};
	Wide Expanded;

	for (wchar_t Letter : Line)
	{
		const size_t Token = size_t(Letter) - 0xe000;

		if (Token >= Actions.size())
		{
			Expanded += Letter;
		}
		else if (Actions[Token])
		{
			Expanded += Host.Bindings.Hint(Actions[Token], Controller);
		}
		else if (Controller && Host.Bindings.Hint(Up, true) == GameText::DpadUp &&
			Host.Bindings.Lookup(426, false) == Up)
		{
			Expanded += GameText::LeftStickAndDpad;
		}
		else
		{
			for (int Direction : {Up, Left, Down, Right})
			{
				Expanded += Host.Bindings.Hint(Direction, Controller);
			}
		}
	}

	return Expanded;
}

static int Advance(wchar_t Letter, int Height)
{
	return Letter < 128 ? Height / 2 : Height;
}

static void Anchor(int& X, int& Y, int Flags, int Width, int Height)
{
	X -= (Flags & 8) ? Width : (Flags & 1) ? Width / 2 : 0;
	Y -= (Flags & 32) ? Height : (Flags & 2) ? Height / 2 : (Flags & 64) ? Height - 2 : 0;
}

static uint32_t Merge(uint32_t Output, uint32_t Input)
{
	uint32_t Alpha = Input >> 24;

	if (Alpha == 255)
	{
		return Input;
	}

	if (!Alpha)
	{
		return Output;
	}

	uint32_t RedBlue = (((Input & 0xff00ff) * Alpha + (Output & 0xff00ff) * (256 - Alpha)) >> 8) & 0xff00ff;
	uint32_t Green = (((Input & 0xff00) * Alpha + (Output & 0xff00) * (256 - Alpha)) >> 8) & 0xff00;
	return 0xff000000 | RedBlue | Green;
}

static void Put(Presentation* Display, Bitmap& Target, const BrushState& State, int X, int Y, uint32_t Color)
{
	if (X >= State.X && X < State.Right && Y >= State.Y && Y < State.Bottom)
	{
		uint32_t& Dest = Target.Pixels[size_t(Y) * Target.Width + X];
		Dest = Merge(Dest, Color);
	}

	if (Display)
	{
		const BrushState Sample = Display->SampleBounds();

		if (X >= Sample.X && X < Sample.Right && Y >= Sample.Y && Y < Sample.Bottom)
		{
			Display->Solid(X, Y, 1, 1, Color);
		}
	}
}

static void Segment(
	Presentation* Display, Bitmap& Target, const BrushState& State, int X, int Y, int EndX, int EndY, uint32_t Color)
{
	int DX = std::abs(EndX - X), DY = -std::abs(EndY - Y);
	int StepX = X < EndX ? 1 : -1, StepY = Y < EndY ? 1 : -1;
	int Error = DX + DY;

	for (int Limit = 0; Limit < 65536; ++Limit)
	{
		Put(Display, Target, State, X, Y, Color);

		if (X == EndX && Y == EndY)
		{
			break;
		}

		int Double = 2 * Error;

		if (Double >= DY)
		{
			Error += DY;
			X += StepX;
		}

		if (Double <= DX)
		{
			Error += DX;
			Y += StepY;
		}
	}
}

static void Blit(Presentation& Video,
	Presentation* Display,
	Bitmap& Target,
	const BrushState& Clip,
	const Bitmap& Source,
	GameValue Texture,
	int SX,
	int SY,
	int W,
	int H,
	int Rotation,
	int X,
	int Y,
	int Flags)
{
	int DW = (Rotation & 4) ? H : W;
	int DH = (Rotation & 4) ? W : H;
	Anchor(X, Y, Flags, DW, DH);

	if (Video.Recording(Source))
	{
		Video.Place(X, Y);
	}

	const BrushState Sample = Display ? Display->SampleBounds() : Clip;
	const bool Cached =
		Display && Display->IsDetailed() && Source.Immutable && W > 0 && H > 0 && int64_t(W) * H <= 512 * 512;
	const BrushState& Read = Cached ? Clip : Sample;
	const int Top = std::max(Y, Read.Y), Left = std::max(X, Read.X);
	const int Right = std::min(X + DW, Read.Right), Bottom = std::min(Y + DH, Read.Bottom);

	if (Cached && X < Sample.Right && X + DW > Sample.X && Y < Sample.Bottom && Y + DH > Sample.Y)
	{
		Display->DrawTexture(X, Y, Source, {Texture, SX, SY, W, H, Rotation});
	}

	if (Right <= Left || Bottom <= Top)
	{
		return;
	}

	std::vector<uint32_t> Patch;

	if (Display && !Cached)
	{
		Patch.resize(size_t(Right - Left) * (Bottom - Top));
	}

	for (int Row = Top; Row < Bottom; ++Row)
	{
		uint32_t* Dest =
			Row >= Clip.Y && Row < Clip.Bottom ? Target.Pixels.data() + size_t(Row) * Target.Width : nullptr;

		for (int Col = Left; Col < Right; ++Col)
		{
			const int U = (Rotation & 4) ? Row - Y : Col - X;
			const int V = (Rotation & 4) ? Col - X : Row - Y;
			const int SourceX = SX + ((Rotation & 2) ? W - 1 - U : U);
			const int SourceY = SY + ((Rotation & 1) ? H - 1 - V : V);

			if (SourceX >= 0 && SourceX < Source.Width && SourceY >= 0 && SourceY < Source.Height)
			{
				const uint32_t Pixel = Source.Pixels[size_t(SourceY) * Source.Width + SourceX];

				if (Dest && Col >= Clip.X && Col < Clip.Right)
				{
					Dest[Col] = Merge(Dest[Col], Pixel);
				}

				if (!Patch.empty())
				{
					Patch[size_t(Row - Top) * (Right - Left) + Col - Left] = Pixel;
				}
			}
		}
	}

	if (!Patch.empty())
	{
		const bool Whole = Left == X && Top == Y && Right - Left == DW && Bottom - Top == DH;
		const SpriteRegion Region{Whole ? Texture : 0, SX, SY, W, H, Rotation};
		Display->DrawSpriteRegion(Left, Top, Right - Left, Bottom - Top, Patch, Region);
	}
}

GameValue Engine::BitmapContext(GameValue Image)
{
	Object& BitmapObject = Resolve(Image);
	BitmapObject.Picture->Immutable = false;
	BitmapObject.Picture->Artwork.reset();
	GameValue Ref = New(Kind::Graphics);
	Object& Context = Resolve(Ref);
	Context.Picture = BitmapObject.Picture;
	Context.Brush = {0, 0, BitmapObject.Picture->Width, BitmapObject.Picture->Height, 0, DefaultFont};
	return Ref;
}

GameValue Engine::BitmapHeight(GameValue Image)
{
	return Resolve(Image).Picture->Height;
}

GameValue Engine::BitmapWidth(GameValue Image)
{
	return Resolve(Image).Picture->Width;
}

GameValue Engine::BrushFont(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.Font;
}

void Engine::ChangeClip(
	GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight, bool Reset)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	TrackDraw(Target, State);
	const int X = int(OriginX), Y = int(OriginY), Width = int(BoxWidth), Height = int(BoxHeight);
	State.X = std::clamp(X, Reset ? 0 : State.X, Reset ? Target.Width : State.Right);
	State.Y = std::clamp(Y, Reset ? 0 : State.Y, Reset ? Target.Height : State.Bottom);
	State.Right = std::clamp(X + Width, State.X, Reset ? Target.Width : State.Right);
	State.Bottom = std::clamp(Y + Height, State.Y, Reset ? Target.Height : State.Bottom);
}

GameValue Engine::CharacterWidth(GameValue Font, GameValue Character)
{
	const int Height = int(FontHeight(Font));
	const wchar_t Symbol = wchar_t(Character);

	if (Symbol < 0xe000 || Symbol >= 0xe010)
	{
		return Advance(Symbol, Height);
	}
	// Both devices share the same pre-wrapped dialogue. Reserve the wider binding to permit live switching.
	int Maximum = 0;

	for (bool Controller : {false, true})
	{
		int Width = 0;

		for (wchar_t Letter : ExpandHints(Wide(1, Symbol), Controller))
		{
			Width += Advance(Letter, Height);
		}

		Maximum = std::max(Maximum, Width);
	}

	return Maximum;
}

GameValue Engine::ClipHeight(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.Bottom - State.Y;
}

GameValue Engine::ClipWidth(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.Right - State.X;
}

GameValue Engine::ClipX(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.X;
}

GameValue Engine::ClipY(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.Y;
}

GameValue Engine::CreateBitmap(GameValue RequestedWidth, GameValue RequestedHeight)
{
	GameValue Ref = New(Kind::Image);
	Object& BitmapObject = Resolve(Ref);
	int Width = int(RequestedWidth), Height = int(RequestedHeight);

	if (Width < 1 || Width > 4096 || Height < 1 || Height > 4096)
	{
		Fail(Kind::IllegalArgumentException);
	}

	BitmapObject.Picture =
		std::make_shared<Bitmap>(Width, Height, std::vector<uint32_t>(size_t(Width) * Height, 0xffffffff));
	return Ref;
}

void Engine::DrawImage(GameValue ContextId, GameValue Image, GameValue AnchorX, GameValue AnchorY, GameValue Alignment)
{
	DrawTransformedImage(ContextId, Image, AnchorX, AnchorY, Alignment, 0);
}

void Engine::DrawLine(GameValue ContextId, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const uint32_t Color = State.Color | 0xff000000;
	Segment(Display, Target, State, int(StartX), int(StartY), int(EndX), int(EndY), Color);
}

void Engine::DrawRectangle(
	GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const uint32_t Color = State.Color | 0xff000000;
	const int X = int(OriginX), Y = int(OriginY), Width = int(BoxWidth), Height = int(BoxHeight);
	Segment(Display, Target, State, X, Y, X + Width, Y, Color);
	Segment(Display, Target, State, X, Y + Height, X + Width, Y + Height, Color);
	Segment(Display, Target, State, X, Y, X, Y + Height, Color);
	Segment(Display, Target, State, X + Width, Y, X + Width, Y + Height, Color);
}

void Engine::DrawRegion(GameValue ContextId,
	GameValue Image,
	GameValue SourceX,
	GameValue SourceY,
	GameValue Width,
	GameValue Height,
	GameValue Transform,
	GameValue AnchorX,
	GameValue AnchorY,
	GameValue Alignment)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const Bitmap& Source = *Resolve(Image).Picture;
	Blit(Host.Video,
		Display,
		Target,
		State,
		Source,
		Image,
		int(SourceX),
		int(SourceY),
		int(Width),
		int(Height),
		int(Transform),
		int(AnchorX),
		int(AnchorY),
		int(Alignment));
}

void Engine::DrawTextLine(
	GameValue ContextId, GameValue Caption, GameValue AnchorX, GameValue AnchorY, GameValue Alignment)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	Wide Line = ToString(Caption);
	int Height = int(Resolve(State.Font).Scalar);

	if (!Line.empty() && Line.front() == L'\ue100')
	{
		Line.erase(0, 1);
		Height = std::min(Height, Line.size() > 3 ? Rendering::LongHintHeight : Rendering::ShortHintHeight);
	}
	else
	{
		Line = ExpandHints(Line, Host.ControllerHints);
	}

	int Width = 0, X = int(AnchorX), Y = int(AnchorY);

	for (wchar_t Letter : Line)
	{
		Width += Advance(Letter, Height);
	}

	Anchor(X, Y, int(Alignment), Width, Height);
	const BrushState Sample = Display ? Display->SampleBounds() : State;

	for (wchar_t Letter : Line)
	{
		if (X >= Sample.Right)
		{
			break;
		}

		if (X + Height >= Sample.X && Y < Sample.Bottom && Y + Height > Sample.Y && Letter > L' ')
		{
			const Glyph& Symbol = FontGlyph(Height, Letter);
			const bool Detailed = Display && Display->IsDetailed();

			if (Detailed)
			{
				Display->Letter(X, Y, FontGlyph(Height * Display->Scale(), Letter, true), State.Color);
			}

			for (int Row = 0; Row < Symbol.Height; ++Row)
			{
				for (int Col = 0; Col < Symbol.Width; ++Col)
				{
					uint8_t Coverage = Symbol.Mask[size_t(Row) * Symbol.Width + Col];

					if (Coverage)
					{
						Put(Detailed ? nullptr : Display,
							Target,
							State,
							X + Col,
							Y + Row,
							State.Color | (uint32_t(Coverage) << 24));
					}
				}
			}
		}

		X += Advance(Letter, Height);
	}
}

void Engine::DrawTransformedImage(
	GameValue ContextId, GameValue Image, GameValue AnchorX, GameValue AnchorY, GameValue Alignment, GameValue Flags)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const Bitmap& Source = *Resolve(Image).Picture;
	const int Mode = int(Flags);
	int Rotation = (Mode & 0xfff) == 90 ? 6 : (Mode & 0xfff) == 180 ? 3 : (Mode & 0xfff) == 270 ? 5 : 0;

	if (Mode & 8192)
	{
		Rotation ^= 2;
	}

	if (Mode & 16384)
	{
		Rotation ^= 1;
	}

	Blit(Host.Video,
		Display,
		Target,
		State,
		Source,
		Image,
		0,
		0,
		Source.Width,
		Source.Height,
		Rotation,
		int(AnchorX),
		int(AnchorY),
		int(Alignment));
}

void Engine::FillEllipse(GameValue ContextId,
	GameValue OriginX,
	GameValue OriginY,
	GameValue BoxWidth,
	GameValue BoxHeight,
	GameValue StartAngle,
	GameValue SweepAngle)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const uint32_t Color = State.Color | 0xff000000;
	const int X = int(OriginX), Y = int(OriginY), Width = int(BoxWidth), Height = int(BoxHeight);
	const BrushState Sample = Display ? Display->SampleBounds() : State;
	const int Left = std::max(X, Sample.X), Right = std::min(X + Width, Sample.Right);

	if (Left >= Right)
	{
		return;
	}

	for (int Row = std::max(Sample.Y, Y); Row < std::min(Sample.Bottom, Y + Height); ++Row)
	{
		double Delta = (2.0 * (Row - Y) + 1) / Height - 1;
		int Border = int((1 - std::sqrt(std::max(0., 1 - Delta * Delta))) * Width * 0.5);

		for (int Col = std::max(Left, X + Border); Col < std::min(Right, X + Width - Border); ++Col)
		{
			Put(Display, Target, State, Col, Row, Color);
		}
	}
}

void Engine::FillRectangle(
	GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const uint32_t Color = State.Color | 0xff000000;
	const int X = int(OriginX), Y = int(OriginY), Width = int(BoxWidth), Height = int(BoxHeight);
	int Left = std::max(X, State.X), Right = std::min(X + Width, State.Right);

	if (Left >= Right)
	{
		return;
	}

	for (int Row = std::max(State.Y, Y); Row < std::min(State.Bottom, Y + Height); ++Row)
	{

		std::fill_n(Target.Pixels.begin() + size_t(Row) * Target.Width + Left, Right - Left, Color);

		if (Display)
		{
			Display->Solid(Left, Row, Right - Left, 1, Color);
		}
	}
}

GameValue Engine::FontHeight(GameValue Font)
{
	return Resolve(Font).Scalar;
}

void Engine::IntersectClip(
	GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight)
{
	ChangeClip(ContextId, OriginX, OriginY, BoxWidth, BoxHeight, false);
}

GameValue Engine::OpenBitmapResource(GameValue ResourceName)
{
	const GameValue Ref = New(Kind::Image);
	const Wide Name = ToString(ResourceName);
	std::shared_ptr<Bitmap> Picture = LoadPicture(Name);

	if (!Picture)
	{
		Fail(Kind::IOException, Name);
	}

	Resolve(Ref).Picture = std::move(Picture);
	return Ref;
}

GameValue Engine::SelectFont(GameValue Face, GameValue Style, GameValue Size)
{
	GameValue Font = New(Kind::Font);
	Resolve(Font).Scalar = Size == 8 ? Rendering::SmallFontHeight
		: Size == 16                 ? Rendering::LargeFontHeight
									 : Rendering::DefaultFontHeight;
	return Font;
}

void Engine::SetBrushColor(GameValue Context, GameValue Color)
{
	Resolve(Context).Brush.Color = uint32_t(Color) & 0xffffff;
}

void Engine::SetBrushFont(GameValue Context, GameValue Font)
{
	Resolve(Context).Brush.Font = Font ? Font : DefaultFont;
}

void Engine::SetClip(GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight)
{
	ChangeClip(ContextId, OriginX, OriginY, BoxWidth, BoxHeight, true);
}

Presentation* Engine::TrackDraw(Bitmap& Target, const BrushState& State)
{
	Presentation* Display = Host.Video.Recording(Target) ? &Host.Video : nullptr;

	if (Display)
	{
		const Frame* Caller = Top;

		// Scenery has no pose of its own. Its enclosing strip carries the camera displacement.
		while (Caller && (!Caller->Anchor.Actor || Resolve(Caller->Anchor.Actor).Motion == SpriteMotion::Scenery))
		{
			Caller = Caller->Previous;
		}

		const SpriteMotion Motion = Caller ? Resolve(Caller->Anchor.Actor).Motion : SpriteMotion::Scenery;
		Display->Track(Caller ? Caller->Anchor : SpriteAnchor{}, State, Motion);
	}

	return Display;
}

std::shared_ptr<Bitmap> Engine::Decode(std::span<const uint8_t> Data)
{
	if (Data.size() < 24 || Data[0] != 137 || Data[1] != 80 || Data[2] != 78 || Data[3] != 71)
	{
		Fail(Kind::IOException, Diagnostic::WideInvalidBitmap);
	}

	IStream* Stream = nullptr;

	if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &Stream)))
	{
		throw std::bad_alloc();
	}

	std::shared_ptr<IStream> Handle(Stream, std::mem_fn(&IStream::Release));
	ULONG Written = 0;

	if (FAILED(Stream->Write(Data.data(), ULONG(Data.size()), &Written)) ||
		FAILED(Stream->Seek({}, STREAM_SEEK_SET, nullptr)))
	{
		Fail(Kind::IOException);
	}

	Gdiplus::Bitmap Source(Stream, FALSE);
	int Width = int(Source.GetWidth()), Height = int(Source.GetHeight());

	if (Width <= 0 || Height <= 0 || Width > 4096 || Height > 4096)
	{
		Fail(Kind::IOException, Diagnostic::WidePngDecodeError);
	}

	std::shared_ptr<Bitmap> Result =
		std::make_shared<Bitmap>(Width, Height, std::vector<uint32_t>(size_t(Width) * Height));
	Gdiplus::Rect Region(0, 0, Width, Height);
	Gdiplus::BitmapData Pixels{};

	if (Source.LockBits(&Region, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &Pixels) != Gdiplus::Ok)
	{
		Fail(Kind::IOException, Diagnostic::WidePngReadError);
	}

	for (int Row = 0; Row < Height; ++Row)
	{
		const uint8_t* Begin = static_cast<const uint8_t*>(Pixels.Scan0) + Row * Pixels.Stride;
		std::memcpy(Result->Pixels.data() + size_t(Row) * Width, Begin, size_t(Width) * 4);
	}

	Source.UnlockBits(&Pixels);
	Result->Immutable = true;
	Allocated += Result->Pixels.size() * 4;
	return Result;
}

void Engine::DrawStartupChoice(int Center, int Action, std::wstring_view Label)
{
	Presentation& Video = Host.Video;
	constexpr int Y = LayoutRules::StartupChoicesY;
	const Wide Key = Host.Bindings.Hint(Action, Host.ControllerHints);
	constexpr int Height = LayoutRules::StartupLabelHeight;
	Video.Solid(Center - 36, Y, 41, 20, 0xff000000 | Palette::StartupLine);
	Video.Solid(Center - 35, Y + 1, 39, 18, 0xff000000 | Palette::StartupKey);
	DrawStartupText(Key, Center - 15, Y + (20 - Height) / 2, Height, 37, Palette::StartupGold);
	DrawStartupText(Label, Center + 25, Y + (20 - Height) / 2, Height, 31, Palette::StartupPaper);
}

void Engine::DrawStartupText(std::wstring_view Label, int Center, int Y, int Height, int Width, uint32_t Color)
{
	int Units = 0;

	for (wchar_t Letter : Label)
	{
		Units += Letter < 128 ? 1 : 2;
	}

	if (!Units)
	{
		return;
	}

	const int Size = std::min(Height, 2 * (Width / Units));
	const int Top = Y + (Height - Size) / 2;
	int X = Center - Units * Size / 4;
	Presentation& Video = Host.Video;

	if (Size < 2)
	{
		return;
	}

	for (wchar_t Letter : Label)
	{
		Video.Letter(X, Top, FontGlyph(Size * Video.Scale(), Letter, true), Color);
		X += Advance(Letter, Size);
	}
}

static void FitGlyph(Glyph& Item, const uint32_t* Pixels, int Stride, int Rows, int Margin)
{
	int Left = Stride;
	int Top = Rows;
	int Right = -1;
	int Bottom = -1;

	for (int Row = 0; Row < Rows; ++Row)
	{
		for (int Col = 0; Col < Stride; ++Col)
		{
			if (uint8_t(Pixels[size_t(Row) * Stride + Col]))
			{
				Left = std::min(Left, Col);
				Right = std::max(Right, Col);
				Top = std::min(Top, Row);
				Bottom = std::max(Bottom, Row);
			}
		}
	}

	if (Right < Left)
	{
		return;
	}

	// Keep a common baseline. Shift only ink that crosses the cell, shrinking oversized fallback glyphs.
	const int Width = std::max(Item.Width, Right - Left + 1);
	const int Height = std::max(Item.Height, Bottom - Top + 1);
	const int OriginX = std::clamp(Margin, Right + 1 - Width, Left);
	const int OriginY = std::clamp(Margin, Bottom + 1 - Height, Top);

	for (int Row = Top; Row <= Bottom; ++Row)
	{
		const int Y = (Row - OriginY) * Item.Height / Height;

		for (int Col = Left; Col <= Right; ++Col)
		{
			const int X = (Col - OriginX) * Item.Width / Width;
			uint8_t& Dest = Item.Mask[size_t(Y) * Item.Width + X];
			Dest = std::max(Dest, uint8_t(Pixels[size_t(Row) * Stride + Col]));
		}
	}
}

const Glyph& Engine::FontGlyph(int Height, wchar_t Letter, bool Smooth)
{
	int Key = (Height << 16) | int(Letter) | (Smooth ? 0x1000000 : 0);
	std::map<int, Glyph>::iterator Found = Glyphs.find(Key);

	if (Found != Glyphs.end())
	{
		return Found->second;
	}

	int Width = Advance(Letter, Height);
	Glyph Item{Width, Height, std::vector<uint8_t>(size_t(Width) * Height)};
	// CreateFont uses the em size. Font fallback can place descenders outside the logical line.
	const int Margin = Height;
	const int Stride = Width + 2 * Margin;
	const int Rows = Height + 2 * Margin;
	HDC Buffer = CreateCompatibleDC(nullptr);
	BITMAPINFO Info{};
	Info.bmiHeader = {sizeof(BITMAPINFOHEADER), Stride, -Rows, 1, 32, BI_RGB};
	void* Pixels = nullptr;
	HBITMAP SurfaceId = CreateDIBSection(Buffer, &Info, DIB_RGB_COLORS, &Pixels, nullptr, 0);
	HFONT Font = CreateFontW(Smooth ? 2 - Height : -Height,
		0,
		0,
		0,
		FW_NORMAL,
		0,
		0,
		0,
		GB2312_CHARSET,
		0,
		0,
		Smooth ? ANTIALIASED_QUALITY : NONANTIALIASED_QUALITY,
		0,
		Smooth ? GameText::SystemTypeface : GameText::EngineFontGlyphLine1);
	HGDIOBJ Previous = SelectObject(Buffer, SurfaceId);
	HGDIOBJ OldFont = SelectObject(Buffer, Font);
	SetBkColor(Buffer, RGB(0, 0, 0));
	SetTextColor(Buffer, RGB(255, 255, 255));
	RECT Area{0, 0, Stride, Rows};
	TEXTMETRICW Metrics{};
	SIZE Size{};
	GetTextMetricsW(Buffer, &Metrics);
	GetTextExtentPoint32W(Buffer, &Letter, 1, &Size);
	const int X = Margin + (Width - int(Size.cx)) / 2;
	const int Y = Margin + (Height - int(Metrics.tmHeight)) / 2;
	const bool Rendered = ExtTextOutW(Buffer, X, Y, ETO_OPAQUE, &Area, &Letter, 1, nullptr) != 0;
	GdiFlush();

	if (Rendered && Pixels)
	{
		FitGlyph(Item, static_cast<const uint32_t*>(Pixels), Stride, Rows, Margin);
	}

	SelectObject(Buffer, OldFont);
	SelectObject(Buffer, Previous);
	DeleteObject(Font);
	DeleteObject(SurfaceId);
	DeleteDC(Buffer);
	return Glyphs.emplace(Key, std::move(Item)).first->second;
}

std::shared_ptr<Bitmap> Engine::LoadPicture(Wide Name)
{
	if (!Name.starts_with(GameText::FractionDivider))
	{
		Name.insert(0, 1, L'/');
	}

	const std::map<Wide, std::weak_ptr<Bitmap>>::const_iterator Found = Images.find(Name);

	if (Found != Images.end())
	{
		std::shared_ptr<Bitmap> Existing = Found->second.lock();

		if (Existing)
		{
			return Existing;
		}
	}

	for (const ResourceInfo& File : Game.Media)
	{
		if (File.Name != Name)
		{
			continue;
		}

		std::shared_ptr<Bitmap> Picture = Decode(MediaData.subspan(File.Start, File.Length));

		if (File.ArtworkLength)
		{
			std::shared_ptr<Bitmap> Artwork = Decode(MediaData.subspan(File.ArtworkStart, File.ArtworkLength));

			if ((Artwork->Width != Picture->Width * 2 || Artwork->Height != Picture->Height * 2) &&
				(Artwork->Width != Picture->Width * 4 || Artwork->Height != Picture->Height * 4))
			{
				Fail(Kind::IOException, Diagnostic::WideInvalidBitmap);
			}

			Picture->Artwork = std::move(Artwork);
		}

		Images[Name] = Picture;
		return Picture;
	}

	if (Host.Testing())
	{
		Host.Log(Diagnostic::WideMissingResourcePrefix + Name);
	}

	return {};
}
