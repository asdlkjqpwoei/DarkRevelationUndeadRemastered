#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameFontsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameFonts, __FUNCTION__);

	Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont) = Runtime.SelectFont(0, 0, 8);
}

void GameFontsLogic::InitializeGameFontsState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue SpriteTransformLogic::Compose(Engine& Runtime, GameValue FirstTransform, GameValue SecondTransform)
{
	Frame Scope(Runtime, Kind::SpriteTransform, __FUNCTION__);

	return Runtime.At(
		Runtime.At(Runtime.Static(Kind::SpriteTransform, Shared::SpriteTransformCombinations), FirstTransform),
		SecondTransform);
}

void SpriteTransformLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SpriteTransform, __FUNCTION__);

	Runtime.Fill(Runtime.Array(Kind::ArrayOfInt, 8), 0, {5, 4, 7, 6, 2, 3, 0, 1});
	Runtime.Fill(Runtime.Array(Kind::ArrayOfInt, 8), 0, {6, 7, 4, 5, 1, 0, 1, 2});
	const GameValue Combinations = Runtime.Array(Kind::ArrayOfObject, 8);
	const GameValue Numbers = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Numbers, 0, GameTables::SpriteTransformCombinations0);
	Runtime.At(Combinations, 0) = Numbers;
	const GameValue Numbers2 = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Numbers2, 0, GameTables::SpriteTransformCombinations1);
	Runtime.At(Combinations, 1) = Numbers2;
	const GameValue Numbers3 = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Numbers3, 0, GameTables::SpriteTransformCombinations2);
	Runtime.At(Combinations, 2) = Numbers3;
	const GameValue Numbers4 = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Numbers4, 0, GameTables::SpriteTransformCombinations3);
	Runtime.At(Combinations, 3) = Numbers4;
	const GameValue Numbers5 = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Numbers5, 0, GameTables::SpriteTransformCombinations4);
	Runtime.At(Combinations, 4) = Numbers5;
	const GameValue Numbers6 = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Numbers6, 0, GameTables::SpriteTransformCombinations5);
	Runtime.At(Combinations, 5) = Numbers6;
	const GameValue Numbers7 = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Numbers7, 0, GameTables::SpriteTransformCombinations6);
	Runtime.At(Combinations, 6) = Numbers7;
	const GameValue Numbers8 = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Numbers8, 0, GameTables::SpriteTransformCombinations7);
	Runtime.At(Combinations, 7) = Numbers8;
	Runtime.Static(Kind::SpriteTransform, Shared::SpriteTransformCombinations) = Combinations;
}

void SpriteTransformLogic::InitializeSpriteTransformState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue AppBootstrapLogic::CreateFirstScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SoundPrompt = Runtime.New(Kind::SoundPrompt);
	SoundPromptLogic::PrepareSoundPrompt(Runtime, SoundPrompt);
	return SoundPrompt;
}

GameValue AppBootstrapLogic::GetApplication(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AppBootstrapApplication);
}

void AppBootstrapLogic::InitializeAppBootstrapState(Engine& Runtime, GameValue Self, GameValue UndeadApp)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::AppBootstrapApplication) = UndeadApp;
}

bool AppBootstrapLogic::IsBack(Engine& Runtime, GameValue Self, GameValue InputCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return InputCode == -7;
}

bool AppBootstrapLogic::IsConfirm(Engine& Runtime, GameValue Self, GameValue InputCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return InputCode == -6;
}

void ImageFactoryLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ImageFactory, __FUNCTION__);

	Runtime.Static(Kind::ImageFactory, Shared::ImageFactoryBitmap) = Runtime.CreateBitmap(1, 1);
	const GameValue Rows = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(Rows, 0) = Runtime.Static(Kind::ImageFactory, Shared::ImageFactoryBitmap);
}

void ErrorScreenLogic::InitializeErrorScreenState(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetErrorText(Self, Runtime.Intern(GameText::ErrorScreenCreateLine1), Text, 100, 0);
}

void GameCanvasLogic::AllocateCanvas(Engine& Runtime,
	GameValue Self,
	GameValue GameLoop,
	GameValue BufferMode,
	GameValue CanvasWidth,
	GameValue CanvasHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GameCanvasLoop) = GameLoop;
	Runtime.Field(Self, FieldId::GameCanvasBackBuffer) = Runtime.CreateBitmap(CanvasWidth, CanvasHeight);

	if (BufferMode == 1)
	{
		const GameValue RegionRenderer = Runtime.New(Kind::RegionRenderer);
		RegionRendererLogic::InitializeRegionRendererState(
			Runtime, RegionRenderer, Runtime.BitmapContext(Runtime.Field(Self, FieldId::GameCanvasBackBuffer)));
		Runtime.Field(Self, FieldId::GameCanvasContext) = RegionRenderer;
		return;
	}

	const GameValue DrawingContext = Runtime.New(Kind::DrawingContext);
	DrawingContextLogic::BindGraphics(
		Runtime, DrawingContext, Runtime.BitmapContext(Runtime.Field(Self, FieldId::GameCanvasBackBuffer)));
	Runtime.Field(Self, FieldId::GameCanvasContext) = DrawingContext;
}

void GameCanvasLogic::HideNotify(Engine& Runtime, GameValue Self)
{
	GameValue* Live[] = {&Self};
	Frame Scope(Runtime, Self, __FUNCTION__, Live);

	GameLoopLogic::OnHide(Runtime, Runtime.Field(Self, FieldId::GameCanvasLoop));
}

GameValue GameCanvasLogic::KeyMask(Engine& Runtime, GameValue Canvas, GameValue Key)
{
	GameValue* Live[] = {&Canvas};
	Frame Scope(Runtime, Canvas, __FUNCTION__, Live);
	GameValue Loop = Runtime.Field(Canvas, FieldId::GameCanvasLoop);
	GameValue App = GameLoopLogic::GetBootstrap(Runtime, Loop);

	if (AppBootstrapLogic::IsConfirm(Runtime, App, Key))
	{
		return 32;
	}

	if (AppBootstrapLogic::IsBack(Runtime, App, Key))
	{
		return 64;
	}

	// The alternate character codes belong to the original phone keypad, below desktop bindings.
	constexpr std::string_view Aliases = "rtyfghvbnmju";
	constexpr std::string_view Digits = "1234567890#*";

	for (size_t Index = 0; Index < Digits.size(); ++Index)
	{
		if (Key == Digits[Index] || Key == Aliases[Index])
		{
			return GameValue(1) << (Index + 10);
		}
	}

	switch (Runtime.GameAction(Canvas, Key))
	{
		case 1:
		{
			return 1;
		}
		case 6:
		{
			return 2;
		}
		case 2:
		{
			return 4;
		}
		case 5:
		{
			return 8;
		}
		case 8:
		{
			return 16;
		}
		default:
		{
			return 0;
		}
	}
}

void GameCanvasLogic::KeyPressed(Engine& Runtime, GameValue Self, GameValue Key)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Loop = Runtime.Field(Self, FieldId::GameCanvasLoop);
	GameLoopLogic::PressKey(Runtime, Loop, GameCanvasLogic::KeyMask(Runtime, Self, Key));
}

void GameCanvasLogic::KeyReleased(Engine& Runtime, GameValue Self, GameValue Key)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Loop = Runtime.Field(Self, FieldId::GameCanvasLoop);
	GameLoopLogic::ReleaseKey(Runtime, Loop, GameCanvasLogic::KeyMask(Runtime, Self, Key));
}

