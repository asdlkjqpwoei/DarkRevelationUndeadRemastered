#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void PanelPainterLogic::Advance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::PanelPainterFrameIndex)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::PanelPainterLastFrame) < 16)
			{
				Runtime.Field(Self, FieldId::PanelPainterLastFrame) =
					IntMath::Add(Runtime.Field(Self, FieldId::PanelPainterLastFrame), 2);
				return;
			}

			Runtime.Field(Self, FieldId::PanelPainterFrameIndex) = 1;
			return;
		}
		case 1:
		{
			const GameValue AnimationStep = Runtime.Field(Self, FieldId::PanelPainterAnimationStep);

			if (AnimationStep < Runtime.Field(Self, FieldId::PanelPainterFirstFrame))
			{
				Runtime.Field(Self, FieldId::PanelPainterAnimationStep) =
					IntMath::Add(Runtime.Field(Self, FieldId::PanelPainterAnimationStep), 1);
				const GameValue NextFrameTick = IntMath::Add(Runtime.Field(Self, FieldId::PanelPainterFrameTicks), 1);
				Runtime.Field(Self, FieldId::PanelPainterFrameTicks) =
					Runtime.Remainder(NextFrameTick, Runtime.Length(Runtime.Field(Self, FieldId::PanelPainterFrames)));
				return;
			}

			Runtime.Field(Self, FieldId::PanelPainterFrameIndex) = 2;
			Runtime.Field(Self, FieldId::PanelPainterLastFrame) = -16;
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::PanelPainterLastFrame) < 0)
			{
				Runtime.Field(Self, FieldId::PanelPainterLastFrame) =
					IntMath::Add(Runtime.Field(Self, FieldId::PanelPainterLastFrame), 2);
				return;
			}

			Runtime.Field(Self, FieldId::PanelPainterFrameIndex) = 3;
			return;
		}
		default:
		{
			return;
		}
	}
}

void PanelPainterLogic::BuildPanelPainter(Engine& Runtime,
	GameValue Self,
	GameValue BackgroundBitmap,
	GameValue ImageList,
	GameValue OverlayBitmap,
	GameValue AnimationTicks,
	GameValue FirstFrame)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PanelPainterBackground) = BackgroundBitmap;
	Runtime.Field(Self, FieldId::PanelPainterFrames) = ImageList;
	Runtime.Field(Self, FieldId::PanelPainterOverlay) = OverlayBitmap;
	Runtime.Field(Self, FieldId::PanelPainterFrameTicks) = AnimationTicks;
	Runtime.Field(Self, FieldId::PanelPainterFirstFrame) = FirstFrame;
}

void PanelPainterLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int FrameIndex = int(Runtime.Field(Self, FieldId::PanelPainterFrameIndex));

	if (FrameIndex == 2 || FrameIndex == 3)
	{
		const GameValue Overlay = Runtime.Field(Self, FieldId::PanelPainterOverlay);
		DrawingContextLogic::DrawImage(
			Runtime, Context, Overlay, X, IntMath::Add(Y, Runtime.Field(Self, FieldId::PanelPainterLastFrame)), 3);
		return;
	}

	switch (FrameIndex)
	{
		case 0:
		{
			const GameValue Background = Runtime.Field(Self, FieldId::PanelPainterBackground);
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				Background,
				X,
				IntMath::Add(Y, Runtime.Field(Self, FieldId::PanelPainterLastFrame)),
				3);
			return;
		}
		case 1:
		{
			const GameValue Frames = Runtime.Field(Self, FieldId::PanelPainterFrames);
			DrawingContextLogic::DrawImage(
				Runtime, Context, Runtime.At(Frames, Runtime.Field(Self, FieldId::PanelPainterFrameTicks)), X, Y, 3);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue PanelPainterLogic::GetFrameIndex(Engine& Runtime, GameValue PanelPainter)
{
	Frame Scope(Runtime, Kind::PanelPainter, __FUNCTION__);

	return Runtime.Field(PanelPainter, FieldId::PanelPainterFrameIndex);
}

void TitleArrowLogic::Activate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TitleArrowActive) = 1;
}

void TitleArrowLogic::BuildTitleArrow(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::TitleArrowArrowImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetCoverArrowPng));
	Runtime.Field(Self, FieldId::TitleArrowFrameIndex) = FrameIndex;
}

void TitleArrowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY);
	const GameValue Active = Runtime.Field(Self, FieldId::TitleArrowActive) != 0 ? 2 : 0;
	const GameValue ArrowImage = Runtime.Field(Self, FieldId::TitleArrowArrowImage);
	const GameValue FrameIndex = Runtime.Field(Self, FieldId::TitleArrowFrameIndex);
	const GameValue StartOnRight = Runtime.Field(Self, FieldId::TitleArrowFrameIndex) != 0;
	const GameValue SourceX = 0;
	const GameValue SourceY = 0;
	const GameValue SpriteWidth = 12;
	const GameValue SpriteHeight = 9;
	const GameValue Facing = StartOnRight == 0 ? IntMath::Subtract(0, Active) : Active;
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		ArrowImage,
		SourceX,
		SourceY,
		SpriteWidth,
		SpriteHeight,
		FrameIndex,
		IntMath::Add(ScreenX, Facing),
		ScreenY,
		3);
	Runtime.Field(Self, FieldId::TitleArrowActive) = 0;
}

void TitleBannerLogic::BuildTitleBanner(Engine& Runtime, GameValue Self, GameValue ByteList)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::TitleBannerActionFrames) = ByteList;
	Runtime.Field(Self, FieldId::TitleBannerTitleImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetCoverWordPng));
}

void TitleBannerLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY);
	const GameValue Product =
		IntMath::Multiply(Runtime.Length(Runtime.Field(Self, FieldId::TitleBannerActionFrames)), 17);

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::TitleBannerActionFrames));
		Index = IntMath::Add(Index, 1))
	{
		const GameValue TitleImage = Runtime.Field(Self, FieldId::TitleBannerTitleImage);
		const GameValue ScaledIndex =
			IntMath::Multiply(Runtime.At(Runtime.Field(Self, FieldId::TitleBannerActionFrames), Index),
				LayoutRules::TitleBannerDrawSlotSpacing);
		const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, IntMath::ShiftRight(Product, 1));
		const GameValue AdjustedScreenX2 =
			IntMath::Add(AdjustedScreenX, IntMath::Multiply(Index, LayoutRules::TitleBannerDrawSlotSpacing));
		Behavior::DrawingContextDrawRegion(Runtime,
			Context,
			TitleImage,
			ScaledIndex,
			0,
			LayoutRules::TitleBannerDrawDrawRegionWidth,
			LayoutRules::TitleBannerDrawDrawRegionHeight,
			0,
			AdjustedScreenX2,
			IntMath::Subtract(ScreenY, LayoutRules::TitleBannerDrawScreenYInset),
			0);
	}
}

void TitleBannerLogic::SetActionFrames(Engine& Runtime, GameValue Self, GameValue ByteList)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TitleBannerActionFrames) = ByteList;
}
