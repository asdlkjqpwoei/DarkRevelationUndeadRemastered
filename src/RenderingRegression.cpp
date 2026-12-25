#include "Behavior.h"
#include "Desktop.h"
#include <set>

static void VerifyAtlas()
{
	constexpr uint32_t Outside = 0xffff00ff;
	constexpr uint32_t Ink = 0xff10c0ff;
	Bitmap Sheet{4, 3, std::vector<uint32_t>(12, Outside)};
	Sheet.Pixels[5] = Ink;
	Sheet.Pixels[6] = Ink;
	const SpriteRegion Cell{12, 1, 1, 2, 1, 0};

	for (int Factor : {1, 2, 4})
	{
		if (Factor != 1)
		{
			std::shared_ptr<Bitmap> Art = std::make_shared<Bitmap>(
				4 * Factor, 3 * Factor, std::vector<uint32_t>(size_t(12) * Factor * Factor, Outside));

			for (int Row = 0; Row < Factor; ++Row)
			{
				for (int Col = 0; Col < 2 * Factor; ++Col)
				{
					Art->Pixels[size_t(Factor + Row) * Art->Width + Factor + Col] = 0xff000000 | (Row + 1) * 256 | Col;
				}
			}

			Sheet.Artwork = Art;
		}

		for (int Scale : {2, 4})
		{
			const std::shared_ptr<const SpriteTile> Normal = SpriteRaster::Sample(Sheet, Cell, Scale);

			if (!Normal->Opaque || Normal->Width != 2 * Scale || Normal->Height != Scale ||
				(Factor == 1) != (Normal->Pixels[0] == Ink) ||
				(Factor > 1 && Normal->Pixels.front() == Normal->Pixels.back()) ||
				std::find(Normal->Pixels.begin(), Normal->Pixels.end(), Outside) != Normal->Pixels.end())
			{
				throw std::runtime_error("Atlas resolution, crop or fallback mismatch");
			}

			for (int Transform = 0; Transform < 8; ++Transform)
			{
				SpriteRegion Rotated = Cell;
				Rotated.Transform = Transform;
				const std::shared_ptr<const SpriteTile> Tile = SpriteRaster::Sample(Sheet, Rotated, Scale);

				for (int Y = 0; Y < Scale; ++Y)
				{
					for (int X = 0; X < 2 * Scale; ++X)
					{
						const int U = Transform & 2 ? 2 * Scale - X - 1 : X;
						const int V = Transform & 1 ? Scale - Y - 1 : Y;
						const int Index = Transform & 4 ? U * Scale + V : V * 2 * Scale + U;

						if (Tile->Pixels.at(Index) != Normal->Pixels[size_t(Y) * 2 * Scale + X])
						{
							throw std::runtime_error("Mirrored or rotated artwork mismatch");
						}
					}
				}
			}
		}
	}

	// Transparent coloured padding must have no effect on the visible RGB channels.
	const std::array<uint32_t, 9> Diagonal = {0x00ff0000, 0x00ff0000, Ink, 0x00ff0000, Ink, Ink, Ink, Ink, Ink};
	const std::shared_ptr<const SpriteTile> Tile = SpriteRaster::Expand(Diagonal, 3, 3, 4, true);
	const uint32_t Edge = Tile->Pixels[4 * Tile->Width + 4];

	if (Tile->Opaque || !(Edge >> 24) || Edge >> 24 == 255 || (Edge & 0xffffff) != (Ink & 0xffffff))
	{
		throw std::runtime_error("Transparent edge lost its coverage or acquired a coloured halo");
	}
}