void GameCanvasLogic::Paint(Engine& Runtime, GameValue Self, GameValue Canvas)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (GameLoopLogic::BackgroundImage(Runtime, Runtime.Field(Self, FieldId::GameCanvasLoop)) != 0)
	{
		Runtime.DrawImage(
			Canvas, GameLoopLogic::BackgroundImage(Runtime, Runtime.Field(Self, FieldId::GameCanvasLoop)), 0, 0, 0);
	}

	const GameValue Loop = Runtime.Field(Self, FieldId::GameCanvasLoop);
	GameLoopLogic::Draw(Runtime, Loop, Runtime.Field(Self, FieldId::GameCanvasContext));
	const GameValue BackBuffer = Runtime.Field(Self, FieldId::GameCanvasBackBuffer);
	const GameValue CanvasOffsetX = GameLoopLogic::CanvasOffsetX(Runtime, Runtime.Field(Self, FieldId::GameCanvasLoop));
	Runtime.DrawImage(Canvas,
		BackBuffer,
		CanvasOffsetX,
		GameLoopLogic::CanvasOffsetY(Runtime, Runtime.Field(Self, FieldId::GameCanvasLoop)),
		20);
}

void GameCanvasLogic::PointerDragged(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void GameCanvasLogic::PointerPressed(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::SetPointer(Runtime, Runtime.Field(Self, FieldId::GameCanvasLoop), PointerX, PointerY);
}

void GameCanvasLogic::PointerReleased(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void GameCanvasLogic::ShowNotify(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::OnShow(Runtime, Runtime.Field(Self, FieldId::GameCanvasLoop));
}

void CanvasDefaultsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::CanvasDefaults, __FUNCTION__);

	Runtime.Static(Kind::CanvasDefaults, Shared::CanvasDefaultsApplicationStarted) = 1;
	Runtime.Static(Kind::CanvasDefaults, Shared::CanvasDefaultsStyledTextEnabled) = 1;
}

void CanvasDefaultsLogic::InitializeCanvasDefaultsState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void RegionRendererLogic::DrawRegion(Engine& Runtime,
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

	GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));

	if (IntMath::And(Anchor, 1) != 0)
	{
		ScreenX = IntMath::Subtract(ScreenX, IntMath::ShiftRight(Width, 1));
	}
	else
	{
		if (IntMath::And(Anchor, 8) != 0)
		{
			ScreenX = IntMath::Subtract(ScreenX, Width);
		}
	}

	if (IntMath::And(Anchor, 2) != 0)
	{
		ScreenY = IntMath::Subtract(ScreenY, IntMath::ShiftRight(Height, 1));
	}
	else
	{
		if (IntMath::And(Anchor, 32) != 0)
		{
			ScreenY = IntMath::Subtract(ScreenY, Height);
		}
	}

	const GameValue Clip = DrawingContextLogic::GetClip(Runtime, Self, 0);

	if (Transform == 0)
	{
		Runtime.IntersectClip(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, Width, Height);
		const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
		const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, SourceX);
		Runtime.DrawImage(Graphics, SourceBitmap, AdjustedScreenX, IntMath::Subtract(ScreenY, SourceY), 0);
		DrawingContextLogic::RestoreClip(Runtime, Self, Clip);
		return;
	}

	GameValue CropX = SourceX;
	GameValue CropY = SourceY;
	GameValue CropWidth = Width;
	GameValue CropHeight = Height;
	const GameValue ImageWidth = Runtime.BitmapWidth(SourceBitmap);
	const GameValue ImageHeight = Runtime.BitmapHeight(SourceBitmap);

	switch (int(Transform))
	{
		case 1:
		{
			CropY = IntMath::Subtract(IntMath::Subtract(ImageHeight, SourceY), Height);
			break;
		}
		case 2:
		{
			CropX = IntMath::Subtract(IntMath::Subtract(ImageWidth, SourceX), Width);
			break;
		}
		case 3:
		{
			CropX = IntMath::Subtract(IntMath::Subtract(ImageWidth, SourceX), Width);
			CropY = IntMath::Subtract(IntMath::Subtract(ImageHeight, SourceY), Height);
			break;
		}
		case 4:
		{
			CropWidth = Height;
			CropHeight = Width;
			CropX = SourceY;
			CropY = SourceX;
			break;
		}
		case 5:
		{
			CropWidth = Height;
			CropHeight = Width;
			CropX = IntMath::Subtract(IntMath::Subtract(ImageHeight, SourceY), Height);
			CropY = SourceX;
			break;
		}
		case 6:
		{
			CropWidth = Height;
			CropHeight = Width;
			CropX = SourceY;
			CropY = IntMath::Subtract(IntMath::Subtract(ImageWidth, SourceX), Width);
			break;
		}
		case 7:
		{
			CropWidth = Height;
			CropHeight = Width;
			CropX = IntMath::Subtract(IntMath::Subtract(ImageHeight, SourceY), Height);
			CropY = IntMath::Subtract(IntMath::Subtract(ImageWidth, SourceX), Width);
			break;
		}
		default:
		{
			break;
		}
	}

	Runtime.IntersectClip(
		Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, CropWidth, CropHeight);
	const GameValue DirectUtilsGetDirectGraphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	const GameValue AdjustedScreenX2 = IntMath::Subtract(ScreenX, CropX);
	const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, CropY);
	const GameValue TargetX = 0;

	GameValue TransformFlags = 0;

	switch (int(Transform))
	{
		case 1:
		{
			TransformFlags = 16384;
			break;
		}
		case 2:
		{
			TransformFlags = 8192;
			break;
		}
		case 3:
		{
			TransformFlags = 180;
			break;
		}
		case 4:
		{
			TransformFlags = 8462;
			break;
		}
		case 5:
		{
			TransformFlags = 270;
			break;
		}
		case 6:
		{
			TransformFlags = 90;
			break;
		}
		case 7:
		{
			TransformFlags = 8282;
			break;
		}
		default:
		{
			TransformFlags = 0;
			break;
		}
	}

	Runtime.DrawTransformedImage(
		DirectUtilsGetDirectGraphics, SourceBitmap, AdjustedScreenX2, AdjustedScreenY, TargetX, TransformFlags);
	DrawingContextLogic::RestoreClip(Runtime, Self, Clip);
}

void RegionRendererLogic::InitializeRegionRendererState(Engine& Runtime, GameValue Self, GameValue Canvas)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::BindGraphics(Runtime, Self, Canvas);
}

