#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue AssetLoaderLogic::FindAnimation(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);

	const GameValue HashtableGet =
		Runtime.LookupEntry(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderAnimations), Text);
	Runtime.Check(HashtableGet, Kind::AnimationClip);
	return HashtableGet;
}

GameValue AssetLoaderLogic::FindBackground(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);

	const GameValue HashtableGet =
		Runtime.LookupEntry(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderBackgrounds), Text);
	Runtime.Check(HashtableGet, Kind::BackgroundLayerSet);
	return HashtableGet;
}

GameValue AssetLoaderLogic::FindTileMap(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);

	const GameValue HashtableGet =
		Runtime.LookupEntry(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderTileMaps), Text);
	Runtime.Check(HashtableGet, Kind::TileMap);
	return HashtableGet;
}

void AssetLoaderLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);

	Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImageExtension) = Runtime.Intern(GameResource::PngExtension);
	const GameValue Hashtable = Runtime.New(Kind::Hashtable);
	Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImages) = Hashtable;
	const GameValue Animations = Runtime.New(Kind::Hashtable);
	Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderAnimations) = Animations;
	const GameValue Backgrounds = Runtime.New(Kind::Hashtable);
	Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderBackgrounds) = Backgrounds;
	const GameValue TileMaps = Runtime.New(Kind::Hashtable);
	Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderTileMaps) = TileMaps;
}

void AssetLoaderLogic::InitializeAssetLoaderState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue AssetLoaderLogic::LoadBitmapResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);

	try
	{
		return Runtime.OpenBitmapResource(Path);
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtError = Error.ExceptionObject;

		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtError);
		return Runtime.Static(Kind::ImageFactory, Shared::ImageFactoryBitmap);
	}
}

GameValue AssetLoaderLogic::LoadImageResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);

	if (Runtime.HasKey(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImages), Path) != 0)
	{
		const GameValue HashtableGet =
			Runtime.LookupEntry(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImages), Path);
		Runtime.Check(HashtableGet, Kind::Image);
		return HashtableGet;
	}

	GameValue ResourcePath = Path;

	if (Runtime.HasSuffix(Path, Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImageExtension)) == 0)
	{
		const GameValue Substring = Runtime.Substring(Path, 0, IntMath::Subtract(Runtime.TextLength(Path), 4));
		const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

		const GameValue Builder = Runtime.AppendText(TextBuilder, Substring);
		ResourcePath = Runtime.FinishText(
			Runtime.AppendText(Builder, Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImageExtension)));
	}

	const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

	const GameValue LoadBitmapResource = AssetLoaderLogic::LoadBitmapResource(Runtime,
		Runtime.FinishText(Runtime.AppendText(
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameResource::ResourceDirectory)), ResourcePath)));
	Runtime.PutEntry(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImages), Path, LoadBitmapResource);
	return LoadBitmapResource;
}

GameValue AssetLoaderLogic::LoadOptionalImage(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);

	GameValue Bitmap = Runtime.Static(Kind::ImageFactory, Shared::ImageFactoryBitmap);

	try
	{
		Bitmap = Runtime.OpenBitmapResource(Path);
		return Bitmap;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtError = Error.ExceptionObject;

		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtError);
		return Bitmap;
	}
}

void AssetLoaderLogic::ReadAnimations(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);
	const GameValue Stream = Runtime.OpenResource(Runtime.Intern(GameResource::AssetAnimationDat));
	const GameValue DataInputStream = Runtime.New(Kind::DataInputStream);
	Runtime.AttachStream(DataInputStream, Stream);
	const GameValue DecodedShort = Runtime.ReadShort(DataInputStream);

	for (GameValue Index = 0; Index < DecodedShort; Index = IntMath::Add(Index, 1))
	{
		const GameValue AnimationClip = Runtime.New(Kind::AnimationClip);
		AnimationClipLogic::ReadAnimationClipRecord(Runtime, AnimationClip, DataInputStream);
		const GameValue Animations = Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderAnimations);
		Runtime.PutEntry(Animations, AnimationClipLogic::GetName(Runtime, AnimationClip), AnimationClip);
	}
}

void AssetLoaderLogic::ReadBackgrounds(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);
	const GameValue Stream = Runtime.OpenResource(Runtime.Intern(GameResource::AssetBackgroundDat));
	const GameValue DataInputStream = Runtime.New(Kind::DataInputStream);
	Runtime.AttachStream(DataInputStream, Stream);
	const GameValue DecodedShort = Runtime.ReadShort(DataInputStream);

	for (GameValue Index = 0; Index < DecodedShort; Index = IntMath::Add(Index, 1))
	{
		const GameValue BackgroundLayerSet = Runtime.New(Kind::BackgroundLayerSet);
		BackgroundLayerSetLogic::ReadBackgroundLayerSetRecord(Runtime, BackgroundLayerSet, DataInputStream);
		const GameValue Backgrounds = Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderBackgrounds);
		Runtime.PutEntry(
			Backgrounds, BackgroundLayerSetLogic::GetResourceName(Runtime, BackgroundLayerSet), BackgroundLayerSet);
	}
}

void AssetLoaderLogic::ReadTileMaps(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);
	const GameValue Stream = Runtime.OpenResource(Runtime.Intern(GameResource::AssetMapDat));
	const GameValue DataInputStream = Runtime.New(Kind::DataInputStream);
	Runtime.AttachStream(DataInputStream, Stream);
	const GameValue DecodedShort = Runtime.ReadShort(DataInputStream);

	for (GameValue Index = 0; Index < DecodedShort; Index = IntMath::Add(Index, 1))
	{
		const GameValue TileMap = Runtime.New(Kind::TileMap);
		TileMapLogic::ReadTileMapRecord(Runtime, TileMap, DataInputStream);
		const GameValue TileMaps = Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderTileMaps);
		Runtime.PutEntry(TileMaps, TileMapLogic::GetResourceName(Runtime, TileMap), TileMap);
	}
}

void AssetLoaderLogic::ReleaseImages(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AssetLoader, __FUNCTION__);

	Runtime.ClearCollection(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderImages));
	const GameValue HashtableElements =
		Runtime.EnumerateValues(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderAnimations));

	while (Runtime.HasNext(HashtableElements) != 0)
	{
		const GameValue EnumerationNextElement = Runtime.NextElement(HashtableElements);
		Runtime.Check(EnumerationNextElement, Kind::AnimationClip);
		AnimationClipLogic::ReleaseSheets(Runtime, EnumerationNextElement);
	}

	const GameValue HashtableElements2 =
		Runtime.EnumerateValues(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderBackgrounds));

	while (Runtime.HasNext(HashtableElements2) != 0)
	{
		const GameValue EnumerationNextElement = Runtime.NextElement(HashtableElements2);
		Runtime.Check(EnumerationNextElement, Kind::BackgroundLayerSet);
		BackgroundLayerSetLogic::ReleaseLayers(Runtime, EnumerationNextElement);
	}

	const GameValue HashtableElements3 =
		Runtime.EnumerateValues(Runtime.Static(Kind::AssetLoader, Shared::AssetLoaderTileMaps));

	while (Runtime.HasNext(HashtableElements3) != 0)
	{
		const GameValue EnumerationNextElement = Runtime.NextElement(HashtableElements3);
		Runtime.Check(EnumerationNextElement, Kind::TileMap);
		TileMapLogic::ReleaseTiles(Runtime, EnumerationNextElement);
	}
}