static void VerifyIdle(Presentation& Video, const Bitmap& Canvas, int Scale)
{
	const SpriteRegion Arm{40, 0, 0, 1, 1};
	const SpriteRegion Chest{40, 1, 0, 1, 1};
	const SpriteRegion OtherChest{40, 2, 0, 1, 1};
	const SpriteRegion Foot{40, 0, 1, 1, 1};
	const SpriteRegion Weapon{41, 0, 0, 1, 1};
	const std::array<uint32_t, 1> Ink = {0xffffffff};
	std::set<uint32_t> Samples;
	Video.Reset();

	for (int Tick = -1; Tick < 3; ++Tick)
	{
		const int Y = Tick < 0 ? 12 : 13;
		Video.Begin(Canvas, ViewMode::Detailed, Scale);
		Video.Track({5, 0, 2, 10, 20}, {0, 0, 240, 320}, SpriteMotion::Rigid);

		if (Tick < 0)
		{
			Video.DrawSpriteRegion(10, 20, 1, 1, Ink, Foot);
		}

		Video.DrawSpriteRegion(10, Y, 1, 1, Ink, Arm);
		Video.DrawSpriteRegion(9, Y, 1, 1, Ink, Tick < 0 ? Chest : OtherChest);

		if (Tick >= 0)
		{
			Video.DrawSpriteRegion(10, 20, 1, 1, Ink, Foot);
		}

		Video.RecordPose(5, {30, Tick < 0 ? 0 : 1, Tick < 0 ? 2 : Tick, 2});
		Video.DrawSpriteRegion(11, Y, 1, 1, Ink, Weapon);
		Video.End(Canvas);

		if (Tick < 0)
		{
			continue;
		}

		if (!Video.HasPoseMotion())
		{
			throw std::runtime_error("Missing movement during idle hold");
		}

		for (int Sub = 0; Sub < 4; ++Sub)
		{
			Video.Compose(Sub / 4.0);
			const Bitmap& Frame = Video.FrameImage();
			const size_t Hand = size_t(12 * Scale) * Frame.Width + 10 * Scale;

			for (int Row = 0; Row < 2 * Scale; ++Row)
			{
				const size_t Offset = Hand + size_t(Row) * Frame.Width;

				if (Frame.Pixels[Offset] != Frame.Pixels[Offset - Scale] ||
					Frame.Pixels[Offset] != Frame.Pixels[Offset + Scale] ||
					Frame.Pixels[size_t(20 * Scale) * Frame.Width + 10 * Scale] != Ink[0])
				{
					throw std::runtime_error("Idle weapon or planted foot drifted");
				}
			}

			Samples.insert(Frame.Pixels[Hand + size_t(Sub + Tick * 4) * Scale / 12 * Frame.Width]);
		}
	}

	Video.Compose(1.0);
	const Bitmap& End = Video.FrameImage();

	if (Samples.size() < 3 || End.Pixels[size_t(13 * Scale) * End.Width + 10 * Scale] != Ink[0] ||
		End.Pixels[size_t(12 * Scale) * End.Width + 10 * Scale] == Ink[0])
	{
		throw std::runtime_error("Subpixel movement or final pose mismatch");
	}
}

static void VerifyComposition(Presentation& Video, const Bitmap& Canvas, int Scale)
{
	constexpr uint32_t White = 0xffffffff;
	constexpr uint32_t Dark = 0xff010203;
	Bitmap Source{4, 4, std::vector<uint32_t>(16, White), true};
	const SpriteRegion Cell{42, 0, 0, 4, 4};
	const BrushState Clip{3, 2, 30, 19};
	Video.Reset();

	for (int Y : {6, -2})
	{
		Video.Begin(Canvas, ViewMode::Detailed, Scale);
		Video.Track({5, 0, 0, 0, Y}, Clip);
		Video.DrawTexture(2, Y, Source, Cell);
		Video.End(Canvas);
	}

	// Every sample is derived from the same logical pair, independently of other requested sample times.
	std::vector<uint32_t> Middle;

	for (int Rate : {30, 60, 120})
	{
		for (int Sub = 0; Sub <= Rate / 15; ++Sub)
		{
			Video.Compose(15.0 * Sub / Rate);

			if (Sub == Rate / 30)
			{
				const Bitmap& Result = Video.FrameImage();

				if (Result.Width != Scale * 240 || Result.Height != Scale * 320 ||
					Result.Pixels[size_t(2 * Scale) * Result.Width + 3 * Scale] != White ||
					Result.Pixels[size_t(2 * Scale) * Result.Width + 3 * Scale - 1] != Dark ||
					(!Middle.empty() && Middle != Result.Pixels))
				{
					throw std::runtime_error("Refresh-dependent composition, lost top edge or clip leak");
				}

				Middle = Result.Pixels;
			}
		}
	}

	Video.Forget(42);
	std::fill(Source.Pixels.begin(), Source.Pixels.end(), 0xff113355);
	Video.Begin(Canvas, ViewMode::Detailed, Scale);
	Video.Track({5, 0, 0, 0, 2}, Clip);
	Video.DrawTexture(2, 2, Source, Cell);
	Video.End(Canvas);
	Video.Compose(1);
	const Bitmap& Replaced = Video.FrameImage();

	if (Replaced.Pixels[size_t(2 * Scale) * Replaced.Width + 3 * Scale] != Source.Pixels.front())
	{
		throw std::runtime_error("Reused texture handle retained a previous image");
	}

	Video.Begin(Canvas, ViewMode::Detailed, Scale, 10);
	Video.Track({5, 0, 0, 0, 3}, Clip);
	Video.DrawTexture(2, 3, Source, Cell);
	Video.End(Canvas);

	if (Video.HasMotion())
	{
		throw std::runtime_error("Motion crossed a scene cut");
	}
}