void BackgroundLayerLogic::DrawContent(Engine& Runtime,
	GameValue Self,
	GameValue Context,
	GameValue X,
	GameValue Y,
	GameValue ViewportWidth,
	GameValue ViewportHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 0; Index < Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile);
		Index = IntMath::Add(Index, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), Index) != 0)
		{
			const GameValue ImageWidth =
				Runtime.BitmapWidth(Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), Index));
			const GameValue ImageHeight =
				Runtime.BitmapHeight(Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), Index));
			const GameValue AdjustedX =
				IntMath::Add(X, Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerEntryX), Index));
			const GameValue AdjustedY =
				IntMath::Add(Y, Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerEntryY), Index));

			if (Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerHorizontalFlags), Index) == 0 ||
				Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerVerticalFlags), Index) == 0)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerHorizontalFlags), Index) == 0)
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerVerticalFlags), Index) == 0)
					{
						if (AdjustedX > -SpriteAnchor::MaxTravel - ImageWidth &&
							AdjustedY > -SpriteAnchor::MaxTravel - ImageHeight &&
							AdjustedX < ViewportWidth + SpriteAnchor::MaxTravel &&
							AdjustedY < ViewportHeight + SpriteAnchor::MaxTravel)
						{
							const GameValue LayerBitmap =
								Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), Index);
							DrawingContextLogic::DrawTransformedImage(Runtime,
								Context,
								LayerBitmap,
								AdjustedX,
								AdjustedY,
								0,
								Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImageIndices), Index));
						}
					}
					else
					{
						GameValue Index2 = Runtime.Remainder(AdjustedY, ImageHeight);

						if (ImageHeight > 0 && Index2 <= 0)
						{
							while (Index2 > -SpriteAnchor::MaxTravel)
							{
								Index2 -= ImageHeight;
							}
						}

						while (Index2 < ViewportHeight + SpriteAnchor::MaxTravel)
						{
							if (Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImageIndices), Index) == 0)
							{
								DrawingContextLogic::DrawImage(Runtime,
									Context,
									Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), Index),
									AdjustedX,
									Index2,
									0);
							}
							else
							{
								const GameValue LayerBitmap =
									Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), Index);
								DrawingContextLogic::DrawTransformedImage(Runtime,
									Context,
									LayerBitmap,
									AdjustedX,
									Index2,
									0,
									Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImageIndices), Index));
							}

							Index2 = IntMath::Add(Index2, ImageHeight);
						}
					}
				}
				else
				{
					GameValue Index2 = Runtime.Remainder(AdjustedX, ImageWidth);

					// Retain the edge tile when the viewport crosses a wrap between frames.
					if (ImageWidth > 0 && Index2 <= 0)
					{
						while (Index2 > -SpriteAnchor::MaxTravel)
						{
							Index2 -= ImageWidth;
						}
					}

					while (Index2 < ViewportWidth + SpriteAnchor::MaxTravel)
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImageIndices), Index) == 0)
						{
							DrawingContextLogic::DrawImage(Runtime,
								Context,
								Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), Index),
								Index2,
								AdjustedY,
								0);
						}
						else
						{
							const GameValue LayerBitmap =
								Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), Index);
							DrawingContextLogic::DrawTransformedImage(Runtime,
								Context,
								LayerBitmap,
								Index2,
								AdjustedY,
								0,
								Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImageIndices), Index));
						}

						Index2 = IntMath::Add(Index2, ImageWidth);
					}
				}
			}
		}
	}
}

GameValue BackgroundLayerLogic::GetEntryCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BackgroundLayerEntryCount);
}

GameValue BackgroundLayerLogic::GetHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BackgroundLayerHeight);
}

GameValue BackgroundLayerLogic::GetImageIndexAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImageIndexs), Index);
}

GameValue BackgroundLayerLogic::GetResourceAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerResources), Index);
}

GameValue BackgroundLayerLogic::GetTransformAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerTransforms), Index);
}

GameValue BackgroundLayerLogic::GetWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BackgroundLayerWidth);
}

GameValue BackgroundLayerLogic::GetXAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerXs), Index);
}

GameValue BackgroundLayerLogic::GetYAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerYs), Index);
}

void BackgroundLayerLogic::LoadImages(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue SheetIndex = 0; SheetIndex < Runtime.Length(Runtime.Field(Self, FieldId::BackgroundLayerImageNames));
		SheetIndex = IntMath::Add(SheetIndex, 1))
	{
		const GameValue Images = Runtime.Field(Self, FieldId::BackgroundLayerImages);
		Runtime.At(Images, SheetIndex) = AssetLoaderLogic::LoadImageResource(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImageNames), SheetIndex));
	}
}

void BackgroundLayerLogic::ReadBackgroundLayerRecord(
	Engine& Runtime, GameValue Self, GameValue IncomingBackgroundLayerSet, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BackgroundLayerWidth) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::BackgroundLayerHeight) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile) = Runtime.ReadUnsignedByte(DataInputStream);
	Runtime.Field(Self, FieldId::BackgroundLayerImageNames) =
		Runtime.Array(Kind::ArrayOfObject, Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile));
	Runtime.Field(Self, FieldId::BackgroundLayerImages) =
		Runtime.Array(Kind::ArrayOfObject, Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile));
	Runtime.Field(Self, FieldId::BackgroundLayerEntryX) =
		Runtime.Array(Kind::ArrayOfShort, Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile));
	Runtime.Field(Self, FieldId::BackgroundLayerEntryY) =
		Runtime.Array(Kind::ArrayOfShort, Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile));
	Runtime.Field(Self, FieldId::BackgroundLayerImageIndices) =
		Runtime.Array(Kind::ArrayOfByte, Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile));
	Runtime.Field(Self, FieldId::BackgroundLayerHorizontalFlags) =
		Runtime.Array(Kind::ArrayOfBool, Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile));
	Runtime.Field(Self, FieldId::BackgroundLayerVerticalFlags) =
		Runtime.Array(Kind::ArrayOfBool, Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile));

	for (GameValue Index = 0; Index < Runtime.Field(Self, FieldId::BackgroundLayerEntryCountFromFile);
		Index = IntMath::Add(Index, 1))
	{
		const GameValue ImageNames = Runtime.Field(Self, FieldId::BackgroundLayerImageNames);
		Runtime.At(ImageNames, Index) = Runtime.ReadModifiedUtf(DataInputStream);
		Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerEntryX), Index) =
			int16_t(Runtime.ReadShort(DataInputStream));
		Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerEntryY), Index) =
			int16_t(Runtime.ReadShort(DataInputStream));
		const GameValue ImageIndices = Runtime.Field(Self, FieldId::BackgroundLayerImageIndices);
		Runtime.At(ImageIndices, Index) = int8_t(Runtime.ReadByte(DataInputStream));
		const GameValue HorizontalFlags = Runtime.Field(Self, FieldId::BackgroundLayerHorizontalFlags);
		Runtime.At(HorizontalFlags, Index) = int8_t(Runtime.ReadBoolean(DataInputStream));
		const GameValue VerticalFlags = Runtime.Field(Self, FieldId::BackgroundLayerVerticalFlags);
		Runtime.At(VerticalFlags, Index) = int8_t(Runtime.ReadBoolean(DataInputStream));
	}

	Runtime.Field(Self, FieldId::BackgroundLayerEntryCount) = Runtime.ReadUnsignedByte(DataInputStream);
	Runtime.Field(Self, FieldId::BackgroundLayerResources) =
		Runtime.Array(Kind::ArrayOfObject, Runtime.Field(Self, FieldId::BackgroundLayerEntryCount));
	Runtime.Field(Self, FieldId::BackgroundLayerXs) =
		Runtime.Array(Kind::ArrayOfShort, Runtime.Field(Self, FieldId::BackgroundLayerEntryCount));
	Runtime.Field(Self, FieldId::BackgroundLayerYs) =
		Runtime.Array(Kind::ArrayOfShort, Runtime.Field(Self, FieldId::BackgroundLayerEntryCount));
	Runtime.Field(Self, FieldId::BackgroundLayerImageIndexs) =
		Runtime.Array(Kind::ArrayOfByte, Runtime.Field(Self, FieldId::BackgroundLayerEntryCount));
	Runtime.Field(Self, FieldId::BackgroundLayerTransforms) =
		Runtime.Array(Kind::ArrayOfByte, Runtime.Field(Self, FieldId::BackgroundLayerEntryCount));

	for (GameValue Index2 = 0; Index2 < Runtime.Field(Self, FieldId::BackgroundLayerEntryCount);
		Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Resources = Runtime.Field(Self, FieldId::BackgroundLayerResources);
		Runtime.At(Resources, Index2) = Runtime.ReadModifiedUtf(DataInputStream);
		Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerXs), Index2) =
			int16_t(Runtime.ReadShort(DataInputStream));
		Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerYs), Index2) =
			int16_t(Runtime.ReadShort(DataInputStream));
		const GameValue ImageIndexs = Runtime.Field(Self, FieldId::BackgroundLayerImageIndexs);
		Runtime.At(ImageIndexs, Index2) = int8_t(Runtime.ReadByte(DataInputStream));
		const GameValue Transforms = Runtime.Field(Self, FieldId::BackgroundLayerTransforms);
		Runtime.At(Transforms, Index2) = int8_t(Runtime.ReadByte(DataInputStream));
	}
}