void DrawingContextLogic::BindGraphics(Engine& Runtime, GameValue Self, GameValue Canvas)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::DrawingContextGraphics) = Canvas;
	const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	Runtime.SetBrushFont(Graphics, Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont));
}

GameValue DrawingContextLogic::ClipHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.ClipHeight(Runtime.Field(Self, FieldId::DrawingContextGraphics));
}

GameValue DrawingContextLogic::ClipWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.ClipWidth(Runtime.Field(Self, FieldId::DrawingContextGraphics));
}

void DrawingContextLogic::DrawCorners(Engine& Runtime,
	GameValue Context,
	GameValue Sheet,
	GameValue Width,
	GameValue Height,
	GameValue Left,
	GameValue Top,
	GameValue Right,
	GameValue Bottom)
{
	// Each quadrant uses the outer corner as its anchor.
	enum Anchor : int
	{
		TopLeft = 0,
		TopRight = 24,
		BottomLeft = 36,
		BottomRight = 40
	};

	Behavior::DrawingContextDrawRegion(Runtime, Context, Sheet, 0, 0, Width, Height, 0, Left, Top, TopLeft);
	Behavior::DrawingContextDrawRegion(Runtime, Context, Sheet, Width, 0, Width, Height, 0, Right, Top, TopRight);
	Behavior::DrawingContextDrawRegion(Runtime, Context, Sheet, 0, Height, Width, Height, 0, Left, Bottom, BottomLeft);
	Behavior::DrawingContextDrawRegion(
		Runtime, Context, Sheet, Width, Height, Width, Height, 0, Right, Bottom, BottomRight);
}

void DrawingContextLogic::DrawImage(
	Engine& Runtime, GameValue Self, GameValue SourceBitmap, GameValue X, GameValue Y, GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawImage(Runtime.Field(Self, FieldId::DrawingContextGraphics), SourceBitmap, ScreenX, ScreenY, Anchor);
}

void DrawingContextLogic::DrawLine(
	Engine& Runtime, GameValue Self, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(StartX, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(StartY, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	const GameValue ScreenX2 = IntMath::Add(EndX, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY2 = IntMath::Add(EndY, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawLine(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, ScreenX2, ScreenY2);
}

void DrawingContextLogic::DrawRectangle(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawRectangle(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, Width, Height);
}

void DrawingContextLogic::DrawRegion(Engine& Runtime,
	GameValue Self,
	GameValue SourceBitmap,
	GameValue SourceX,
	GameValue SourceY,
	GameValue Width,
	GameValue Height,
	GameValue Transform,
	GameValue X,
	GameValue Y,
	GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	// Keep the atlas crop attached to the sprite. Only the caller's viewport stays fixed on screen.
	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	Runtime.DrawRegion(Graphics, SourceBitmap, SourceX, SourceY, Width, Height, Transform, ScreenX, ScreenY, Anchor);
}

void DrawingContextLogic::DrawString(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue X, GameValue Y, GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));

	if (IntMath::And(Anchor, 2) != 0)
	{
		Anchor = IntMath::Or(IntMath::And(Anchor, -3), 16);
		ScreenY = IntMath::Subtract(ScreenY,
			IntMath::ShiftRight(
				Runtime.FontHeight(Runtime.BrushFont(Runtime.Field(Self, FieldId::DrawingContextGraphics))), 1));
	}

	Runtime.DrawTextLine(Runtime.Field(Self, FieldId::DrawingContextGraphics), Text, ScreenX, ScreenY, Anchor);
}

void DrawingContextLogic::DrawStyledText(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue X,
	GameValue Y,
	GameValue Anchor,
	GameValue OutlineColor,
	GameValue TextColor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));

	if (IntMath::And(Anchor, 2) != 0)
	{
		Anchor = IntMath::Or(IntMath::And(Anchor, -3), 16);
		ScreenY = IntMath::Subtract(ScreenY,
			IntMath::ShiftRight(
				Runtime.FontHeight(Runtime.BrushFont(Runtime.Field(Self, FieldId::DrawingContextGraphics))), 1));
	}

	if (Runtime.Static(Kind::CanvasDefaults, Shared::CanvasDefaultsStyledTextEnabled) != 0)
	{
		Runtime.SetBrushColor(Runtime.Field(Self, FieldId::DrawingContextGraphics), OutlineColor);
		const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
		Runtime.DrawTextLine(Graphics, Text, IntMath::Subtract(ScreenX, 1), ScreenY, Anchor);
		const GameValue Graphics2 = Runtime.Field(Self, FieldId::DrawingContextGraphics);
		Runtime.DrawTextLine(Graphics2, Text, IntMath::Add(ScreenX, 1), ScreenY, Anchor);
		const GameValue Graphics3 = Runtime.Field(Self, FieldId::DrawingContextGraphics);
		Runtime.DrawTextLine(Graphics3, Text, ScreenX, IntMath::Subtract(ScreenY, 1), Anchor);
		const GameValue Graphics4 = Runtime.Field(Self, FieldId::DrawingContextGraphics);
		Runtime.DrawTextLine(Graphics4, Text, ScreenX, IntMath::Add(ScreenY, 1), Anchor);
	}

	Runtime.SetBrushColor(Runtime.Field(Self, FieldId::DrawingContextGraphics), TextColor);
	Runtime.DrawTextLine(Runtime.Field(Self, FieldId::DrawingContextGraphics), Text, ScreenX, ScreenY, Anchor);
}

void DrawingContextLogic::DrawTransformedImage(Engine& Runtime,
	GameValue Self,
	GameValue SourceBitmap,
	GameValue X,
	GameValue Y,
	GameValue Anchor,
	GameValue Transform)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageWidth = Runtime.BitmapWidth(SourceBitmap);
	Behavior::DrawingContextDrawRegion(
		Runtime, Self, SourceBitmap, 0, 0, ImageWidth, Runtime.BitmapHeight(SourceBitmap), Transform, X, Y, Anchor);
}

void DrawingContextLogic::FillArc(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.FillEllipse(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, Width, Height, 0, 360);
}

void DrawingContextLogic::FillRectangle(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.FillRectangle(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, Width, Height);
}