void Engine::ExerciseRendering()
{
	VerifyAtlas();
	const Bitmap Native{240, 320, std::vector<uint32_t>(240 * 320, 0xff010203)};
	Presentation& Video = Host.Video;

	for (int Scale : {2, 4})
	{
		VerifyComposition(Video, Native, Scale);
		VerifyIdle(Video, Native, Scale);
	}

	Video.Reset();
	const GameValue Prompt = New(Kind::SoundPrompt);
	Field(Prompt, FieldId::SoundPromptSelection) = 1;
	std::vector<uint32_t> Keyboard;

	for (bool Controller : {false, true})
	{
		Host.ControllerHints = Controller;
		Video.Begin(Native, ViewMode::Detailed, 2);
		DrawStartup(Prompt);
		Video.End(Native);
		Video.Compose(1);

		if (Controller && Video.FrameImage().Pixels == Keyboard)
		{
			throw std::runtime_error("Startup did not reflect the active input device");
		}

		Keyboard = Video.FrameImage().Pixels;
	}

	Host.ControllerHints = false;
	Field(Prompt, FieldId::SoundPromptSelection) = 4;
	Field(Prompt, FieldId::SoundPromptCaption) = String(GameText::StartupQuestion);

	for (int Group : {0, 3, 6})
	{
		Field(Prompt, FieldId::SoundPromptAnimationTicks) = Group;
		Video.Begin(Native, ViewMode::Detailed, 4);
		DrawStartup(Prompt);
		Video.End(Native);
		Video.Compose(1);
		const Bitmap& Output = Video.FrameImage();
		const size_t Start = size_t(LayoutRules::StartupChoicesY + 9) * 4 * Output.Width + 24 * 4;

		for (int X = 0; X < 192 * 4; ++X)
		{
			const uint32_t Color = X < Group * 32 * 4 ? Palette::StartupGold : Palette::StartupKey;

			if (Output.Pixels.at(Start + X) != (0xff000000 | Color))
			{
				throw std::runtime_error("Startup load progress mismatch");
			}
		}
	}

	Video.Reset();
	Host.Log(L"PASS startup hints, loading progress and scale changes");
	int ImagesTested = 0;
	int Replacements = 0;

	for (const ResourceInfo& Resource : Game.Media)
	{
		if (!Resource.Name.ends_with(L".img") && !Resource.Name.ends_with(L".png"))
		{
			continue;
		}

		const GameValue Texture = OpenBitmapResource(String(Wide(Resource.Name)));
		const Bitmap& Image = *Resolve(Texture).Picture;
		const SpriteRegion Region{Texture, 0, 0, Image.Width, Image.Height};

		for (int Scale : {2, 4})
		{
			const std::shared_ptr<const SpriteTile> Tile = SpriteRaster::Sample(Image, Region, Scale);

			if (Tile->Width != Image.Width * Scale || Tile->Height != Image.Height * Scale ||
				Tile->Pixels.size() != size_t(Tile->Width) * Tile->Height ||
				bool(Image.Artwork) != bool(Resource.ArtworkLength))
			{
				throw std::runtime_error("Incorrect dimensions for an embedded image");
			}
		}

		++ImagesTested;
		Replacements += Image.Artwork ? 1 : 0;
		Collect();
	}

	if (ImagesTested != 228)
	{
		throw std::runtime_error("Incomplete embedded image coverage");
	}

	Host.Log(L"PASS 2x and 4x, images " + std::to_wstring(ImagesTested) + L", replacements " +
		std::to_wstring(Replacements));
	Host.Log(L"PASS crop, transforms, opacity, timing, pose order, weapon, clip, recycled texture and scene cut");

	Canvas = New(Kind::GameCanvas);
	Runner = New(Kind::GameLoop);
	Field(Canvas, FieldId::GameCanvasLoop) = Runner;
	Field(Runner, FieldId::GameLoopBootstrap) = New(Kind::AppBootstrap);
	Host.IntroTest = true;
	const GameValue ConfirmMask = GameCanvasLogic::KeyMask(*this, Canvas, Confirm);
	const GameValue RightMask = GameCanvasLogic::KeyMask(*this, Canvas, Right);

	for (int Step = 0; Step < 4; ++Step)
	{
		Field(Runner, FieldId::GameLoopPressed) = 0;
		PendingInput = true;

		if (Step == 0)
		{
			Host.Route(VK_RETURN, true);
			Host.Route(VK_RETURN, false);
			Host.Route(VK_RIGHT, true);
		}
		else if (Step == 1)
		{
			Host.Route(VK_RETURN, true);
			Host.Route(VK_RETURN, false);
			Host.Route(VK_RIGHT, true);
			Host.Queue(426, Right, true);
		}
		else if (Step == 2)
		{
			Host.Route(VK_RIGHT, false);
			Host.Queue(426, 0, false);
		}
		else if (Step == 3)
		{
			Host.Route(VK_RETURN, true);
			Host.Route(VK_RETURN, false);
			Host.TogglePause();
			Host.TogglePause();
		}

		WaitForTick(Time, Timing::WorldStepMs);
		const GameValue ExpectedPressed = Step == 0 ? ConfirmMask | RightMask : Step == 1 ? ConfirmMask : 0;
		const GameValue ExpectedHeld = Step <= 1 ? RightMask | ConfirmMask : 0;

		if (Field(Runner, FieldId::GameLoopPressed) != ExpectedPressed ||
			Field(Runner, FieldId::GameLoopHeld) != ExpectedHeld || PendingInput)
		{
			throw std::runtime_error("Late input was lost, repeated or leaked across pause");
		}
	}

	Host.Log(L"PASS consecutive taps, held key, multiple bindings, release and pause at the tick boundary");
}