void BackgroundLayerLogic::ReleaseImages(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue SheetIndex = 0; SheetIndex < Runtime.Length(Runtime.Field(Self, FieldId::BackgroundLayerImageNames));
		SheetIndex = IntMath::Add(SheetIndex, 1))
	{
		Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerImages), SheetIndex) = 0;
	}
}

void AnimationClipLogic::DrawFrame(Engine& Runtime,
	GameValue Clip,
	GameValue Graphics,
	GameValue Action,
	GameValue FrameIndex,
	GameValue OriginX,
	GameValue OriginY,
	GameValue Facing)
{
	GameValue* Live[] = {&Clip, &Graphics};
	Frame Scope(Runtime, Clip, __FUNCTION__, Live);

	GameValue Sequence = Runtime.At(Runtime.Field(Clip, FieldId::AnimationClipSequences), Action);
	GameValue Pose =
		Runtime.At(Sequence, IntMath::Multiply(FrameIndex, LayoutRules::AnimationClipDrawFramePoseSpacing));
	GameValue Parts = Runtime.At(Runtime.Field(Clip, FieldId::AnimationClipPoses), Pose);
	GameValue Images = Runtime.Field(Clip, FieldId::AnimationClipSheets);

	// A pose is an ordered list of (sheet, region, transform, offset X, offset Y).
	for (GameValue Part = 0; Part < Runtime.Length(Parts); Part += 5)
	{
		GameValue Sheet = Runtime.At(Parts, Part);
		GameValue Region = Runtime.At(Parts, Part + 1) * 4;
		GameValue Transform = Runtime.At(Parts, Part + 2);
		GameValue OffsetX = Runtime.At(Parts, Part + 3);
		GameValue OffsetY = Runtime.At(Parts, Part + 4);
		GameValue Regions = Runtime.At(Runtime.Field(Clip, FieldId::AnimationClipRegions), Sheet);
		GameValue SourceX = Runtime.At(Regions, Region);
		GameValue SourceY = Runtime.At(Regions, Region + 1);
		GameValue Width = Runtime.At(Regions, Region + 2);
		GameValue Height = Runtime.At(Regions, Region + 3);
		GameValue FinalTransform = SpriteTransformLogic::Compose(Runtime, Transform, Facing);

		if (Facing == 2)
		{
			OffsetX = -OffsetX - (Transform < 4 ? Width : Height);
		}
		else if (Facing == 1)
		{
			OffsetY = -OffsetY - (Transform < 4 ? Height : Width);
		}

		OrderedCall(Behavior::DrawingContextDrawRegion,
			Runtime,
			{Graphics,
				Runtime.At(Images, Sheet),
				SourceX,
				SourceY,
				Width,
				Height,
				FinalTransform,
				IntMath::Add(OffsetX, OriginX),
				IntMath::Add(OffsetY, OriginY),
				0});
	}
}

GameValue AnimationClipLogic::GetName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimationClipName);
}

GameValue AnimationClipLogic::HoldTicks(Engine& Runtime, GameValue Self, GameValue Index, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Sequence = Runtime.At(Runtime.Field(Self, FieldId::AnimationClipSequences), Index);
	return Runtime.At(Sequence, IntMath::Add(IntMath::Multiply(FrameIndex, 3), 1));
}

bool AnimationClipLogic::IsLastFrame(Engine& Runtime, GameValue Self, GameValue Index, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return FrameIndex >=
		IntMath::Subtract(
			Runtime.Divide(Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::AnimationClipSequences), Index)), 3),
			1);
}

void AnimationClipLogic::LoadSheets(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AnimationClipLoaded) != 0)
	{
		return;
	}

	for (GameValue SheetPathIndex = 0;
		SheetPathIndex < Runtime.Length(Runtime.Field(Self, FieldId::AnimationClipSheetPaths));
		SheetPathIndex = IntMath::Add(SheetPathIndex, 1))
	{
		const GameValue Sheets = Runtime.Field(Self, FieldId::AnimationClipSheets);
		Runtime.At(Sheets, SheetPathIndex) = AssetLoaderLogic::LoadImageResource(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::AnimationClipSheetPaths), SheetPathIndex));
	}

	Runtime.Field(Self, FieldId::AnimationClipLoaded) = 1;
}

GameValue AnimationClipLogic::PoseIndex(Engine& Runtime, GameValue Self, GameValue Index, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Sequence = Runtime.At(Runtime.Field(Self, FieldId::AnimationClipSequences), Index);
	return Runtime.At(Sequence, IntMath::Multiply(FrameIndex, 3));
}

void AnimationClipLogic::ReadAnimationClipRecord(Engine& Runtime, GameValue Clip, GameValue Stream)
{
	GameValue* Live[] = {&Clip, &Stream};
	Frame Scope(Runtime, Clip, __FUNCTION__, Live);

	Runtime.Field(Clip, FieldId::AnimationClipName) = Runtime.ReadModifiedUtf(Stream);

	GameValue SheetCount = Runtime.ReadUnsignedByte(Stream);
	Runtime.Field(Clip, FieldId::AnimationClipSheets) = Runtime.Array(Kind::ArrayOfObject, SheetCount);
	GameValue Names = Runtime.Array(Kind::ArrayOfObject, SheetCount);
	Runtime.Field(Clip, FieldId::AnimationClipSheetPaths) = Names;
	GameValue Sheets = Runtime.Array(Kind::ArrayOfObject, SheetCount);
	Runtime.Field(Clip, FieldId::AnimationClipRegions) = Sheets;

	for (GameValue Sheet = 0; Sheet < SheetCount; ++Sheet)
	{
		Runtime.At(Names, Sheet) = Runtime.ReadModifiedUtf(Stream);
		GameValue Values = 4 * Runtime.ReadUnsignedByte(Stream);
		GameValue Rectangles = Runtime.Array(Kind::ArrayOfShort, Values);
		Runtime.At(Sheets, Sheet) = Rectangles;

		for (GameValue Index = 0; Index < Values; ++Index)
		{
			Runtime.At(Rectangles, Index) = Runtime.ReadShort(Stream);
		}
	}

	GameValue PoseCount = Runtime.ReadUnsignedByte(Stream);
	GameValue Poses = Runtime.Array(Kind::ArrayOfObject, PoseCount);
	Runtime.Field(Clip, FieldId::AnimationClipPoses) = Poses;

	for (GameValue Pose = 0; Pose < PoseCount; ++Pose)
	{
		GameValue Values = 5 * Runtime.ReadUnsignedByte(Stream);
		GameValue Parts = Runtime.Array(Kind::ArrayOfShort, Values);
		Runtime.At(Poses, Pose) = Parts;

		for (GameValue Part = 0; Part < Values; Part += 5)
		{
			Runtime.At(Parts, Part) = Runtime.ReadByte(Stream);
			Runtime.At(Parts, Part + 1) = Runtime.ReadByte(Stream);
			Runtime.At(Parts, Part + 2) = Runtime.ReadByte(Stream);
			Runtime.At(Parts, Part + 3) = Runtime.ReadShort(Stream);
			Runtime.At(Parts, Part + 4) = Runtime.ReadShort(Stream);
		}
	}

	GameValue ActionCount = Runtime.ReadUnsignedByte(Stream);
	GameValue Actions = Runtime.Array(Kind::ArrayOfObject, ActionCount);
	Runtime.Field(Clip, FieldId::AnimationClipSequences) = Actions;

	for (GameValue Action = 0; Action < ActionCount; ++Action)
	{
		GameValue Values = 3 * Runtime.ReadUnsignedByte(Stream);
		GameValue Frames = Runtime.Array(Kind::ArrayOfShort, Values);
		Runtime.At(Actions, Action) = Frames;

		for (GameValue Offset = 0; Offset < Values; Offset += 3)
		{
			Runtime.At(Frames, Offset) = Runtime.ReadUnsignedByte(Stream);
			Runtime.At(Frames, Offset + 1) = Runtime.ReadShort(Stream);
			Runtime.At(Frames, Offset + 2) = Runtime.ReadByte(Stream);
		}
	}
}