GameValue DrawingContextLogic::GetClip(Engine& Runtime, GameValue Self, GameValue IncomingBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bounds = Runtime.New(Kind::Bounds);
	const GameValue ClipX = Runtime.ClipX(Runtime.Field(Self, FieldId::DrawingContextGraphics));
	const GameValue ScreenX = IntMath::Subtract(ClipX, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ClipY = Runtime.ClipY(Runtime.Field(Self, FieldId::DrawingContextGraphics));
	const GameValue ScreenY = IntMath::Subtract(ClipY, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	const GameValue ClipWidth = Runtime.ClipWidth(Runtime.Field(Self, FieldId::DrawingContextGraphics));
	BoundsLogic::InitializeBoundsState(Runtime,
		Bounds,
		ScreenX,
		ScreenY,
		ClipWidth,
		Runtime.ClipHeight(Runtime.Field(Self, FieldId::DrawingContextGraphics)));
	return Bounds;
}

void DrawingContextLogic::IntersectClip(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	Runtime.IntersectClip(
		Graphics, ScreenX, IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY)), Width, Height);
}

void DrawingContextLogic::RestoreClip(Engine& Runtime, GameValue Self, GameValue Bounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Left = Runtime.Field(Bounds, FieldId::BoundsLeft);
	const GameValue Top = Runtime.Field(Bounds, FieldId::BoundsTop);
	const GameValue Width = Runtime.Field(Bounds, FieldId::BoundsWidth);
	DrawingContextLogic::SetClip(Runtime, Self, Left, Top, Width, Runtime.Field(Bounds, FieldId::BoundsHeight));
}

void DrawingContextLogic::SetClip(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	Runtime.SetClip(
		Graphics, ScreenX, IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY)), Width, Height);
}

void DrawingContextLogic::SetColor(Engine& Runtime, GameValue Self, GameValue Color)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetBrushColor(Runtime.Field(Self, FieldId::DrawingContextGraphics), Color);
}

void DrawingContextLogic::Translate(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::DrawingContextOffsetX) =
		IntMath::Add(Runtime.Field(Self, FieldId::DrawingContextOffsetX), DeltaX);
	Runtime.Field(Self, FieldId::DrawingContextOffsetY) =
		IntMath::Add(Runtime.Field(Self, FieldId::DrawingContextOffsetY), DeltaY);
}

void LabelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue Text = Runtime.Field(Self, FieldId::LabelText);
	const GameValue OutlineColor = Runtime.Field(Self, FieldId::LabelOutlineColor);
	const GameValue TextColor = Runtime.Field(Self, FieldId::LabelTextColor);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY, Text);
	const GameValue Anchor = Runtime.Field(Self, FieldId::LabelAnchor);

	if (Runtime.Field(Self, FieldId::LabelOutlined) != 0)
	{
		DrawingContextLogic::DrawStyledText(Runtime, Context, Text, ScreenX, ScreenY, Anchor, OutlineColor, TextColor);
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, TextColor);
	DrawingContextLogic::DrawString(Runtime, Context, Text, ScreenX, ScreenY, Anchor);
}

void LabelLogic::EnableOutline(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::LabelOutlined) = 1;
}

GameValue LabelLogic::GetText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::LabelText);
}

void LabelLogic::InitializeLabelState(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue OriginX,
	GameValue OriginY,
	GameValue AnchorMode,
	GameValue OutlineColor,
	GameValue TextColor,
	GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::LabelTextColor) = Palette::White;
	Runtime.Field(Self, FieldId::LabelOutlineColor) = 0;
	Runtime.Field(Self, FieldId::LabelText) = Text;
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	Runtime.Field(Self, FieldId::LabelAnchor) = AnchorMode;
	Runtime.Field(Self, FieldId::LabelOutlineColor) = OutlineColor;
	Runtime.Field(Self, FieldId::LabelTextColor) = TextColor;
	Runtime.Field(Self, FieldId::LabelOutlined) = Enabled;
}

void LabelLogic::SetAnchor(Engine& Runtime, GameValue Self, GameValue NewAnchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::LabelAnchor) = NewAnchor;
}

void LabelLogic::SetOutlineColor(Engine& Runtime, GameValue Self, GameValue NewOutlineColor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::LabelOutlineColor) = NewOutlineColor;
}

void LabelLogic::SetPlainLabel(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::LabelTextColor) = Palette::White;
	Runtime.Field(Self, FieldId::LabelOutlineColor) = 0;
	Runtime.Field(Self, FieldId::LabelText) = Text;
}

void LabelLogic::SetText(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::LabelText) = Text;
}

void LabelLogic::SetTextColor(Engine& Runtime, GameValue Self, GameValue NewTextColor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::LabelTextColor) = NewTextColor;
}

GameValue LabelLogic::ToString(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::LabelText);
}

void MenuAssetsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MenuAssets, __FUNCTION__);

	const GameValue MenuAssets = Runtime.New(Kind::MenuAssets);
	MenuAssetsLogic::InitializeMenuAssetsState(Runtime, MenuAssets);
	Runtime.Static(Kind::MenuAssets, Shared::MenuAssetsInstance) = MenuAssets;
}

void MenuAssetsLogic::InitializeMenuAssetsState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue MenuAssetsLogic::Instance(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MenuAssets, __FUNCTION__);

	return Runtime.Static(Kind::MenuAssets, Shared::MenuAssetsInstance);
}

void MenuAssetsLogic::LoadArtwork(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::MenuAssetsMainLeft) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetMainLeftImg));
	Runtime.Field(Self, FieldId::MenuAssetsMainRight) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetMainRightImg));
	Runtime.Field(Self, FieldId::MenuAssetsTop) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiTopImg));
	Runtime.Field(Self, FieldId::MenuAssetsTitle) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiTitleImg));
	Runtime.Field(Self, FieldId::MenuAssetsTexture) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiTextureImg));
	Runtime.Field(Self, FieldId::MenuAssetsCursor) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiCursorImg));
	Runtime.Field(Self, FieldId::MenuAssetsMapCorners) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiCursorwImg));
	Runtime.Field(Self, FieldId::MenuAssetsSelectionCorners) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiCursorzImg));
	Runtime.Field(Self, FieldId::MenuAssetsBag) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiBagImg));
	Runtime.Field(Self, FieldId::MenuAssetsItemBackground) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetItemBackImg));
	Runtime.Field(Self, FieldId::MenuAssetsItemIcons) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetItemIconImg));
	Runtime.Field(Self, FieldId::MenuAssetsMain) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiMainImg));
	Runtime.Field(Self, FieldId::MenuAssetsCommand) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiCommandImg));
	Runtime.Field(Self, FieldId::MenuAssetsSkillIcons) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiSkillIconImg));
	Runtime.Field(Self, FieldId::MenuAssetsSkillBackground) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiSkillBackgroundImg));
	Runtime.Field(Self, FieldId::MenuAssetsPointButton) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiPointButtonImg));
	Runtime.Field(Self, FieldId::MenuAssetsWord) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetWordImg));
	Runtime.Field(Self, FieldId::MenuAssetsItemDifference) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetItemDiffImg));
	Runtime.Field(Self, FieldId::MenuAssetsNotification) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetUiTanhaoImg2));
	Runtime.Field(Self, FieldId::MenuAssetsCoverArrow) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetCoverArrowImg));
	Runtime.Field(Self, FieldId::MenuAssetsLargeNumbers) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetNumberLargeImg));
	Runtime.Field(Self, FieldId::MenuAssetsMediumNumbers) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetNumberMiddImg));
	Runtime.Field(Self, FieldId::MenuAssetsSmallNumbers) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetNumberSmallImg));
	Runtime.Field(Self, FieldId::MenuAssetsMissText) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetNumberMissImg));
}