void AnimationClipLogic::ReleaseSheets(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue SheetPathIndex = 0;
		SheetPathIndex < Runtime.Length(Runtime.Field(Self, FieldId::AnimationClipSheetPaths));
		SheetPathIndex = IntMath::Add(SheetPathIndex, 1))
	{
		Runtime.At(Runtime.Field(Self, FieldId::AnimationClipSheets), SheetPathIndex) = 0;
	}

	Runtime.Field(Self, FieldId::AnimationClipLoaded) = 0;
}

GameValue BackgroundLayerSetLogic::GetHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BackgroundLayerSetHeight);
}

GameValue BackgroundLayerSetLogic::GetLayerAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers), Index);
}

GameValue BackgroundLayerSetLogic::GetResourceName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BackgroundLayerSetResourceName);
}

GameValue BackgroundLayerSetLogic::GetWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BackgroundLayerSetWidth);
}

GameValue BackgroundLayerSetLogic::LayerCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers));
}

void BackgroundLayerSetLogic::LoadLayers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue BackgroundLayerIndex = 0;
		BackgroundLayerIndex < Runtime.Length(Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers));
		BackgroundLayerIndex = IntMath::Add(BackgroundLayerIndex, 1))
	{
		BackgroundLayerLogic::LoadImages(Runtime,
			Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers), BackgroundLayerIndex));
	}
}

void BackgroundLayerSetLogic::ReadBackgroundLayerSetRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BackgroundLayerSetResourceName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::BackgroundLayerSetWidth) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::BackgroundLayerSetHeight) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers) =
		Runtime.Array(Kind::ArrayOfObject, Runtime.ReadByte(DataInputStream));

	for (GameValue BackgroundLayerIndex = 0;
		BackgroundLayerIndex < Runtime.Length(Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers));
		BackgroundLayerIndex = IntMath::Add(BackgroundLayerIndex, 1))
	{
		const GameValue BackgroundLayers = Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers);
		const GameValue BackgroundLayer = Runtime.New(Kind::BackgroundLayer);
		BackgroundLayerLogic::ReadBackgroundLayerRecord(Runtime, BackgroundLayer, Self, DataInputStream);
		Runtime.At(BackgroundLayers, BackgroundLayerIndex) = BackgroundLayer;
	}
}

void BackgroundLayerSetLogic::ReleaseLayers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue BackgroundLayerIndex = 0;
		BackgroundLayerIndex < Runtime.Length(Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers));
		BackgroundLayerIndex = IntMath::Add(BackgroundLayerIndex, 1))
	{
		BackgroundLayerLogic::ReleaseImages(Runtime,
			Runtime.At(Runtime.Field(Self, FieldId::BackgroundLayerSetBackgroundLayers), BackgroundLayerIndex));
	}
}

void MapTileLogic::DrawContent(Engine& Runtime,
	GameValue Self,
	GameValue Context,
	GameValue X,
	GameValue Y,
	GameValue RegionWidth,
	GameValue RegionHeight,
	GameValue CropWidth,
	GameValue CropHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RemainingHeight = CropHeight;
	const GameValue RemainingWidth = RegionHeight;
	const GameValue Y2 = Y;
	const GameValue TileSheet = Runtime.Field(Self, FieldId::MapTileImage);

	if (TileSheet == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::MapTileTileRegions) == 0)
	{
		return;
	}

	if (IntMath::Or(CropWidth, RemainingHeight) <= 0)
	{
		return;
	}

	if (CropWidth < RegionWidth)
	{
		return;
	}

	if (RemainingHeight < RemainingWidth)
	{
		return;
	}

	const GameValue TileWidth = TileMapLogic::GetTileWidth(Runtime, Runtime.Field(Self, FieldId::MapTileTileMap));
	const GameValue TileHeight = TileMapLogic::GetTileHeight(Runtime, Runtime.Field(Self, FieldId::MapTileTileMap));

	for (GameValue Index = RegionWidth; Index < CropWidth; Index = IntMath::Add(Index, 1))
	{
		const GameValue ScaledIndex = IntMath::Multiply(IntMath::Subtract(Index, RegionWidth), TileWidth);

		for (GameValue Index2 = RemainingWidth; Index2 < RemainingHeight; Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue ScaledIndex2 = IntMath::Multiply(IntMath::Subtract(Index2, RemainingWidth), TileHeight);
			const GameValue Tile = Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MapTileTiles), Index), Index2);

			if (Tile >= 0)
			{
				const GameValue TileRegion =
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MapTileTileRegions), Tile), 0);
				const GameValue TileRegion2 =
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MapTileTileRegions), Tile), 1);
				const GameValue AdjustedX = IntMath::Add(X, ScaledIndex);
				Behavior::DrawingContextDrawRegion(Runtime,
					Context,
					TileSheet,
					TileRegion,
					TileRegion2,
					TileWidth,
					TileHeight,
					0,
					AdjustedX,
					IntMath::Add(Y2, ScaledIndex2),
					0);
			}
		}
	}
}

GameValue MapTileLogic::GetTile(Engine& Runtime, GameValue Self, GameValue Column, GameValue Row)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MapTileTiles), Column), Row);
}

void MapTileLogic::LoadImageResource(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::MapTileImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Field(Self, FieldId::MapTileImagePath));
	const GameValue ImageWidth = Runtime.BitmapWidth(Runtime.Field(Self, FieldId::MapTileImage));
	const GameValue ImageHeight = Runtime.BitmapHeight(Runtime.Field(Self, FieldId::MapTileImage));
	const GameValue ScaledImageWidth =
		Runtime.Divide(ImageWidth, TileMapLogic::GetTileWidth(Runtime, Runtime.Field(Self, FieldId::MapTileTileMap)));
	const GameValue Index =
		Runtime.Divide(ImageHeight, TileMapLogic::GetTileHeight(Runtime, Runtime.Field(Self, FieldId::MapTileTileMap)));
	Runtime.Field(Self, FieldId::MapTileTileRegions) =
		Runtime.Matrix(Kind::ArrayOfInt, {IntMath::Multiply(ScaledImageWidth, Index), 2});

	for (GameValue TileRegionIndex = 0;
		TileRegionIndex < Runtime.Length(Runtime.Field(Self, FieldId::MapTileTileRegions));
		TileRegionIndex = IntMath::Add(TileRegionIndex, 1))
	{
		const GameValue TileRegion = Runtime.At(Runtime.Field(Self, FieldId::MapTileTileRegions), TileRegionIndex);
		const GameValue TileColumn = Runtime.Remainder(TileRegionIndex, ScaledImageWidth);
		Runtime.At(TileRegion, 0) = IntMath::Multiply(
			TileColumn, TileMapLogic::GetTileWidth(Runtime, Runtime.Field(Self, FieldId::MapTileTileMap)));
		const GameValue TileRegion2 = Runtime.At(Runtime.Field(Self, FieldId::MapTileTileRegions), TileRegionIndex);
		const GameValue ScaledIndex = Runtime.Divide(TileRegionIndex, ScaledImageWidth);
		Runtime.At(TileRegion2, 1) = IntMath::Multiply(
			ScaledIndex, TileMapLogic::GetTileHeight(Runtime, Runtime.Field(Self, FieldId::MapTileTileMap)));
	}
}