GameValue MusicPlayerLogic::GetVolume(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	if (Runtime.Field(
			Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerInstance), FieldId::MusicPlayerVolumeControl) == 0)
	{
		return 0;
	}

	return Runtime.VolumeLevel(Runtime.Field(
		Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerInstance), FieldId::MusicPlayerVolumeControl));
}

void MusicPlayerLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	const GameValue MusicPlayer = Runtime.New(Kind::MusicPlayer);
	MusicPlayerLogic::InitializeMusicPlayerState(Runtime, MusicPlayer);
	Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerInstance) = MusicPlayer;
}

void MusicPlayerLogic::InitializeMusicPlayerState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void MusicPlayerLogic::LoopTrack(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	MusicPlayerLogic::Play(Runtime, Text, -1);
}

void MusicPlayerLogic::Play(Engine& Runtime, GameValue Path, GameValue Loops)
{
	GameValue Music = Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerInstance);
	GameValue* Live[] = {&Music, &Path};
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__, Live);
	Runtime.Field(Music, FieldId::MusicPlayerTrackPath) = Path;

	if (!Path)
	{
		return;
	}

	if (Runtime.Field(Music, FieldId::MusicPlayerActiveTrack))
	{
		MusicPlayerLogic::Stop(Runtime);
	}

	// Keep the selected song for unmute. A muted scene must not start a closed player.
	GameValue Volume = Runtime.Field(Music, FieldId::MusicPlayerVolume);

	if (Volume <= 0)
	{
		return;
	}

	try
	{
		GameValue Stream = Runtime.OpenResource(Path);
		GameValue Player = Runtime.CreatePlayer(Stream, Runtime.Intern(GameResource::MidiFormat));
		Runtime.Field(Music, FieldId::MusicPlayerActiveTrack) = Player;
		Runtime.PreparePlayer(Player);
		Runtime.PrefetchPlayer(Player);
		Runtime.SetLoopCount(Player, Loops);

		GameValue Control = Runtime.PlayerControl(Player, Runtime.Intern(GameResource::PlayerVolumeControl));
		Runtime.Check(Control, Kind::VolumeControl);
		Runtime.Field(Music, FieldId::MusicPlayerVolumeControl) = Control;
		Runtime.SetVolumeLevel(Control, Volume);
		Runtime.StartPlayer(Player);
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(Error.ExceptionObject);
	}
}

void MusicPlayerLogic::Restart(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);
	GameValue Music = Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerInstance);
	MusicPlayerLogic::Play(Runtime, Runtime.Field(Music, FieldId::MusicPlayerTrackPath), -1);
}

void MusicPlayerLogic::SetVolume(Engine& Runtime, GameValue Level)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	GameValue Music = Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerInstance);
	Runtime.Field(Music, FieldId::MusicPlayerVolume) = Level;

	if (Level <= 0)
	{
		MusicPlayerLogic::Stop(Runtime);
	}
	else if (!Runtime.Field(Music, FieldId::MusicPlayerActiveTrack))
	{
		MusicPlayerLogic::Restart(Runtime);
	}
	else
	{
		Runtime.SetVolumeLevel(Runtime.Field(Music, FieldId::MusicPlayerVolumeControl), Level);
	}
}

void MusicPlayerLogic::Stop(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);
	GameValue Music = Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerInstance);

	try
	{
		GameValue Player = Runtime.Field(Music, FieldId::MusicPlayerActiveTrack);

		if (Player)
		{
			Runtime.StopPlayer(Player);
			Runtime.ReleasePlayer(Player);
			Runtime.ClosePlayer(Player);
			Runtime.Field(Music, FieldId::MusicPlayerActiveTrack) = 0;
			Runtime.Field(Music, FieldId::MusicPlayerVolumeControl) = 0;
		}
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(Error.ExceptionObject);
	}
}

void ParagraphLogic::AdvanceText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ParagraphLinesPerPage) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::ParagraphVisibleCharacters), 1);
	Runtime.Field(Self, FieldId::ParagraphRevealColumn) =
		IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::ParagraphLines)), 1);
	const GameValue Lines = Runtime.Field(Self, FieldId::ParagraphLines);
	Runtime.Field(Self, FieldId::ParagraphRevealLine) =
		Runtime.TextLength(Runtime.At(Lines, Runtime.Field(Self, FieldId::ParagraphRevealColumn)));
}

void ParagraphLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue Lines = Runtime.Field(Self, FieldId::ParagraphLines);
	const GameValue TextColor = Runtime.Field(Self, FieldId::ParagraphTextColor);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY, Lines);
	const GameValue Anchor = Runtime.Field(Self, FieldId::ParagraphAnchor);
	const GameValue LinesPerPage = Runtime.Field(Self, FieldId::ParagraphLinesPerPage);
	const GameValue ScaledLinesPerPage =
		IntMath::Multiply(LinesPerPage, Runtime.Field(Self, FieldId::ParagraphCurrentPage));
	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::ParagraphLines));
	const GameValue SmallerDimension = std::min<GameValue>(
		Count, IntMath::Add(ScaledLinesPerPage, Runtime.Field(Self, FieldId::ParagraphCurrentPage)));
	const GameValue FontGetHeight = Runtime.FontHeight(Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont));
	DrawingContextLogic::SetColor(Runtime, Context, TextColor);

	for (GameValue TextIndex = ScaledLinesPerPage; TextIndex < SmallerDimension; TextIndex = IntMath::Add(TextIndex, 1))
	{
		if (TextIndex < Runtime.Field(Self, FieldId::ParagraphRevealColumn))
		{
			const GameValue SelectedStringRow = Runtime.At(Lines, TextIndex);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				SelectedStringRow,
				ScreenX,
				IntMath::Add(
					ScreenY, IntMath::Multiply(IntMath::Subtract(TextIndex, ScaledLinesPerPage), FontGetHeight)),
				Anchor);
		}
		else
		{
			if (TextIndex == Runtime.Field(Self, FieldId::ParagraphRevealColumn))
			{
				const GameValue SelectedStringRow = Runtime.At(Lines, TextIndex);
				const GameValue Substring =
					Runtime.Substring(SelectedStringRow, 0, Runtime.Field(Self, FieldId::ParagraphRevealLine));
				DrawingContextLogic::DrawString(Runtime,
					Context,
					Substring,
					ScreenX,
					IntMath::Add(
						ScreenY, IntMath::Multiply(IntMath::Subtract(TextIndex, ScaledLinesPerPage), FontGetHeight)),
					Anchor);
			}
		}
	}
}

bool ParagraphLogic::Finished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ParagraphLogic::HasMoreCharacters(Runtime, Self) == 0)
	{
		return false;
	}

	if (ParagraphLogic::HasMoreLines(Runtime, Self) == 0)
	{
		return false;
	}

	return ParagraphLogic::IsPageComplete(Runtime, Self) != 0;
}

bool ParagraphLogic::HasMoreCharacters(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RevealLine = Runtime.Field(Self, FieldId::ParagraphRevealLine);
	const GameValue Lines = Runtime.Field(Self, FieldId::ParagraphLines);
	return RevealLine >= Runtime.TextLength(Runtime.At(Lines, Runtime.Field(Self, FieldId::ParagraphRevealColumn)));
}

bool ParagraphLogic::HasMoreLines(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RevealColumn = Runtime.Field(Self, FieldId::ParagraphRevealColumn);

	if (RevealColumn >= IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::ParagraphLines)), 1))
	{
		return true;
	}

	const GameValue RevealColumn2 = Runtime.Field(Self, FieldId::ParagraphRevealColumn);
	const GameValue ColumnInPage = Runtime.Remainder(RevealColumn2, Runtime.Field(Self, FieldId::ParagraphCurrentPage));
	return ColumnInPage >= IntMath::Subtract(Runtime.Field(Self, FieldId::ParagraphCurrentPage), 1);
}

bool ParagraphLogic::IsPageComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LinesPerPage = Runtime.Field(Self, FieldId::ParagraphLinesPerPage);
	return LinesPerPage >= IntMath::Subtract(Runtime.Field(Self, FieldId::ParagraphVisibleCharacters), 1);
}

void ParagraphLogic::Reveal(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ParagraphLogic::IsPageComplete(Runtime, Self) != 0)
	{
		ParagraphLogic::AdvanceText(Runtime, Self);
		return;
	}

	if ((ParagraphLogic::HasMoreLines(Runtime, Self) != 0) && (ParagraphLogic::HasMoreCharacters(Runtime, Self) != 0))
	{
		if (ParagraphLogic::IsPageComplete(Runtime, Self) != 0)
		{
			return;
		}

		Runtime.Field(Self, FieldId::ParagraphLinesPerPage) =
			IntMath::Add(Runtime.Field(Self, FieldId::ParagraphLinesPerPage), 1);
		Runtime.Field(Self, FieldId::ParagraphRevealLine) = 0;
		const GameValue LinesPerPage = Runtime.Field(Self, FieldId::ParagraphLinesPerPage);
		Runtime.Field(Self, FieldId::ParagraphRevealColumn) =
			IntMath::Multiply(LinesPerPage, Runtime.Field(Self, FieldId::ParagraphCurrentPage));
		return;
	}

	const GameValue LinesPerPage2 = Runtime.Field(Self, FieldId::ParagraphLinesPerPage);
	const GameValue ScaledLinesPerPage =
		IntMath::Multiply(LinesPerPage2, Runtime.Field(Self, FieldId::ParagraphCurrentPage));
	Runtime.Field(Self, FieldId::ParagraphRevealColumn) =
		IntMath::Subtract(IntMath::Add(ScaledLinesPerPage, Runtime.Field(Self, FieldId::ParagraphCurrentPage)), 1);
	const GameValue Lines = Runtime.Field(Self, FieldId::ParagraphLines);
	Runtime.Field(Self, FieldId::ParagraphRevealLine) =
		Runtime.TextLength(Runtime.At(Lines, Runtime.Field(Self, FieldId::ParagraphRevealColumn)));
}

void ParagraphLogic::SetAnchor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ParagraphAnchor) = 17;
}

void ParagraphLogic::SetLines(Engine& Runtime, GameValue Self, GameValue StringList)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ParagraphLines) = StringList;
	const GameValue TextHeight = ParagraphLogic::TextHeight(Runtime, Self);

	if (WidgetLogic::Height(Runtime, Self) >= TextHeight)
	{
		Runtime.Field(Self, FieldId::ParagraphVisibleCharacters) = 1;
		Runtime.Field(Self, FieldId::ParagraphCurrentPage) = Runtime.Length(StringList);
	}
	else
	{
		const GameValue Height = WidgetLogic::Height(Runtime, Self);
		Runtime.Field(Self, FieldId::ParagraphCurrentPage) =
			Runtime.Divide(Height, Runtime.FontHeight(Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont)));
		const GameValue Count = Runtime.Length(StringList);
		Runtime.Field(Self, FieldId::ParagraphVisibleCharacters) =
			Runtime.Divide(Count, Runtime.Field(Self, FieldId::ParagraphCurrentPage));
		const GameValue Count2 = Runtime.Length(StringList);

		if (Runtime.Remainder(Count2, Runtime.Field(Self, FieldId::ParagraphCurrentPage)) != 0)
		{
			Runtime.Field(Self, FieldId::ParagraphVisibleCharacters) =
				IntMath::Add(Runtime.Field(Self, FieldId::ParagraphVisibleCharacters), 1);
		}
	}

	Runtime.Field(Self, FieldId::ParagraphRevealLine) = 0;
	Runtime.Field(Self, FieldId::ParagraphRevealColumn) = 0;
	Runtime.Field(Self, FieldId::ParagraphLinesPerPage) = 0;
}

void ParagraphLogic::SetPageMode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ParagraphPageMode) = 1;
}

void ParagraphLogic::SetText(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DefaultFont = Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont);
	ParagraphLogic::SetLines(
		Runtime, Self, GameRandomLogic::WrapText(Runtime, Text, DefaultFont, WidgetLogic::Width(Runtime, Self)));
}

void ParagraphLogic::SetTextColor(Engine& Runtime, GameValue Self, GameValue NewTextColor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ParagraphTextColor) = NewTextColor;
}

void ParagraphLogic::SetWrappedParagraph(
	Engine& Runtime, GameValue Self, GameValue StringList, GameValue WrapWidth, GameValue BoxHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::ParagraphTextColor) = Palette::White;
	WidgetLogic::ResizeTo(Runtime, Self, WrapWidth, BoxHeight);
	ParagraphLogic::SetLines(Runtime, Self, StringList);
	Runtime.Field(Self, FieldId::ParagraphPageMode) = 0;
}

GameValue ParagraphLogic::TextHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::ParagraphLines));
	return IntMath::Multiply(Count, Runtime.FontHeight(Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont)));
}

void ParagraphLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue RevealTicks = Runtime.Field(Self, FieldId::ParagraphRevealTicks);

	if (RevealTicks < Runtime.Field(Self, FieldId::ParagraphPageMode))
	{
		Runtime.Field(Self, FieldId::ParagraphRevealTicks) =
			IntMath::Add(Runtime.Field(Self, FieldId::ParagraphRevealTicks), 1);
		return;
	}

	Runtime.Field(Self, FieldId::ParagraphRevealTicks) = 0;

	if (ParagraphLogic::Finished(Runtime, Self) != 0)
	{
		return;
	}

	if (ParagraphLogic::HasMoreCharacters(Runtime, Self) != 0)
	{
		if (ParagraphLogic::HasMoreLines(Runtime, Self) != 0)
		{
			return;
		}

		Runtime.Field(Self, FieldId::ParagraphRevealLine) = 0;
		const GameValue LastLineIndex =
			IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::ParagraphLines)), 1);
		Runtime.Field(Self, FieldId::ParagraphRevealColumn) =
			std::min<GameValue>(LastLineIndex, IntMath::Add(Runtime.Field(Self, FieldId::ParagraphRevealColumn), 1));
		return;
	}

	const GameValue Lines = Runtime.Field(Self, FieldId::ParagraphLines);
	const GameValue StringLength =
		Runtime.TextLength(Runtime.At(Lines, Runtime.Field(Self, FieldId::ParagraphRevealColumn)));
	Runtime.Field(Self, FieldId::ParagraphRevealLine) = GameRandomLogic::Minimum(
		Runtime, StringLength, IntMath::Add(Runtime.Field(Self, FieldId::ParagraphRevealLine), 1));
}