void MapTileLogic::ReadMapTileRecord(Engine& Runtime, GameValue Self, GameValue TileMap, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::MapTileTileMap) = TileMap;
	Runtime.Field(Self, FieldId::MapTileImagePath) = Runtime.ReadModifiedUtf(DataInputStream);
	const GameValue Columns = TileMapLogic::GetColumns(Runtime, TileMap);
	const GameValue Rows = TileMapLogic::GetRows(Runtime, TileMap);
	Runtime.Field(Self, FieldId::MapTileTiles) = Runtime.Matrix(Kind::ArrayOfShort, {Columns, Rows});

	for (GameValue Index = 0; Index < Columns; Index = IntMath::Add(Index, 1))
	{
		for (GameValue Index2 = 0; Index2 < Rows; Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue Tile = Runtime.At(Runtime.Field(Self, FieldId::MapTileTiles), Index);
			Runtime.At(Tile, Index2) = int16_t(Runtime.ReadShort(DataInputStream));
		}
	}
}

void MapTileLogic::ReleaseImage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::MapTileImage) = 0;
	Runtime.Field(Self, FieldId::MapTileTileRegions) = 0;
}

void MapTileLogic::SetTile(Engine& Runtime, GameValue Self, GameValue Column, GameValue Row, GameValue TileIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Tile = Runtime.At(Runtime.Field(Self, FieldId::MapTileTiles), Column);
	Runtime.At(Tile, Row) = int16_t(TileIndex);
}

void TileMapLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Columns = Runtime.Field(Self, FieldId::TileMapColumns);
	const GameValue Rows = Runtime.Field(Self, FieldId::TileMapRows);

	for (GameValue MapTileIndex = 0; MapTileIndex < Runtime.Length(Runtime.Field(Self, FieldId::TileMapMapTiles));
		MapTileIndex = IntMath::Add(MapTileIndex, 1))
	{
		MapTileLogic::DrawContent(Runtime,
			Runtime.At(Runtime.Field(Self, FieldId::TileMapMapTiles), MapTileIndex),
			Context,
			X,
			Y,
			0,
			0,
			Columns,
			Rows);
	}
}

GameValue TileMapLogic::GetColumns(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TileMapColumns);
}

GameValue TileMapLogic::GetLayerAt(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::TileMapMapTiles), 0);
}

GameValue TileMapLogic::GetPixelHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TileMapPixelHeight);
}

GameValue TileMapLogic::GetPixelWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TileMapPixelWidth);
}

GameValue TileMapLogic::GetResourceName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TileMapResourceName);
}

GameValue TileMapLogic::GetRows(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TileMapRows);
}

GameValue TileMapLogic::GetTileHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TileMapTileHeight);
}

GameValue TileMapLogic::GetTileWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TileMapTileWidth);
}

void TileMapLogic::LoadTiles(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue MapTileIndex = 0; MapTileIndex < Runtime.Length(Runtime.Field(Self, FieldId::TileMapMapTiles));
		MapTileIndex = IntMath::Add(MapTileIndex, 1))
	{
		MapTileLogic::LoadImageResource(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::TileMapMapTiles), MapTileIndex));
	}
}

void TileMapLogic::ReadTileMapRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TileMapResourceName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::TileMapTileWidth) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::TileMapTileHeight) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::TileMapColumns) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::TileMapRows) = Runtime.ReadShort(DataInputStream);
	const GameValue TileWidth = Runtime.Field(Self, FieldId::TileMapTileWidth);
	Runtime.Field(Self, FieldId::TileMapPixelWidth) =
		IntMath::Multiply(TileWidth, Runtime.Field(Self, FieldId::TileMapColumns));
	const GameValue TileHeight = Runtime.Field(Self, FieldId::TileMapTileHeight);
	Runtime.Field(Self, FieldId::TileMapPixelHeight) =
		IntMath::Multiply(TileHeight, Runtime.Field(Self, FieldId::TileMapRows));
	Runtime.Field(Self, FieldId::TileMapMapTiles) =
		Runtime.Array(Kind::ArrayOfObject, Runtime.ReadUnsignedByte(DataInputStream));

	for (GameValue MapTileIndex = 0; MapTileIndex < Runtime.Length(Runtime.Field(Self, FieldId::TileMapMapTiles));
		MapTileIndex = IntMath::Add(MapTileIndex, 1))
	{
		const GameValue MapTiles = Runtime.Field(Self, FieldId::TileMapMapTiles);
		const GameValue MapTile = Runtime.New(Kind::MapTile);
		MapTileLogic::ReadMapTileRecord(Runtime, MapTile, Self, DataInputStream);
		Runtime.At(MapTiles, MapTileIndex) = MapTile;
	}
}

void TileMapLogic::ReleaseTiles(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue MapTileIndex = 0; MapTileIndex < Runtime.Length(Runtime.Field(Self, FieldId::TileMapMapTiles));
		MapTileIndex = IntMath::Add(MapTileIndex, 1))
	{
		MapTileLogic::ReleaseImage(Runtime, Runtime.At(Runtime.Field(Self, FieldId::TileMapMapTiles), MapTileIndex));
	}
}

void BackgroundStripLogic::DrawChildren(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Width =
		BackgroundLayerLogic::GetWidth(Runtime, Runtime.Field(Self, FieldId::BackgroundStripBackgroundLayer));
	const GameValue Height =
		BackgroundLayerLogic::GetHeight(Runtime, Runtime.Field(Self, FieldId::BackgroundStripBackgroundLayer));
	const GameValue ScrollX = Width == 100 ? ScreenX : Runtime.Divide(IntMath::Multiply(ScreenX, Width), 100);
	const GameValue ScrollY = Height == 100 ? ScreenY : Runtime.Divide(IntMath::Multiply(ScreenY, Height), 100);
	const GameValue Layer = Runtime.Field(Self, FieldId::BackgroundStripBackgroundLayer);
	Scope.SetAnchor({Self, Layer, 0, ScrollX, ScrollY});
	DrawingContextLogic::Translate(Runtime, Context, ScrollX, ScrollY);

	for (GameValue ChildCountIndex = 0; ChildCountIndex < WidgetGroupLogic::ChildCount(Runtime, Self);
		ChildCountIndex = IntMath::Add(ChildCountIndex, 1))
	{
		Behavior::WidgetDraw(Runtime, WidgetGroupLogic::ChildAt(Runtime, Self, ChildCountIndex), Context);
	}

	OrderedCall(DrawingContextLogic::Translate,
		Runtime,
		{Context, IntMath::Subtract(0, ScrollX), IntMath::Subtract(0, ScrollY)});
}

void BackgroundStripLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BackgroundStripBackgroundLayer) == 0)
	{
		return;
	}

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue ClipWidth = DrawingContextLogic::ClipWidth(Runtime, Context);
	const GameValue ClipHeight = DrawingContextLogic::ClipHeight(Runtime, Context);
	const GameValue Width =
		BackgroundLayerLogic::GetWidth(Runtime, Runtime.Field(Self, FieldId::BackgroundStripBackgroundLayer));
	const GameValue Height =
		BackgroundLayerLogic::GetHeight(Runtime, Runtime.Field(Self, FieldId::BackgroundStripBackgroundLayer));

	const GameValue ScrollX = Width == 100 ? ScreenX : Runtime.Divide(IntMath::Multiply(ScreenX, Width), 100);
	const GameValue ScrollY = Height == 100 ? ScreenY : Runtime.Divide(IntMath::Multiply(ScreenY, Height), 100);
	const GameValue Layer = Runtime.Field(Self, FieldId::BackgroundStripBackgroundLayer);
	Scope.SetAnchor({Self, Layer, 0, ScrollX, ScrollY});
	BackgroundLayerLogic::DrawContent(Runtime, Layer, Context, ScrollX, ScrollY, ClipWidth, ClipHeight);
}