void ParagraphLogic::WrapParagraphToBounds(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue WrapWidth, GameValue BoxHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ParagraphLogic::SetWrappedParagraph(Runtime,
		Self,
		GameRandomLogic::WrapText(
			Runtime, Text, Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont), WrapWidth),
		WrapWidth,
		BoxHeight);
}

void PictureLogic::BindBitmap(Engine& Runtime, GameValue Self, GameValue SourceBitmap)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageWidth = Runtime.BitmapWidth(SourceBitmap);
	PictureLogic::PlaceFullBitmap(Runtime, Self, SourceBitmap, ImageWidth, Runtime.BitmapHeight(SourceBitmap));
}

void PictureLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue SourceX = Runtime.Field(Self, FieldId::PictureSourceX);
	const GameValue SourceY = Runtime.Field(Self, FieldId::PictureSourceY);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	const GameValue Height = WidgetLogic::Height(Runtime, Self);
	const GameValue Transform = Runtime.Field(Self, FieldId::PictureTransform);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY, Runtime.Field(Self, FieldId::PictureImage));
	PictureLogic::DrawContent(Runtime,
		Self,
		Context,
		SourceX,
		SourceY,
		Width,
		Height,
		Transform,
		ScreenX,
		ScreenY,
		Runtime.Field(Self, FieldId::PictureAnchor));
}

void PictureLogic::DrawContent(Engine& Runtime,
	GameValue Self,
	GameValue Context,
	GameValue X,
	GameValue Y,
	GameValue RegionWidth,
	GameValue RegionHeight,
	GameValue TransformMode,
	GameValue TargetX,
	GameValue TargetY,
	GameValue AnchorMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (RegionWidth <= 0)
	{
		return;
	}

	if (RegionHeight <= 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::PictureImage) == 0)
	{
		return;
	}

	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Runtime.Field(Self, FieldId::PictureImage),
		X,
		Y,
		RegionWidth,
		RegionHeight,
		TransformMode,
		TargetX,
		TargetY,
		AnchorMode);
}

GameValue PictureLogic::GetAnchor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PictureAnchor);
}

void PictureLogic::PlaceCroppedBitmap(Engine& Runtime,
	GameValue Self,
	GameValue SourceBitmap,
	GameValue CropX,
	GameValue CropY,
	GameValue CropWidth,
	GameValue CropHeight,
	GameValue OriginX,
	GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::PictureTransform) = 0;
	Runtime.Field(Self, FieldId::PictureAnchor) = 0;
	Runtime.Field(Self, FieldId::PictureImage) = SourceBitmap;
	PictureLogic::SetOffset(Runtime, Self, CropX, CropY);
	WidgetLogic::ResizeTo(Runtime, Self, CropWidth, CropHeight);
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
}

void PictureLogic::PlaceFullBitmap(
	Engine& Runtime, GameValue Self, GameValue SourceBitmap, GameValue CropWidth, GameValue CropHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PictureLogic::SetHorizontalCrop(Runtime, Self, SourceBitmap, 0, CropWidth, CropHeight);
}

void PictureLogic::ResizeToImage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageWidth = Runtime.BitmapWidth(Runtime.Field(Self, FieldId::PictureImage));
	WidgetLogic::ResizeTo(Runtime, Self, ImageWidth, Runtime.BitmapHeight(Runtime.Field(Self, FieldId::PictureImage)));
}

void PictureLogic::SetAnchor(Engine& Runtime, GameValue Self, GameValue NewAnchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PictureAnchor) = NewAnchor;
}

void PictureLogic::SetHorizontalCrop(
	Engine& Runtime, GameValue Self, GameValue SourceBitmap, GameValue CropX, GameValue CropWidth, GameValue CropHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PictureLogic::PlaceCroppedBitmap(Runtime, Self, SourceBitmap, CropX, 0, CropWidth, CropHeight, 0, 0);
}

void PictureLogic::SetImage(Engine& Runtime, GameValue Self, GameValue SourceBitmap)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PictureImage) = SourceBitmap;
}

void PictureLogic::SetOffset(Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PictureSourceX) = OffsetX;
	Runtime.Field(Self, FieldId::PictureSourceY) = OffsetY;
}

void PictureLogic::SetTransform(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PictureTransform) = 2;
}

GameValue WidgetLogic::AbsoluteX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::WidgetParent) == 0)
	{
		return 0;
	}

	const GameValue Left = Runtime.Field(Self, FieldId::WidgetLeft);
	return IntMath::Add(Left, WidgetLogic::AbsoluteX(Runtime, Runtime.Field(Self, FieldId::WidgetParent)));
}

GameValue WidgetLogic::AbsoluteY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::WidgetParent) == 0)
	{
		return 0;
	}

	const GameValue Top = Runtime.Field(Self, FieldId::WidgetTop);
	return IntMath::Add(Top, WidgetLogic::AbsoluteY(Runtime, Runtime.Field(Self, FieldId::WidgetParent)));
}

GameValue WidgetLogic::BottomEdge(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Top = Runtime.Field(Self, FieldId::WidgetTop);
	return IntMath::Add(Top, Runtime.Field(Self, FieldId::WidgetHeight));
}

void WidgetLogic::Draw(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue WidgetLogic::GetBounds(Engine& Runtime, GameValue Self, GameValue IncomingBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bounds = Runtime.New(Kind::Bounds);
	const GameValue Left = Runtime.Field(Self, FieldId::WidgetLeft);
	const GameValue Top = Runtime.Field(Self, FieldId::WidgetTop);
	const GameValue Width = Runtime.Field(Self, FieldId::WidgetWidth);
	BoundsLogic::InitializeBoundsState(Runtime, Bounds, Left, Top, Width, Runtime.Field(Self, FieldId::WidgetHeight));
	return Bounds;
}

GameValue WidgetLogic::GetPosition(Engine& Runtime, GameValue Self, GameValue IncomingPoint)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Point = Runtime.New(Kind::Point);
	const GameValue Left = Runtime.Field(Self, FieldId::WidgetLeft);
	PointLogic::SetCoordinates(Runtime, Point, Left, Runtime.Field(Self, FieldId::WidgetTop));
	return Point;
}

bool WidgetLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool WidgetLogic::HandlesInput(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetInputEnabled);
}

GameValue WidgetLogic::Height(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetHeight);
}

void WidgetLogic::InitializeWidgetBounds(Engine& Runtime,
	GameValue Self,
	GameValue OriginX,
	GameValue OriginY,
	GameValue InitialWidth,
	GameValue InitialHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WidgetParent) = 0;
	Runtime.Field(Self, FieldId::WidgetLeft) = 0;
	Runtime.Field(Self, FieldId::WidgetTop) = 0;
	Runtime.Field(Self, FieldId::WidgetWidth) = 0;
	Runtime.Field(Self, FieldId::WidgetHeight) = 0;
	Runtime.Field(Self, FieldId::WidgetDrawEnabled) = 1;
	Runtime.Field(Self, FieldId::WidgetEnabled) = 1;
	Runtime.Field(Self, FieldId::WidgetVisible) = 1;
	Runtime.Field(Self, FieldId::WidgetInputEnabled) = 1;
	Runtime.Field(Self, FieldId::WidgetLeft) = OriginX;
	Runtime.Field(Self, FieldId::WidgetTop) = OriginY;
	Runtime.Field(Self, FieldId::WidgetWidth) = InitialWidth;
	Runtime.Field(Self, FieldId::WidgetHeight) = InitialHeight;
}

void WidgetLogic::InitializeWidgetState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WidgetParent) = 0;
	Runtime.Field(Self, FieldId::WidgetLeft) = 0;
	Runtime.Field(Self, FieldId::WidgetTop) = 0;
	Runtime.Field(Self, FieldId::WidgetWidth) = 0;
	Runtime.Field(Self, FieldId::WidgetHeight) = 0;
	Runtime.Field(Self, FieldId::WidgetDrawEnabled) = 1;
	Runtime.Field(Self, FieldId::WidgetEnabled) = 1;
	Runtime.Field(Self, FieldId::WidgetVisible) = 1;
	Runtime.Field(Self, FieldId::WidgetInputEnabled) = 1;
}

bool WidgetLogic::IsDrawEnabled(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetDrawEnabled);
}

bool WidgetLogic::IsEnabled(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetEnabled);
}

bool WidgetLogic::IsVisible(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetVisible);
}

GameValue WidgetLogic::LocalX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetLeft);
}

GameValue WidgetLogic::LocalY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetTop);
}

void WidgetLogic::MoveBy(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue NewLeft = IntMath::Add(Runtime.Field(Self, FieldId::WidgetLeft), DeltaX);
	WidgetLogic::MoveTo(Runtime, Self, NewLeft, IntMath::Add(Runtime.Field(Self, FieldId::WidgetTop), DeltaY));
}

void WidgetLogic::MoveTo(Engine& Runtime, GameValue Self, GameValue TargetX, GameValue TargetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = Runtime.Field(Self, FieldId::WidgetWidth);
	Behavior::WidgetSetBounds(Runtime, Self, TargetX, TargetY, Width, Runtime.Field(Self, FieldId::WidgetHeight));
}

void WidgetLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WidgetParent) = WidgetGroup;
}

void WidgetLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue IncomingWidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WidgetParent) = 0;
}

void WidgetLogic::OnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue WidgetLogic::ParentGroup(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetParent);
}

GameValue WidgetLogic::ParentScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::WidgetParentScene(Runtime, Runtime.Field(Self, FieldId::WidgetParent));
}

void WidgetLogic::ResizeBy(Engine& Runtime, GameValue Self, GameValue DeltaWidth, GameValue DeltaHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue NewWidth = IntMath::Add(Runtime.Field(Self, FieldId::WidgetWidth), DeltaWidth);
	WidgetLogic::ResizeTo(
		Runtime, Self, NewWidth, IntMath::Add(Runtime.Field(Self, FieldId::WidgetHeight), DeltaHeight));
}

void WidgetLogic::ResizeTo(Engine& Runtime, GameValue Self, GameValue TargetWidth, GameValue TargetHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Left = Runtime.Field(Self, FieldId::WidgetLeft);
	Behavior::WidgetSetBounds(Runtime, Self, Left, Runtime.Field(Self, FieldId::WidgetTop), TargetWidth, TargetHeight);
}

GameValue WidgetLogic::RightEdge(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Left = Runtime.Field(Self, FieldId::WidgetLeft);
	return IntMath::Add(Left, Runtime.Field(Self, FieldId::WidgetWidth));
}

GameValue WidgetLogic::ScreenX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetLeft);
}

GameValue WidgetLogic::ScreenY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetTop);
}

void WidgetLogic::SetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Top2 =
		Runtime.Field(Self, FieldId::WidgetLeft) != Left || Runtime.Field(Self, FieldId::WidgetTop) != Top;
	Runtime.Field(Self, FieldId::WidgetLeft) = Left;
	Runtime.Field(Self, FieldId::WidgetTop) = Top;
	Runtime.Field(Self, FieldId::WidgetWidth) = Width;
	Runtime.Field(Self, FieldId::WidgetHeight) = Height;

	if (Top2 == 0)
	{
		return;
	}

	Behavior::WidgetOnMove(Runtime, Self, Left, Top);
}

void WidgetLogic::SetBoundsFromRectangle(Engine& Runtime, GameValue Self, GameValue Bounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Left = Runtime.Field(Bounds, FieldId::BoundsLeft);
	const GameValue Top = Runtime.Field(Bounds, FieldId::BoundsTop);
	const GameValue Width = Runtime.Field(Bounds, FieldId::BoundsWidth);
	Behavior::WidgetSetBounds(Runtime, Self, Left, Top, Width, Runtime.Field(Bounds, FieldId::BoundsHeight));
}

void WidgetLogic::SetDrawEnabled(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WidgetDrawEnabled) = Enabled;
}

void WidgetLogic::SetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WidgetEnabled) = Enabled;
}

void WidgetLogic::SetVisible(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WidgetVisible) = Enabled;
}

void WidgetLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue WidgetLogic::Width(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WidgetWidth);
}

GameValue WidgetGroupLogic::AddChild(Engine& Runtime, GameValue Self, GameValue Widget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Widget == 0)
	{
		return 0;
	}

	if (Runtime.Is(Widget, Kind::WidgetGroup) != 0)
	{
		GameValue Index = Self;

		while (Index != 0)
		{
			if (Index == Widget)
			{
				return 0;
			}

			Index = WidgetLogic::ParentGroup(Runtime, Index);
		}
	}

	if (WidgetLogic::ParentGroup(Runtime, Widget) != 0)
	{
		WidgetGroupLogic::RemoveChild(Runtime, WidgetLogic::ParentGroup(Runtime, Widget), Widget);
	}

	Runtime.AppendElement(Runtime.Field(Self, FieldId::WidgetGroupChildren), Widget);
	Behavior::WidgetOnAttach(Runtime, Widget, Self);
	Behavior::WidgetGroupChildAdded(Runtime, Self, Widget);
	return Widget;
}