void BackgroundStripLogic::InitializeBackgroundStripState(
	Engine& Runtime, GameValue Self, GameValue IncomingLayerViewport, GameValue BackgroundLayer)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetSpriteMotion(Self, SpriteMotion::Rigid);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Runtime.Field(Self, FieldId::BackgroundStripBackgroundLayer) = BackgroundLayer;
	Runtime.Field(Self, FieldId::BackgroundStripAnimatedSprites) = 0;
	Runtime.Field(Self, FieldId::BackgroundStripAnimatedSprites) =
		Runtime.Array(Kind::ArrayOfObject, BackgroundLayerLogic::GetEntryCount(Runtime, BackgroundLayer));

	for (GameValue AnimatedSpriteIndex = 0;
		AnimatedSpriteIndex < Runtime.Length(Runtime.Field(Self, FieldId::BackgroundStripAnimatedSprites));
		AnimatedSpriteIndex = IntMath::Add(AnimatedSpriteIndex, 1))
	{
		const GameValue AnimatedSprites = Runtime.Field(Self, FieldId::BackgroundStripAnimatedSprites);
		const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
		const GameValue Animation = AssetLoaderLogic::FindAnimation(
			Runtime, BackgroundLayerLogic::GetResourceAt(Runtime, BackgroundLayer, AnimatedSpriteIndex));
		AnimatedSpriteLogic::BindClipAtAction(Runtime,
			AnimatedSprite,
			Animation,
			BackgroundLayerLogic::GetTransformAt(Runtime, BackgroundLayer, AnimatedSpriteIndex));
		Runtime.At(AnimatedSprites, AnimatedSpriteIndex) = AnimatedSprite;
		const GameValue AnimatedSprite2 =
			Runtime.At(Runtime.Field(Self, FieldId::BackgroundStripAnimatedSprites), AnimatedSpriteIndex);
		const GameValue XAt = BackgroundLayerLogic::GetXAt(Runtime, BackgroundLayer, AnimatedSpriteIndex);
		WidgetLogic::MoveTo(
			Runtime, AnimatedSprite2, XAt, BackgroundLayerLogic::GetYAt(Runtime, BackgroundLayer, AnimatedSpriteIndex));
		const GameValue AnimatedSprite3 =
			Runtime.At(Runtime.Field(Self, FieldId::BackgroundStripAnimatedSprites), AnimatedSpriteIndex);
		Behavior::AnimatedSpriteSetTransform(Runtime,
			AnimatedSprite3,
			BackgroundLayerLogic::GetImageIndexAt(Runtime, BackgroundLayer, AnimatedSpriteIndex));
		Behavior::WidgetGroupAddChild(Runtime,
			Self,
			Runtime.At(Runtime.Field(Self, FieldId::BackgroundStripAnimatedSprites), AnimatedSpriteIndex));
	}
}

GameValue LayerViewportLogic::BottomEdge(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Height =
		BackgroundLayerSetLogic::GetHeight(Runtime, Runtime.Field(Self, FieldId::LayerViewportBackgroundLayerSet));
	return IntMath::Subtract(Height, WidgetLogic::Height(Runtime, Self));
}

void LayerViewportLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Clip = DrawingContextLogic::GetClip(Runtime, Context, 0);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::IntersectClip(Runtime, Context, ScreenX, ScreenY, Width, WidgetLogic::Height(Runtime, Self));
	WidgetGroupLogic::Draw(Runtime, Self, Context);
	DrawingContextLogic::RestoreClip(Runtime, Context, Clip);
}

GameValue LayerViewportLogic::GetLayerSet(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::LayerViewportBackgroundLayerSet);
}

GameValue LayerViewportLogic::GetStripAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::LayerViewportBackgroundStrips), Index);
}

void LayerViewportLogic::InitializeLayerViewportState(
	Engine& Runtime, GameValue Self, GameValue BackgroundLayerSet, GameValue ViewportWidth, GameValue ViewportHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Runtime.Field(Self, FieldId::LayerViewportBackgroundLayerSet) = BackgroundLayerSet;
	Runtime.Field(Self, FieldId::LayerViewportBackgroundStrips) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Runtime.Field(Self, FieldId::LayerViewportBackgroundStrips) =
		Runtime.Array(Kind::ArrayOfObject, BackgroundLayerSetLogic::LayerCount(Runtime, BackgroundLayerSet));

	for (GameValue BackgroundStripIndex = 0;
		BackgroundStripIndex < Runtime.Length(Runtime.Field(Self, FieldId::LayerViewportBackgroundStrips));
		BackgroundStripIndex = IntMath::Add(BackgroundStripIndex, 1))
	{
		const GameValue BackgroundStrips = Runtime.Field(Self, FieldId::LayerViewportBackgroundStrips);
		const GameValue BackgroundStrip = Runtime.New(Kind::BackgroundStrip);
		BackgroundStripLogic::InitializeBackgroundStripState(Runtime,
			BackgroundStrip,
			Self,
			BackgroundLayerSetLogic::GetLayerAt(Runtime, BackgroundLayerSet, BackgroundStripIndex));
		Runtime.At(BackgroundStrips, BackgroundStripIndex) = BackgroundStrip;
		Behavior::WidgetGroupAddChild(Runtime,
			Self,
			Runtime.At(Runtime.Field(Self, FieldId::LayerViewportBackgroundStrips), BackgroundStripIndex));
	}

	WidgetLogic::ResizeTo(Runtime, Self, ViewportWidth, ViewportHeight);
}

void LayerViewportLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	BackgroundLayerSetLogic::LoadLayers(Runtime, Runtime.Field(Self, FieldId::LayerViewportBackgroundLayerSet));
}

void LayerViewportLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	BackgroundLayerSetLogic::ReleaseLayers(Runtime, Runtime.Field(Self, FieldId::LayerViewportBackgroundLayerSet));
}

GameValue LayerViewportLogic::RightEdge(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width =
		BackgroundLayerSetLogic::GetWidth(Runtime, Runtime.Field(Self, FieldId::LayerViewportBackgroundLayerSet));
	return IntMath::Subtract(Width, WidgetLogic::Width(Runtime, Self));
}

void LayerViewportLogic::ScrollTo(Engine& Runtime, GameValue Self, GameValue ScrollOffset)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue BackgroundStripIndex = 0;
		BackgroundStripIndex < Runtime.Length(Runtime.Field(Self, FieldId::LayerViewportBackgroundStrips));
		BackgroundStripIndex = IntMath::Add(BackgroundStripIndex, 1))
	{
		const GameValue BackgroundStrip =
			Runtime.At(Runtime.Field(Self, FieldId::LayerViewportBackgroundStrips), BackgroundStripIndex);
		WidgetLogic::MoveTo(Runtime, BackgroundStrip, IntMath::Subtract(0, ScrollOffset), 0);
	}
}

void TileViewportLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	if (Runtime.Field(Self, FieldId::TileViewportTileMap) == 0)
	{
		return;
	}

	TileMapLogic::DrawContent(Runtime, Runtime.Field(Self, FieldId::TileViewportTileMap), Context, ScreenX, ScreenY);
}

GameValue TileViewportLogic::GetTileMap(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TileViewportTileMap);
}

void TileViewportLogic::InitializeTileViewportState(Engine& Runtime, GameValue Self, GameValue TileMap)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Behavior::TileViewportSetTileMap(Runtime, Self, TileMap);
}

void TileViewportLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	TileMapLogic::LoadTiles(Runtime, Runtime.Field(Self, FieldId::TileViewportTileMap));
}

void TileViewportLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	TileMapLogic::ReleaseTiles(Runtime, Runtime.Field(Self, FieldId::TileViewportTileMap));
}

void TileViewportLogic::SetTileMap(Engine& Runtime, GameValue Self, GameValue TileMap)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TileViewportTileMap) = TileMap;
}

void AnimatedSpriteLogic::BindAnimationClip(Engine& Runtime, GameValue Self, GameValue AnimationClip)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::BindClipAtAction(Runtime, Self, AnimationClip, 0);
}

void AnimatedSpriteLogic::BindClipAtAction(
	Engine& Runtime, GameValue Self, GameValue AnimationClip, GameValue InitialAction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::AnimatedSpriteClip) = AnimationClip;
	Behavior::AnimatedSpriteStartAction(Runtime, Self, InitialAction);
}

void AnimatedSpriteLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Behavior::AnimatedSpriteDrawAt(
		Runtime, Self, Context, ScreenX, ScreenY, Runtime.Field(Self, FieldId::AnimatedSpriteTransform));
}

void AnimatedSpriteLogic::DrawAt(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TransformMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AnimatedSpriteClip) == 0)
	{
		return;
	}

	const GameValue Clip = Runtime.Field(Self, FieldId::AnimatedSpriteClip);
	const GameValue Action = Runtime.Field(Self, FieldId::AnimatedSpriteAction);
	Scope.SetAnchor({Self,
		Action,
		TransformMode,
		X + Runtime.Field(Context, FieldId::DrawingContextOffsetX),
		Y + Runtime.Field(Context, FieldId::DrawingContextOffsetY)});
	const GameValue FrameIndex = Runtime.Field(Self, FieldId::AnimatedSpriteFrameIndex);
	AnimationClipLogic::DrawFrame(Runtime, Clip, Context, Action, FrameIndex, X, Y, TransformMode);

	if (Runtime.Is(Self, Kind::ActorEffect))
	{
		Runtime.RecordPose(Self,
			{Clip,
				int(FrameIndex),
				int(Runtime.Field(Self, FieldId::AnimatedSpriteElapsedTicks)),
				int(AnimationClipLogic::HoldTicks(Runtime, Clip, Action, FrameIndex))});
	}
}

GameValue AnimatedSpriteLogic::GetAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedSpriteAction);
}

GameValue AnimatedSpriteLogic::GetClip(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedSpriteClip);
}

GameValue AnimatedSpriteLogic::GetFrame(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedSpriteFrameIndex);
}

GameValue AnimatedSpriteLogic::GetTransform(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedSpriteTransform);
}

bool AnimatedSpriteLogic::IsLastFrame(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FrameIndex = Runtime.Field(Self, FieldId::AnimatedSpriteFrameIndex);
	const GameValue Clip = Runtime.Field(Self, FieldId::AnimatedSpriteClip);
	return AnimationClipLogic::IsLastFrame(
		Runtime, Clip, Runtime.Field(Self, FieldId::AnimatedSpriteAction), FrameIndex);
}

void AnimatedSpriteLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SetFrame(Runtime, Self, 0, 0);
}

void AnimatedSpriteLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	AnimationClipLogic::LoadSheets(Runtime, Runtime.Field(Self, FieldId::AnimatedSpriteClip));
}

void AnimatedSpriteLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void AnimatedSpriteLogic::SeekFrame(Engine& Runtime, GameValue Self, GameValue TargetFrame)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SetFrame(Runtime, Self, TargetFrame, 0);
}

void AnimatedSpriteLogic::SetElapsedTicks(Engine& Runtime, GameValue Self, GameValue ElapsedTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::AnimatedSpriteElapsedTicks) = ElapsedTicks;
}

void AnimatedSpriteLogic::SetFrame(Engine& Runtime, GameValue Self, GameValue FrameIndex, GameValue TargetFrame)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::AnimatedSpriteFrameIndex) = FrameIndex;
	Behavior::AnimatedSpriteOnFrameChanged(Runtime, Self, FrameIndex);
	Runtime.Field(Self, FieldId::AnimatedSpriteElapsedTicks) = TargetFrame;
}

void AnimatedSpriteLogic::SetTransform(Engine& Runtime, GameValue Self, GameValue Transform)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::AnimatedSpriteTransform) = Transform;
}

void AnimatedSpriteLogic::StartAction(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::AnimatedSpriteAction) = Action;
	AnimatedSpriteLogic::SetFrame(Runtime, Self, 0, 0);
	Runtime.Field(Self, FieldId::AnimatedSpriteFirstTick) = 1;
}

void AnimatedSpriteLogic::Tick(Engine& Runtime, GameValue Sprite)
{
	GameValue* Live[] = {&Sprite};
	Frame Scope(Runtime, Sprite, __FUNCTION__, Live);

	if (Runtime.Field(Sprite, FieldId::AnimatedSpriteFirstTick))
	{
		Runtime.Field(Sprite, FieldId::AnimatedSpriteFirstTick) = 0;
		return;
	}

	GameValue Clip = Runtime.Field(Sprite, FieldId::AnimatedSpriteClip);
	GameValue Action = Runtime.Field(Sprite, FieldId::AnimatedSpriteAction);
	GameValue FrameIndex = Runtime.Field(Sprite, FieldId::AnimatedSpriteFrameIndex);
	GameValue& Ticks = Runtime.Field(Sprite, FieldId::AnimatedSpriteElapsedTicks);
	GameValue Duration = AnimationClipLogic::HoldTicks(Runtime, Clip, Action, FrameIndex);

	// A zero hold still displays the pose once. The completion hook may change the actor's action.
	if (Ticks < Duration)
	{
		++Ticks;
	}
	else if (AnimatedSpriteLogic::IsLastFrame(Runtime, Sprite))
	{
		Behavior::AnimatedSpriteOnActionFinished(Runtime, Sprite);
	}
	else
	{
		AnimatedSpriteLogic::SetFrame(Runtime, Sprite, IntMath::Add(FrameIndex, 1), 0);
	}
}

void PointLogic::CopyPoint(Engine& Runtime, GameValue Self, GameValue Point)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = Runtime.Field(Point, FieldId::PointX);
	PointLogic::SetCoordinates(Runtime, Self, X, Runtime.Field(Point, FieldId::PointY));
}

void PointLogic::ResetCoordinates(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PointLogic::SetCoordinates(Runtime, Self, 0, 0);
}

void PointLogic::SetCoordinates(Engine& Runtime, GameValue Self, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PointX) = X;
	Runtime.Field(Self, FieldId::PointY) = Y;
}

void ViewCoordinatesLogic::InitializeViewCoordinatesState(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ViewCoordinatesLogic::ResetViewport(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ViewCoordinatesLogic::InitializeViewCoordinatesState(Runtime, Self, 0, 0);
}

void BoundsLogic::ClearBounds(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BoundsLogic::InitializeBoundsState(Runtime, Self, 0, 0, 0, 0);
}

bool BoundsLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = Runtime.Field(Self, FieldId::BoundsWidth);
	const GameValue Height = Runtime.Field(Self, FieldId::BoundsHeight);

	if (IntMath::Or(Width, Height) < 0)
	{
		return false;
	}

	const GameValue Left = Runtime.Field(Self, FieldId::BoundsLeft);
	const GameValue Top = Runtime.Field(Self, FieldId::BoundsTop);

	if (EventType < Left)
	{
		return false;
	}

	if (ButtonMask < Top)
	{
		return false;
	}

	const GameValue AdjustedWidth = IntMath::Add(Width, Left);
	const GameValue AdjustedHeight = IntMath::Add(Height, Top);

	if ((AdjustedWidth >= Left) && (AdjustedWidth <= EventType))
	{
		return false;
	}

	if (AdjustedHeight < Top)
	{
		return true;
	}

	return AdjustedHeight > ButtonMask;
}

void BoundsLogic::InitializeBoundsState(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BoundsLeft) = X;
	Runtime.Field(Self, FieldId::BoundsTop) = Y;
	Runtime.Field(Self, FieldId::BoundsWidth) = Width;
	Runtime.Field(Self, FieldId::BoundsHeight) = Height;
}

GameValue BoundsLogic::RightEdge(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Left = Runtime.Field(Self, FieldId::BoundsLeft);
	return IntMath::Add(Left, Runtime.Field(Self, FieldId::BoundsWidth));
}