void WidgetGroupLogic::ChildAdded(Engine& Runtime, GameValue Self, GameValue IncomingWidget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue WidgetGroupLogic::ChildAt(Engine& Runtime, GameValue Self, GameValue ChildIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ChildIndex < 0)
	{
		return 0;
	}

	if (ChildIndex >= Runtime.Length(Runtime.Field(Self, FieldId::WidgetGroupChildren)))
	{
		return 0;
	}

	const GameValue ChildrenEntry = Runtime.At(Runtime.Field(Self, FieldId::WidgetGroupChildren), ChildIndex);
	Runtime.Check(ChildrenEntry, Kind::Widget);
	return ChildrenEntry;
}

GameValue WidgetGroupLogic::ChildCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::WidgetGroupChildren));
}

void WidgetGroupLogic::ChildRemoved(Engine& Runtime, GameValue Self, GameValue IncomingWidget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void WidgetGroupLogic::ClearChildren(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue ChildrenIndex = 0; ChildrenIndex < Runtime.Length(Runtime.Field(Self, FieldId::WidgetGroupChildren));
		ChildrenIndex = IntMath::Add(ChildrenIndex, 1))
	{
		const GameValue ChildAt = WidgetGroupLogic::ChildAt(
			Runtime, Self, IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::WidgetGroupChildren)), 1));
		Behavior::WidgetOnDetach(Runtime, ChildAt, Self);
		Behavior::WidgetGroupChildRemoved(Runtime, Self, ChildAt);
	}

	Runtime.ClearCollection(Runtime.Field(Self, FieldId::WidgetGroupChildren));
}

void WidgetGroupLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	Behavior::WidgetGroupDrawContent(Runtime, Self, Context);
	Behavior::WidgetGroupDrawChildren(Runtime, Self, Context);
}

void WidgetGroupLogic::DrawChildren(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	DrawingContextLogic::Translate(Runtime, Context, ScreenX, ScreenY);

	for (GameValue ChildrenIndex = 0; ChildrenIndex < Runtime.Length(Runtime.Field(Self, FieldId::WidgetGroupChildren));
		ChildrenIndex = IntMath::Add(ChildrenIndex, 1))
	{
		Behavior::WidgetDraw(Runtime, WidgetGroupLogic::ChildAt(Runtime, Self, ChildrenIndex), Context);
	}

	const GameValue AdjustedScreenX = IntMath::Subtract(0, ScreenX);
	DrawingContextLogic::Translate(Runtime, Context, AdjustedScreenX, IntMath::Subtract(0, ScreenY));
}

void WidgetGroupLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool WidgetGroupLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue VectorSize = Runtime.Length(Runtime.Field(Self, FieldId::WidgetGroupChildren));

	while (true)
	{
		VectorSize = IntMath::Add(VectorSize, -1);

		if (VectorSize >= 0)
		{
			const GameValue ChildAt = WidgetGroupLogic::ChildAt(Runtime, Self, VectorSize);

			if (WidgetLogic::HandlesInput(Runtime, ChildAt) != 0 &&
				Behavior::WidgetHandleInput(Runtime, ChildAt, EventType, ButtonMask) == 0)
			{
				return false;
			}
		}
		else
		{
			break;
		}
	}

	return WidgetLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void WidgetGroupLogic::InitializeGroupBounds(Engine& Runtime,
	GameValue Self,
	GameValue OriginX,
	GameValue OriginY,
	GameValue InitialWidth,
	GameValue InitialHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetBounds(Runtime, Self, OriginX, OriginY, InitialWidth, InitialHeight);
	const GameValue Children = Runtime.New(Kind::Vector);
	Runtime.Field(Self, FieldId::WidgetGroupChildren) = Children;
	Runtime.Field(Self, FieldId::WidgetGroupNeedsDepthSort) = 0;
}

void WidgetGroupLogic::InitializeWidgetGroupState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	const GameValue Children = Runtime.New(Kind::Vector);
	Runtime.Field(Self, FieldId::WidgetGroupChildren) = Children;
	Runtime.Field(Self, FieldId::WidgetGroupNeedsDepthSort) = 0;
}

void WidgetGroupLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool WidgetGroupLogic::RemoveChild(Engine& Runtime, GameValue Self, GameValue Widget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.RemoveElement(Runtime.Field(Self, FieldId::WidgetGroupChildren), Widget) == 0)
	{
		return false;
	}

	Behavior::WidgetOnDetach(Runtime, Widget, Self);
	Behavior::WidgetGroupChildRemoved(Runtime, Self, Widget);
	return true;
}

void WidgetGroupLogic::RequestDepthSort(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WidgetGroupNeedsDepthSort) = 1;
}

void WidgetGroupLogic::Tick(Engine& Runtime, GameValue Group)
{
	GameValue* Live[] = {&Group};
	Frame Scope(Runtime, Group, __FUNCTION__, Live);

	if (!Behavior::WidgetIsEnabled(Runtime, Group))
	{
		return;
	}

	Behavior::WidgetGroupOnTick(Runtime, Group);
	GameValue Children = Runtime.Field(Group, FieldId::WidgetGroupChildren);

	// Removal shifts the next child into this slot. Notify it before deleting the slot.
	for (GameValue Index = 0; Index < Runtime.Length(Children);)
	{
		GameValue Child = WidgetGroupLogic::ChildAt(Runtime, Group, Index);

		if (Behavior::WidgetIsVisible(Runtime, Child))
		{
			++Index;
			continue;
		}

		Behavior::WidgetOnDetach(Runtime, Child, Group);
		Behavior::WidgetGroupChildRemoved(Runtime, Group, Child);
		Runtime.RemoveElementAt(Children, Index);
	}

	for (GameValue Index = 0; Index < Runtime.Length(Children); ++Index)
	{
		GameValue Child = WidgetGroupLogic::ChildAt(Runtime, Group, Index);
		Behavior::WidgetTick(Runtime, Child);
	}

	if (!Runtime.Field(Group, FieldId::WidgetGroupNeedsDepthSort))
	{
		return;
	}

	Runtime.Field(Group, FieldId::WidgetGroupNeedsDepthSort) = 0;
	GameValue Count = Runtime.Length(Children);

	// Preserve the original swap order. Equal-height sprites can overlap.
	for (GameValue Front = 0; Front < Count; ++Front)
	{
		for (GameValue Other = Front + 1; Other < Count; ++Other)
		{
			GameValue First = WidgetGroupLogic::ChildAt(Runtime, Group, Front);
			GameValue Second = WidgetGroupLogic::ChildAt(Runtime, Group, Other);
			GameValue FirstY = Behavior::WidgetScreenY(Runtime, First);

			if (FirstY > Behavior::WidgetScreenY(Runtime, Second))
			{
				Runtime.SetElement(Children, Second, Front);
				Runtime.SetElement(Children, First, Other);
			}
		}
	}
}

GameValue WidgetGroupLogic::TopChild(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Length(Runtime.Field(Self, FieldId::WidgetGroupChildren)) <= 0)
	{
		return 0;
	}

	const GameValue VectorLastElement = Runtime.LastElement(Runtime.Field(Self, FieldId::WidgetGroupChildren));
	Runtime.Check(VectorLastElement, Kind::Widget);
	return VectorLastElement;
}
