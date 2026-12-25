#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void WorldOverlayLogic::BuildWorldOverlay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	WidgetGroupLogic::InitializeGroupBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
}

void WorldOverlayLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue WorldMap = Runtime.New(Kind::WorldMap);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	WorldMapLogic::BuildWorldMap(Runtime, WorldMap, Self, Width, WidgetLogic::Height(Runtime, Self));
	Runtime.Field(Self, FieldId::WorldOverlayWorldMap) = WorldMap;
	Behavior::WidgetGroupAddChild(Runtime, Self, WorldMap);
}

void WorldOverlayLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::WorldOverlayWorldMap));
}

void FloorPickerLogic::BuildFloorPicker(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	const GameValue HiddenX =
		IntMath::Subtract(0, GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)));
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, HiddenX, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
}

bool FloorPickerLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) != 1)
	{
		return false;
	}

	switch (int(EventType))
	{
		case 1:
		{
			const int ButtonCode = int(ButtonMask);

			if (ButtonCode == 1 || ButtonCode == 2048)
			{
				FloorPickerLogic::SelectFloor(
					Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::FloorPickerSelectedFloor), 10));
				return false;
			}
			else if (ButtonCode == 2 || ButtonCode == 131072)
			{
				FloorPickerLogic::SelectFloor(
					Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::FloorPickerSelectedFloor), 10));
				return false;
			}
			else if (ButtonCode == 4 || ButtonCode == 8192)
			{
				FloorPickerLogic::SelectFloor(
					Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::FloorPickerSelectedFloor), 1));
				return false;
			}
			else if (ButtonCode == 8 || ButtonCode == 32768)
			{
				FloorPickerLogic::SelectFloor(
					Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::FloorPickerSelectedFloor), 1));
				return false;
			}
			else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
			{
				const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
				const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
				const GameValue BattleScene = Runtime.New(Kind::BattleScene);
				BattleSceneLogic::BeginStageBattle(
					Runtime, BattleScene, 14, Runtime.Field(Self, FieldId::FloorPickerSelectedFloor));
				SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, BattleScene);
				Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
				return false;
			}
			else if (ButtonCode == 64)
			{
				Behavior::PanelStartClosing(Runtime, Self);
				return false;
			}
			else
			{
				return false;
			}
		}
		default:
		{
			return false;
		}
	}
}

void FloorPickerLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue StandardFloor = Runtime.Field(Self, FieldId::FloorPickerSelectedFloor) != 14;
	const GameValue ListHeight = 144;

	GameValue ListOffset = 0;

	if (StandardFloor == 0)
	{
		ListOffset = 20;
	}
	else
	{
		const GameValue NameCoordinates = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
		ListOffset = IntMath::Multiply(
			Runtime.Length(Runtime.At(NameCoordinates, Runtime.Field(Self, FieldId::FloorPickerSelectedFloor))), 20);
	}

	const GameValue CombinedHeight =
		IntMath::Add(IntMath::Add(ListHeight, ListOffset), LayoutRules::FloorPickerOnAttachHeightOffset);
	const GameValue PanelLeft = IntMath::ShiftRight(
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::FloorPickerOnAttachWidthInset), 1);
	const GameValue ScaledSum =
		IntMath::ShiftRight(IntMath::Subtract(WidgetLogic::Height(Runtime, Self), CombinedHeight), 1);
	const GameValue BackgroundPanel3 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		BackgroundPanel3,
		PanelLeft,
		ScaledSum,
		LayoutRules::FloorPickerOnAttachGroupBoundsInitialWidth,
		LayoutRules::FloorPickerOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::FloorPickerBackgroundPanel) = BackgroundPanel3;
	Behavior::WidgetGroupAddChild(Runtime, Self, BackgroundPanel3);
	const GameValue FloorPanel6 = Runtime.New(Kind::WidgetGroup);
	const GameValue BottomEdge =
		Behavior::WidgetBottomEdge(Runtime, Runtime.Field(Self, FieldId::FloorPickerBackgroundPanel));
	const GameValue NameCoordinates2 = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		FloorPanel6,
		PanelLeft,
		BottomEdge,
		LayoutRules::FloorPickerOnAttachGroupBoundsInitialWidth,
		IntMath::Add(IntMath::Multiply(Runtime.Length(Runtime.At(
										   NameCoordinates2, Runtime.Field(Self, FieldId::FloorPickerSelectedFloor))),
						 20),
			16));
	Runtime.Field(Self, FieldId::FloorPickerFloorPanel) = FloorPanel6;
	Behavior::WidgetGroupAddChild(Runtime, Self, FloorPanel6);
	const GameValue BackgroundPanel = Runtime.Field(Self, FieldId::FloorPickerBackgroundPanel);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::FloorPickerBackgroundPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		0,
		0,
		Width,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::FloorPickerBackgroundPanel)));
	Behavior::WidgetGroupAddChild(Runtime, BackgroundPanel, PanelBorder);
	const GameValue FloorPanel = Runtime.Field(Self, FieldId::FloorPickerFloorPanel);
	const GameValue PanelBorder2 = Runtime.New(Kind::PanelBorder);
	const GameValue Width2 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder2,
		0,
		0,
		Width2,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorPanel)));
	Behavior::WidgetGroupAddChild(Runtime, FloorPanel, PanelBorder2);
	const GameValue FloorPanel2 = Runtime.Field(Self, FieldId::FloorPickerFloorPanel);
	const GameValue TitleLabel2 = Runtime.New(Kind::Label);
	LabelLogic::SetPlainLabel(Runtime, TitleLabel2, Runtime.Intern(GameText::FloorPickerOnAttachLine1));
	Runtime.Field(Self, FieldId::FloorPickerTitleLabel) = TitleLabel2;
	Behavior::WidgetGroupAddChild(Runtime, FloorPanel2, TitleLabel2);
	const GameValue TitleLabel = Runtime.Field(Self, FieldId::FloorPickerTitleLabel);
	WidgetLogic::MoveTo(Runtime,
		TitleLabel,
		LayoutRules::FloorPickerOnAttachMoveToTargetX,
		IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorPanel)), 1));
	LabelLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::FloorPickerTitleLabel), 6);
	const GameValue FloorPanel3 = Runtime.Field(Self, FieldId::FloorPickerFloorPanel);
	const GameValue FloorLabel2 = Runtime.New(Kind::Label);
	LabelLogic::SetPlainLabel(
		Runtime, FloorLabel2, Runtime.NumberText(IntMath::Add(SaveGameLogic::HighestDifficulty(Runtime), 1)));
	Runtime.Field(Self, FieldId::FloorPickerFloorLabel) = FloorLabel2;
	Behavior::WidgetGroupAddChild(Runtime, FloorPanel3, FloorLabel2);
	const GameValue FloorLabel = Runtime.Field(Self, FieldId::FloorPickerFloorLabel);
	const GameValue LabelX =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorPanel)),
			LayoutRules::FloorPickerOnAttachWidthInsetStep2);
	WidgetLogic::MoveTo(Runtime,
		FloorLabel,
		LabelX,
		IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorPanel)), 1));
	LabelLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorLabel), 3);
	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(
		Runtime, Picture, Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsCoverArrow));
	Runtime.Field(Self, FieldId::FloorPickerLeftArrow) = Picture;
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::FloorPickerLeftArrow), 3);
	const GameValue LeftArrow = Runtime.Field(Self, FieldId::FloorPickerLeftArrow);
	const GameValue LeftArrowX =
		IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorLabel)),
			LayoutRules::FloorPickerOnAttachScreenXInset);
	WidgetLogic::MoveTo(Runtime,
		LeftArrow,
		LeftArrowX,
		IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorPanel)), 1));
	const GameValue FloorPanel4 = Runtime.Field(Self, FieldId::FloorPickerFloorPanel);
	Behavior::WidgetGroupAddChild(Runtime, FloorPanel4, Runtime.Field(Self, FieldId::FloorPickerLeftArrow));
	const GameValue RightArrow2 = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(
		Runtime, RightArrow2, Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsCoverArrow));
	Runtime.Field(Self, FieldId::FloorPickerRightArrow) = RightArrow2;
	PictureLogic::SetTransform(Runtime, Runtime.Field(Self, FieldId::FloorPickerRightArrow));
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::FloorPickerRightArrow), 3);
	const GameValue RightArrow = Runtime.Field(Self, FieldId::FloorPickerRightArrow);
	const GameValue RightArrowX =
		IntMath::Add(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorLabel)),
			LayoutRules::FloorPickerOnAttachScreenXOffset);
	WidgetLogic::MoveTo(Runtime,
		RightArrow,
		RightArrowX,
		IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::FloorPickerFloorPanel)), 1));
	const GameValue FloorPanel5 = Runtime.Field(Self, FieldId::FloorPickerFloorPanel);
	Behavior::WidgetGroupAddChild(Runtime, FloorPanel5, Runtime.Field(Self, FieldId::FloorPickerRightArrow));
	FloorPickerLogic::SelectFloor(Runtime, Self, 0);
	const GameValue BackgroundPanel2 = Runtime.Field(Self, FieldId::FloorPickerBackgroundPanel);
	const GameValue Picture3 = Runtime.New(Kind::Picture);
	PictureLogic::PlaceCroppedBitmap(Runtime,
		Picture3,
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetWorldMiniStageImg)),
		0,
		320,
		128,
		64,
		LayoutRules::FloorPickerOnAttachPlaceCroppedBitmapOriginX,
		LayoutRules::FloorPickerOnAttachPlaceCroppedBitmapOriginY);
	Behavior::WidgetGroupAddChild(Runtime, BackgroundPanel2, Picture3);
}

void FloorPickerLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(PanelLogic::Phase(Runtime, Self)))
	{
		case 0:
		{
			if (Behavior::WidgetScreenX(Runtime, Self) < 0)
			{
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX =
					IntMath::Add(ScreenX, IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 2));
				WidgetLogic::MoveTo(Runtime, Self, AdjustedScreenX, Behavior::WidgetScreenY(Runtime, Self));
				return;
			}

			PanelLogic::Activate(Runtime, Self, 1);
			return;
		}
		case 2:
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);

			if (ScreenX < WidgetLogic::Width(Runtime, Self))
			{
				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX =
					IntMath::Add(WidgetScreenX2, IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 2));
				WidgetLogic::MoveTo(Runtime, Self, AdjustedScreenX, Behavior::WidgetScreenY(Runtime, Self));
				return;
			}

			WidgetLogic::SetVisible(Runtime, Self, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void FloorPickerLogic::SelectFloor(Engine& Runtime, GameValue Self, GameValue FloorIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FloorIndex < 0)
	{
		FloorIndex = 0;
	}

	if (FloorIndex >= SaveGameLogic::HighestDifficulty(Runtime))
	{
		FloorIndex = SaveGameLogic::HighestDifficulty(Runtime);
	}

	Runtime.Field(Self, FieldId::FloorPickerSelectedFloor) = FloorIndex;
	const GameValue FloorLabel = Runtime.Field(Self, FieldId::FloorPickerFloorLabel);
	LabelLogic::SetText(Runtime,
		FloorLabel,
		Runtime.NumberText(IntMath::Add(Runtime.Field(Self, FieldId::FloorPickerSelectedFloor), 1)));

	if (Runtime.Field(Self, FieldId::FloorPickerSelectedFloor) > 0)
	{
		WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::FloorPickerLeftArrow), 1);
	}
	else
	{
		WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::FloorPickerLeftArrow), 0);
	}

	const GameValue SelectedFloor = Runtime.Field(Self, FieldId::FloorPickerSelectedFloor);

	if (SelectedFloor < SaveGameLogic::HighestDifficulty(Runtime))
	{
		WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::FloorPickerRightArrow), 1);
		return;
	}

	WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::FloorPickerRightArrow), 0);
}

void StagePreviewLogic::BuildStagePreview(Engine& Runtime, GameValue Self, GameValue StageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::StagePreviewSelectedStage) = StageIndex;
	const GameValue RouteIndices = Runtime.Static(Kind::WorldMap, Shared::WorldMapRouteIndices);
	const GameValue RouteIndex =
		Runtime.At(RouteIndices, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime))) ==
		StageIndex;
	Runtime.Field(Self, FieldId::StagePreviewShowDetails) = RouteIndex;
	const GameValue HiddenX =
		IntMath::Subtract(0, GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)));
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, HiddenX, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
}

void StagePreviewLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue NameCoordinates = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
	const GameValue StageIndex =
		Runtime.At(Runtime.At(NameCoordinates, Runtime.Field(Self, FieldId::StagePreviewSelectedStage)), 0);
	const GameValue BackgroundPanel3 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		BackgroundPanel3,
		IntMath::ShiftRight(
			IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::StagePreviewOnAttachWidthInset), 1),
		LayoutRules::StagePreviewOnAttachGroupBoundsOriginY,
		LayoutRules::StagePreviewOnAttachGroupBoundsInitialWidth,
		LayoutRules::StagePreviewOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::StagePreviewBackgroundPanel) = BackgroundPanel3;
	Behavior::WidgetGroupAddChild(Runtime, Self, BackgroundPanel3);
	const GameValue BackgroundPanel = Runtime.Field(Self, FieldId::StagePreviewBackgroundPanel);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StagePreviewBackgroundPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		0,
		0,
		Width,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StagePreviewBackgroundPanel)));
	Behavior::WidgetGroupAddChild(Runtime, BackgroundPanel, PanelBorder);
	const GameValue BackgroundPanel2 = Runtime.Field(Self, FieldId::StagePreviewBackgroundPanel);
	const GameValue Picture = Runtime.New(Kind::Picture);
	const GameValue LoadImageResource =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetWorldMiniStageImg));
	const GameValue StandardStage = Runtime.Field(Self, FieldId::StagePreviewSelectedStage) != 14;
	const GameValue PreviewOffset = 0;

	GameValue PreviewIndex = 0;

	if (StandardStage == 0)
	{
		PreviewIndex = 5;
	}
	else
	{
		PreviewIndex = Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataStages), StageIndex),
			FieldId::StageDefinitionPreviewIndex);
	}

	PictureLogic::PlaceCroppedBitmap(Runtime,
		Picture,
		LoadImageResource,
		PreviewOffset,
		IntMath::ShiftLeft(PreviewIndex, 6),
		128,
		64,
		LayoutRules::StagePreviewOnAttachPlaceCroppedBitmapOriginX,
		LayoutRules::StagePreviewOnAttachPlaceCroppedBitmapOriginY);
	Runtime.Field(Self, FieldId::StagePreviewPicture) = Picture;
	Behavior::WidgetGroupAddChild(Runtime, BackgroundPanel2, Picture);
	const GameValue TextPanel4 = Runtime.New(Kind::WidgetGroup);
	const GameValue ScreenX =
		Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::StagePreviewBackgroundPanel));
	const GameValue BottomEdge =
		Behavior::WidgetBottomEdge(Runtime, Runtime.Field(Self, FieldId::StagePreviewBackgroundPanel));
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		TextPanel4,
		ScreenX,
		BottomEdge,
		WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StagePreviewBackgroundPanel)),
		LayoutRules::StagePreviewOnAttachGroupBoundsInitialHeightStep2);
	Runtime.Field(Self, FieldId::StagePreviewTextPanel) = TextPanel4;
	Behavior::WidgetGroupAddChild(Runtime, Self, TextPanel4);
	const GameValue TextPanel = Runtime.Field(Self, FieldId::StagePreviewTextPanel);
	const GameValue PanelBorder2 = Runtime.New(Kind::PanelBorder);
	const GameValue Width2 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StagePreviewTextPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder2,
		0,
		0,
		Width2,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StagePreviewTextPanel)));
	Behavior::WidgetGroupAddChild(Runtime, TextPanel, PanelBorder2);
	const GameValue TextPanel2 = Runtime.Field(Self, FieldId::StagePreviewTextPanel);
	const GameValue NameLabel = Runtime.New(Kind::Label);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::StagePreviewOnAttachLine1));
	const GameValue MinimumLevel =
		Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataStages), StageIndex),
			FieldId::StageDefinitionMinimumLevel);
	const GameValue Builder2 = Runtime.AppendNumber(Builder,
		IntMath::Add(
			MinimumLevel, IntMath::Multiply(SaveGameLogic::GetDifficulty(Runtime), CombatRules::LevelsPerDifficulty)));
	const GameValue Builder3 = Runtime.AppendText(Builder2, Runtime.Intern(GameText::RangeSeparator));
	const GameValue Builder4 = Runtime.AppendNumber(Builder3,
		Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataStages), StageIndex),
			FieldId::StageDefinitionMaximumLevel));
	LabelLogic::SetPlainLabel(Runtime,
		NameLabel,
		Runtime.FinishText(Runtime.AppendNumber(
			Builder4, IntMath::Multiply(SaveGameLogic::GetDifficulty(Runtime), CombatRules::LevelsPerDifficulty))));
	Runtime.Field(Self, FieldId::StagePreviewNameLabel) = NameLabel;
	Behavior::WidgetGroupAddChild(Runtime, TextPanel2, NameLabel);
	LabelLogic::EnableOutline(Runtime, Runtime.Field(Self, FieldId::StagePreviewNameLabel));
	LabelLogic::SetTextColor(Runtime, Runtime.Field(Self, FieldId::StagePreviewNameLabel), Palette::Parchment);
	LabelLogic::SetOutlineColor(Runtime, Runtime.Field(Self, FieldId::StagePreviewNameLabel), Palette::Copper);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::StagePreviewNameLabel),
		LayoutRules::StagePreviewOnAttachMoveToTargetX,
		LayoutRules::StagePreviewOnAttachMoveToTargetY);
	const GameValue TextPanel3 = Runtime.Field(Self, FieldId::StagePreviewTextPanel);
	const GameValue LevelLabel = Runtime.New(Kind::Label);
	const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder5 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::BossPrefix));
	const GameValue Encounters = Runtime.Static(Kind::GameData, Shared::GameDataEncounters);
	const GameValue Encounters2 =
		Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataStages), StageIndex),
			FieldId::StageDefinitionEncounters);
	const GameValue Name = Runtime.Field(
		Runtime.At(Encounters,
			Runtime.At(Encounters2,
				IntMath::Subtract(Runtime.Length(Runtime.Field(
									  Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataStages), StageIndex),
									  FieldId::StageDefinitionEncounters)),
					1))),
		FieldId::EncounterDefinitionName);
	LabelLogic::SetPlainLabel(Runtime, LevelLabel, Runtime.FinishText(Runtime.AppendText(Builder5, Name)));
	Runtime.Field(Self, FieldId::StagePreviewLevelLabel) = LevelLabel;
	Behavior::WidgetGroupAddChild(Runtime, TextPanel3, LevelLabel);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::StagePreviewLevelLabel),
		LayoutRules::StagePreviewOnAttachMoveToTargetX,
		LayoutRules::StagePreviewOnAttachMoveToTargetYStep2);
	LabelLogic::EnableOutline(Runtime, Runtime.Field(Self, FieldId::StagePreviewLevelLabel));
	LabelLogic::SetTextColor(Runtime, Runtime.Field(Self, FieldId::StagePreviewLevelLabel), Palette::Parchment);
	LabelLogic::SetOutlineColor(Runtime, Runtime.Field(Self, FieldId::StagePreviewLevelLabel), Palette::Copper);
	const GameValue PreviewPanel2 = Runtime.New(Kind::WidgetGroup);
	const GameValue WidgetScreenX2 =
		Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::StagePreviewTextPanel));
	const GameValue WidgetBottomEdge =
		Behavior::WidgetBottomEdge(Runtime, Runtime.Field(Self, FieldId::StagePreviewTextPanel));
	const GameValue Width3 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StagePreviewTextPanel));
	const GameValue NameCoordinates2 = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		PreviewPanel2,
		WidgetScreenX2,
		WidgetBottomEdge,
		Width3,
		IntMath::Add(IntMath::Multiply(Runtime.Length(Runtime.At(
										   NameCoordinates2, Runtime.Field(Self, FieldId::StagePreviewSelectedStage))),
						 LayoutRules::StagePreviewOnAttachSlotSpacing),
			LayoutRules::StagePreviewOnAttachSlotOffset));
	Runtime.Field(Self, FieldId::StagePreviewPreviewPanel) = PreviewPanel2;
	Behavior::WidgetGroupAddChild(Runtime, Self, PreviewPanel2);
	const GameValue NameCoordinates3 = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
	const GameValue Rows = Runtime.Array(Kind::ArrayOfObject,
		Runtime.Length(Runtime.At(NameCoordinates3, Runtime.Field(Self, FieldId::StagePreviewSelectedStage))));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Rows); RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue BattleLabels = Runtime.Static(Kind::StageName, Shared::StageNameBattleLabels);
		const GameValue NameCoordinates4 = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
		Runtime.At(Rows, RowIndex) = Runtime.At(BattleLabels,
			Runtime.At(
				Runtime.At(NameCoordinates4, Runtime.Field(Self, FieldId::StagePreviewSelectedStage)), RowIndex));
	}

	const GameValue PreviewPanel = Runtime.Field(Self, FieldId::StagePreviewPreviewPanel);
	const GameValue StageChoices = Runtime.New(Kind::StageChoices);
	const GameValue Width4 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StagePreviewPreviewPanel));
	const GameValue Height = WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StagePreviewPreviewPanel));
	const GameValue SelectedStage = Runtime.Field(Self, FieldId::StagePreviewSelectedStage);
	StageChoicesLogic::BuildStageChoices(Runtime,
		StageChoices,
		Self,
		Rows,
		Width4,
		Height,
		SelectedStage,
		Runtime.Field(Self, FieldId::StagePreviewShowDetails));
	Behavior::WidgetGroupAddChild(Runtime, PreviewPanel, StageChoices);
}

void StagePreviewLogic::OnSelection(Engine& Runtime, GameValue Self, GameValue IncomingChoiceList, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Picture = Runtime.Field(Self, FieldId::StagePreviewPicture);
	const GameValue Stages = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	const GameValue NameCoordinates = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
	PictureLogic::SetOffset(Runtime,
		Picture,
		0,
		IntMath::ShiftLeft(Runtime.Field(Runtime.At(Stages,
											 Runtime.At(Runtime.At(NameCoordinates,
															Runtime.Field(Self, FieldId::StagePreviewSelectedStage)),
												 Index)),
							   FieldId::StageDefinitionPreviewIndex),
			6));
}

void StagePreviewLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(PanelLogic::Phase(Runtime, Self)))
	{
		case 0:
		{
			if (Behavior::WidgetScreenX(Runtime, Self) < 0)
			{
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX =
					IntMath::Add(ScreenX, IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 2));
				WidgetLogic::MoveTo(Runtime, Self, AdjustedScreenX, Behavior::WidgetScreenY(Runtime, Self));
				return;
			}

			PanelLogic::Activate(Runtime, Self, 1);
			return;
		}
		case 2:
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);

			if (ScreenX < WidgetLogic::Width(Runtime, Self))
			{
				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX =
					IntMath::Add(WidgetScreenX2, IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 2));
				WidgetLogic::MoveTo(Runtime, Self, AdjustedScreenX, Behavior::WidgetScreenY(Runtime, Self));
				return;
			}

			WidgetLogic::SetVisible(Runtime, Self, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void StageChoicesLogic::Activate(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelOnChoice(Runtime, Runtime.Field(Self, FieldId::StageChoicesPanel), Self, Text);
}

void StageChoicesLogic::BuildStageChoices(Engine& Runtime,
	GameValue Self,
	GameValue Panel,
	GameValue StringList,
	GameValue PanelWidth,
	GameValue PanelHeight,
	GameValue CurrentChoice,
	GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceListLogic::BuildChoiceList(Runtime, Self);
	Behavior::WidgetSetBounds(Runtime, Self, 0, 0, PanelWidth, PanelHeight);
	Runtime.Field(Self, FieldId::StageChoicesCurrentChoice) = CurrentChoice;
	Runtime.Field(Self, FieldId::StageChoicesPanel) = Panel;
	const GameValue CenterX = IntMath::ShiftRight(PanelWidth, 1);
	const GameValue LineSpacing = Runtime.Divide(PanelHeight, IntMath::Add(Runtime.Length(StringList), 1));
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	PanelBorderLogic::BuildPanelBorder(Runtime, PanelBorder, 0, 0, PanelWidth, PanelHeight);
	Runtime.Field(Self, FieldId::StageChoicesPanelBorder) = PanelBorder;
	Runtime.Field(Self, FieldId::StageChoicesLabels) =
		Runtime.Array(Kind::ArrayOfObject, IntMath::Add(Runtime.Length(StringList), 1));

	for (GameValue Index = 0; Index < Runtime.Length(StringList); Index = IntMath::Add(Index, 1))
	{
		const GameValue Labels = Runtime.Field(Self, FieldId::StageChoicesLabels);
		const GameValue Label = Runtime.New(Kind::Label);
		LabelLogic::SetPlainLabel(Runtime, Label, Runtime.At(StringList, Index));
		Runtime.At(Labels, Index) = Label;
		const GameValue Label2 = Runtime.At(Runtime.Field(Self, FieldId::StageChoicesLabels), Index);
		WidgetLogic::MoveTo(Runtime, Label2, CenterX, IntMath::Multiply(IntMath::Add(Index, 1), LineSpacing));
		LabelLogic::SetAnchor(Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageChoicesLabels), Index), 3);
		const GameValue Progress = SaveGameLogic::ReadProgress(Runtime);

		if (Index <= ProgressDataLogic::StageProgress(
						 Runtime, Progress, Runtime.Field(Self, FieldId::StageChoicesCurrentChoice)))
		{
			LabelLogic::SetTextColor(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageChoicesLabels), Index), Palette::Parchment);
		}
		else
		{
			LabelLogic::SetTextColor(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageChoicesLabels), Index), Palette::Disabled);
		}

		Behavior::WidgetGroupAddChild(
			Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::StageChoicesLabels), Index));
	}

	const GameValue SelectionBorder = Runtime.New(Kind::SelectionBorder);
	const GameValue CursorTop = IntMath::Subtract(
		Behavior::WidgetScreenY(Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageChoicesLabels), 0)),
		LayoutRules::StageChoicesBuildScreenYInset);
	SelectionBorderLogic::BuildSelectionBorder(Runtime,
		SelectionBorder,
		LayoutRules::StageChoicesBuildSelectionBorderOriginX,
		CursorTop,
		IntMath::Subtract(PanelWidth, LayoutRules::StageChoicesBuildWidthInset),
		24);
	Runtime.Field(Self, FieldId::StageChoicesSelectionBorder) = SelectionBorder;

	if (Enabled == 0)
	{
		return;
	}

	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(
		Runtime, Picture, AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetUiTanhaoImg)));
	Runtime.Field(Self, FieldId::StageChoicesPicture) = Picture;
	const GameValue Picture2 = Runtime.Field(Self, FieldId::StageChoicesPicture);
	const GameValue Labels2 = Runtime.Field(Self, FieldId::StageChoicesLabels);
	WidgetLogic::MoveTo(Runtime,
		Picture2,
		LayoutRules::StageChoicesBuildMoveToTargetX,
		IntMath::Add(0,
			Behavior::WidgetScreenY(Runtime, Runtime.At(Labels2, IntMath::Subtract(Runtime.Length(StringList), 1)))));
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::StageChoicesPicture), 3);
}

void StageChoicesLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	PanelBorderLogic::DrawContent(Runtime, Context, ScreenX, ScreenY, Width, WidgetLogic::Height(Runtime, Self));
	DrawingContextLogic::SetColor(Runtime, Context, Palette::DarkRed);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::StageChoicesDrawContentScreenXOffset);
	const GameValue Labels = Runtime.Field(Self, FieldId::StageChoicesLabels);
	const GameValue AdjustedScreenY = IntMath::Subtract(
		IntMath::Add(ScreenY,
			Behavior::WidgetScreenY(Runtime, Runtime.At(Labels, ChoiceListLogic::SelectedIndex(Runtime, Self)))),
		LayoutRules::StageChoicesDrawContentScreenYInset);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		AdjustedScreenX,
		AdjustedScreenY,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::StageChoicesDrawContentWidthInset),
		LayoutRules::StageChoicesFillHeight);
	const GameValue SelectionBorder = Runtime.Field(Self, FieldId::StageChoicesSelectionBorder);
	const GameValue AdjustedScreenX2 = IntMath::Add(ScreenX, LayoutRules::StageChoicesDrawContentScreenXOffsetStep2);
	const GameValue Labels2 = Runtime.Field(Self, FieldId::StageChoicesLabels);
	WidgetLogic::MoveTo(Runtime,
		SelectionBorder,
		AdjustedScreenX2,
		IntMath::Subtract(
			IntMath::Add(ScreenY,
				Behavior::WidgetScreenY(Runtime, Runtime.At(Labels2, ChoiceListLogic::SelectedIndex(Runtime, Self)))),
			LayoutRules::StageChoicesDrawContentScreenYInsetStep2));
	SelectionBorderLogic::Draw(Runtime, Runtime.Field(Self, FieldId::StageChoicesSelectionBorder), Context);

	if (Runtime.Field(Self, FieldId::StageChoicesPicture) == 0)
	{
		return;
	}

	Behavior::PictureDraw(Runtime, Runtime.Field(Self, FieldId::StageChoicesPicture), Context);
}

bool StageChoicesLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Runtime.Field(Self, FieldId::StageChoicesPanel)) == 1)
	{
		switch (int(EventType))
		{
			case 1:
			{
				const int ButtonCode = int(ButtonMask);

				if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
				{
					const GameValue SelectedIndex = ChoiceListLogic::SelectedIndex(Runtime, Self);
					const GameValue Progress = SaveGameLogic::ReadProgress(Runtime);

					if (SelectedIndex <= ProgressDataLogic::StageProgress(Runtime,
											 Progress,
											 Runtime.Field(Self, FieldId::StageChoicesCurrentChoice)))
					{
						const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
						const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
						const GameValue BattleScene = Runtime.New(Kind::BattleScene);
						const GameValue CurrentChoice = Runtime.Field(Self, FieldId::StageChoicesCurrentChoice);
						BattleSceneLogic::BeginStageBattle(
							Runtime, BattleScene, CurrentChoice, ChoiceListLogic::SelectedIndex(Runtime, Self));
						SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, BattleScene);
						Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
					}
				}
				else if (ButtonCode == 64)
				{
					Behavior::PanelStartClosing(Runtime, Runtime.Field(Self, FieldId::StageChoicesPanel));
				}

				break;
			}
			default:
			{
				break;
			}
		}
	}

	return ChoiceListLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void StageChoicesLogic::SelectionChanged(
	Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelOnSelection(Runtime, Runtime.Field(Self, FieldId::StageChoicesPanel), Self, CurrentSelection);
}

void WorldRouteLogic::BuildWorldRoute(
	Engine& Runtime, GameValue Self, GameValue WorldMap, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetBounds(Runtime,
		Self,
		OriginX,
		OriginY,
		LayoutRules::WorldRouteBuildWidgetBoundsInitialWidth,
		LayoutRules::WorldRouteBuildWidgetBoundsInitialHeight);
	Runtime.Field(Self, FieldId::WorldRouteSelectedStage) = -1;
	Runtime.Field(Self, FieldId::WorldRouteWorldMap) = WorldMap;
}

void WorldRouteLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Corners = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsMapCorners);
	DrawingContextLogic::DrawCorners(Runtime,
		Context,
		Corners,
		LayoutRules::RouteCornerWidth,
		LayoutRules::RouteCornerHeight,
		IntMath::Subtract(ScreenX, LayoutRules::WorldRouteDrawScreenXInset),
		IntMath::Subtract(ScreenY, LayoutRules::WorldRouteDrawScreenYInset),
		IntMath::Add(ScreenX, LayoutRules::WorldRouteDrawScreenXOffset),
		IntMath::Add(ScreenY, LayoutRules::WorldRouteDrawScreenYOffset));
}

GameValue WorldRouteLogic::GetSelectedStage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldRouteSelectedStage);
}

void WorldRouteLogic::OnMove(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bounds = Runtime.New(Kind::Bounds);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, WidgetLogic::Width(Runtime, Self));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, WidgetLogic::Height(Runtime, Self));
	const GameValue RouteDiameter = IntMath::ShiftLeft(WidgetLogic::Width(Runtime, Self), 1);
	BoundsLogic::InitializeBoundsState(Runtime,
		Bounds,
		AdjustedScreenX,
		AdjustedScreenY,
		RouteDiameter,
		IntMath::ShiftLeft(WidgetLogic::Height(Runtime, Self), 1));
	const GameValue DifficultyProgress =
		ProgressDataLogic::DifficultyProgress(Runtime, SaveGameLogic::ReadProgress(Runtime));
	const GameValue SmallerDimension = std::min<GameValue>(
		DifficultyProgress, IntMath::Subtract(Runtime.Length(WorldMapLogic::GetStageCoordinates(Runtime)), 1));

	for (GameValue Index = 0; Index < SmallerDimension; Index = IntMath::Add(Index, 1))
	{
		const GameValue SelectedIntRow = Runtime.At(Runtime.At(WorldMapLogic::GetStageCoordinates(Runtime), Index), 0);

		if (BoundsLogic::HandleInput(Runtime,
				Bounds,
				SelectedIntRow,
				Runtime.At(Runtime.At(WorldMapLogic::GetStageCoordinates(Runtime), Index), 1)) != 0)
		{
			WorldRouteLogic::SelectStage(Runtime, Self, Index);
			return;
		}
	}

	if ((ProgressDataLogic::DifficultyProgress(Runtime, SaveGameLogic::ReadProgress(Runtime)) > 0) &&
		(BoundsLogic::HandleInput(Runtime, Bounds, 20, 248) != 0))
	{
		WorldRouteLogic::SelectStage(
			Runtime, Self, IntMath::Subtract(Runtime.Length(WorldMapLogic::GetStageCoordinates(Runtime)), 1));
		return;
	}

	WorldRouteLogic::SelectStage(Runtime, Self, -1);
}

void WorldRouteLogic::SelectStage(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::WorldRouteSelectedStage) != Index)
	{
		if (Runtime.Field(Self, FieldId::WorldRouteSelectedStage) != -1)
		{
			const GameValue StageNames =
				WorldMapLogic::GetStageNames(Runtime, Runtime.Field(Self, FieldId::WorldRouteWorldMap));
			StageNameLogic::ClearHighlight(
				Runtime, Runtime.At(StageNames, Runtime.Field(Self, FieldId::WorldRouteSelectedStage)));
		}

		if (Index != -1)
		{
			StageNameLogic::EnableHighlight(Runtime,
				Runtime.At(
					WorldMapLogic::GetStageNames(Runtime, Runtime.Field(Self, FieldId::WorldRouteWorldMap)), Index));
			WorldMapLogic::AddCursorFlash(Runtime, Runtime.Field(Self, FieldId::WorldRouteWorldMap), Index);
		}
	}

	Runtime.Field(Self, FieldId::WorldRouteSelectedStage) = Index;
}

void WorldRouteLogic::SetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::WorldRouteWorldMap) != 0)
	{
		if (Left < Width)
		{
			Left = Width;
		}

		if (Top < Height)
		{
			Top = Height;
		}

		if (Left >
			IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::WorldRouteWorldMap)), Width))
		{
			Left =
				IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::WorldRouteWorldMap)), Width);
		}

		if (Top >
			IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::WorldRouteWorldMap)), Height))
		{
			Top = IntMath::Subtract(
				WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::WorldRouteWorldMap)), Height);
		}
	}

	WidgetLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
}

void WorldMapLogic::AddCursorFlash(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Index < 0)
	{
		return;
	}

	const GameValue CursorFlash = Runtime.New(Kind::CursorFlash);
	const GameValue CursorLeft = IntMath::Subtract(
		Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), Index), 0),
		LayoutRules::MapCursorRadius);
	CursorFlashLogic::SetCursorBounds(Runtime,
		CursorFlash,
		CursorLeft,
		IntMath::Subtract(
			Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), Index), 1),
			LayoutRules::MapCursorRadius),
		2 * LayoutRules::MapCursorRadius,
		2 * LayoutRules::MapCursorRadius);
	Behavior::WidgetGroupAddChild(Runtime, Self, CursorFlash);
}

void WorldMapLogic::BuildWorldMap(
	Engine& Runtime, GameValue Self, GameValue IncomingWorldOverlay, GameValue MapWidth, GameValue MapHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	WidgetLogic::ResizeTo(Runtime, Self, MapWidth, MapHeight);
	AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetWorldMiniStageImg));
	Runtime.Field(Self, FieldId::WorldMapMapImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetWorldBackgroundImg));
	Runtime.Field(Self, FieldId::WorldMapMarkerImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetWorldIconImg));
	const GameValue WorldRoute = Runtime.New(Kind::WorldRoute);
	const GameValue StageCoordinate =
		Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), 0), 0);
	WorldRouteLogic::BuildWorldRoute(Runtime,
		WorldRoute,
		Self,
		StageCoordinate,
		Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), 0), 1));
	Runtime.Field(Self, FieldId::WorldMapWorldRoute) = WorldRoute;
	Behavior::WidgetGroupAddChild(Runtime, Self, WorldRoute);
	Runtime.Field(Self, FieldId::WorldMapStageNames) = Runtime.Array(
		Kind::ArrayOfObject, Runtime.Length(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates)));

	for (GameValue StageNameIndex = 0;
		StageNameIndex < Runtime.Length(Runtime.Field(Self, FieldId::WorldMapStageNames));
		StageNameIndex = IntMath::Add(StageNameIndex, 1))
	{
		const GameValue StageNames = Runtime.Field(Self, FieldId::WorldMapStageNames);
		const GameValue StageName = Runtime.New(Kind::StageName);
		const GameValue StageCoordinate2 =
			Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), StageNameIndex), 0);
		StageNameLogic::BuildStageName(Runtime,
			StageName,
			Self,
			StageNameIndex,
			StageCoordinate2,
			Runtime.At(
				Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), StageNameIndex), 1));
		Runtime.At(StageNames, StageNameIndex) = StageName;
		Behavior::WidgetGroupAddChild(Runtime, Self, StageName);
	}

	const GameValue RouteIndices = Runtime.Static(Kind::WorldMap, Shared::WorldMapRouteIndices);
	const GameValue RouteIndex =
		Runtime.At(RouteIndices, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

	if (RouteIndex < 0)
	{
		return;
	}

	const GameValue WorldRoute2 = Runtime.Field(Self, FieldId::WorldMapWorldRoute);
	const GameValue StageCoordinate3 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), RouteIndex), 0);
	WidgetLogic::MoveTo(Runtime,
		WorldRoute2,
		StageCoordinate3,
		Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), RouteIndex), 1));
}

void WorldMapLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::DrawImage(Runtime, Context, Runtime.Field(Self, FieldId::WorldMapMapImage), 0, 0, 20);
	const GameValue DifficultyProgress =
		ProgressDataLogic::DifficultyProgress(Runtime, SaveGameLogic::ReadProgress(Runtime));

	for (GameValue Index = 1; Index < DifficultyProgress; Index = IntMath::Add(Index, 1))
	{
		const GameValue MarkerImage = Runtime.Field(Self, FieldId::WorldMapMarkerImage);
		const GameValue StageCoordinate =
			Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), Index), 0);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			MarkerImage,
			StageCoordinate,
			Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), Index), 1),
			3);
	}

	const GameValue RouteIndices = Runtime.Static(Kind::WorldMap, Shared::WorldMapRouteIndices);
	const GameValue RouteIndex =
		Runtime.At(RouteIndices, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

	if (RouteIndex >= 0)
	{
		const GameValue StageCoordinate =
			Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), RouteIndex), 0);
		StatPainterLogic::DrawContent(Runtime,
			Context,
			StageCoordinate,
			Runtime.At(Runtime.At(Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates), RouteIndex), 1));
	}

	if (ProgressDataLogic::DifficultyProgress(Runtime, SaveGameLogic::ReadProgress(Runtime)) >= 2)
	{
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(Self, FieldId::WorldMapMarkerImage),
			LayoutRules::WorldMapDrawContentDrawImageX,
			LayoutRules::WorldMapDrawContentDrawImageY,
			3);
	}

	const GameValue MainLeft = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsMainLeft);
	DrawingContextLogic::DrawImage(
		Runtime, Context, MainLeft, 0, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)), 36);
	const GameValue ImageX = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsMainRight);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		ImageX,
		ScreenWidth,
		GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
		40);
}

GameValue WorldMapLogic::GetStageCoordinates(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::WorldMap, __FUNCTION__);

	return Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates);
}

GameValue WorldMapLogic::GetStageNames(Engine& Runtime, GameValue WorldMap)
{
	Frame Scope(Runtime, Kind::WorldMap, __FUNCTION__);

	return Runtime.Field(WorldMap, FieldId::WorldMapStageNames);
}

bool WorldMapLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EventType))
	{
		case 1:
		{
			switch (int(ButtonMask))
			{
				case 64:
				{
					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue GameMenu = Runtime.New(Kind::GameMenu);
					GameMenuLogic::BuildGameMenu(Runtime, GameMenu, 1);
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, GameMenu);
					return false;
				}
				default:
				{
					return false;
				}
			}
		}
		case 2:
		{
			const int ButtonCode = int(ButtonMask);

			if (ButtonCode == 1 || ButtonCode == 2048)
			{
				WidgetLogic::MoveBy(Runtime,
					Runtime.Field(Self, FieldId::WorldMapWorldRoute),
					0,
					AttackRules::WorldMapHandleInputDeltaY);
				return false;
			}
			else if (ButtonCode == 2 || ButtonCode == 131072)
			{
				WidgetLogic::MoveBy(Runtime,
					Runtime.Field(Self, FieldId::WorldMapWorldRoute),
					0,
					AttackRules::WorldMapHandleInputDeltaYStep2);
				return false;
			}
			else if (ButtonCode == 4 || ButtonCode == 8192)
			{
				WidgetLogic::MoveBy(Runtime,
					Runtime.Field(Self, FieldId::WorldMapWorldRoute),
					AttackRules::WorldMapHandleInputDeltaX,
					0);
				return false;
			}
			else if (ButtonCode == 8 || ButtonCode == 32768)
			{
				WidgetLogic::MoveBy(Runtime,
					Runtime.Field(Self, FieldId::WorldMapWorldRoute),
					AttackRules::WorldMapHandleInputDeltaXStep2,
					0);
				return false;
			}
			else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
			{
				if (WorldRouteLogic::GetSelectedStage(Runtime, Runtime.Field(Self, FieldId::WorldMapWorldRoute)) < 0)
				{
					return false;
				}

				if (WorldRouteLogic::GetSelectedStage(Runtime, Runtime.Field(Self, FieldId::WorldMapWorldRoute)) == 0)
				{
					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
					const GameValue TownScene = Runtime.New(Kind::TownScene);
					TownSceneLogic::PrepareTownScene(Runtime, TownScene);
					SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, TownScene);
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
				}
				else
				{
					if (WorldRouteLogic::GetSelectedStage(Runtime, Runtime.Field(Self, FieldId::WorldMapWorldRoute)) ==
						14)
					{
						const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
						const GameValue FloorPicker = Runtime.New(Kind::FloorPicker);
						FloorPickerLogic::BuildFloorPicker(Runtime, FloorPicker);
						Behavior::WidgetGroupAddChild(Runtime, ParentScene, FloorPicker);
						return false;
					}

					const GameValue WidgetParentScene3 = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue StagePreview = Runtime.New(Kind::StagePreview);
					StagePreviewLogic::BuildStagePreview(Runtime,
						StagePreview,
						WorldRouteLogic::GetSelectedStage(Runtime, Runtime.Field(Self, FieldId::WorldMapWorldRoute)));
					Behavior::WidgetGroupAddChild(Runtime, WidgetParentScene3, StagePreview);
				}

				return false;
			}
			else
			{
				return false;
			}
		}
		default:
		{
			return false;
		}
	}
}

void WorldMapLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::WorldMap, __FUNCTION__);

	const GameValue StageCoordinates = Runtime.Array(Kind::ArrayOfObject, 15);
	Runtime.FillRows(StageCoordinates, 0, Kind::ArrayOfInt, GameTables::WorldMapStageCoordinates);
	Runtime.Static(Kind::WorldMap, Shared::WorldMapStageCoordinates) = StageCoordinates;
	Runtime.Static(Kind::WorldMap, Shared::WorldMapRouteIndices) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::WorldMapRouteIndices);
}

void WorldMapLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	Runtime.Field(Self, FieldId::WorldMapWorldRoute) = 0;
	Runtime.Field(Self, FieldId::WorldMapMapImage) = 0;
	Runtime.Field(Self, FieldId::WorldMapMarkerImage) = 0;
	Runtime.Field(Self, FieldId::WorldMapStageNames) = 0;
}

void StageNameLogic::BuildStageName(Engine& Runtime,
	GameValue Self,
	GameValue IncomingWorldMap,
	GameValue NameIndex,
	GameValue OriginX,
	GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::StageNameNameIndex) = NameIndex;
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	WidgetLogic::ResizeTo(Runtime, Self, 0, LayoutRules::StageLabelHalfHeight);
}

void StageNameLogic::ClearHighlight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::StageNameHighlighted) = 0;
}

void StageNameLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	const GameValue Height = WidgetLogic::Height(Runtime, Self);

	if (Width <= 0)
	{
		return;
	}

	const GameValue Index = IntMath::Subtract(ScreenY, LayoutRules::StageLabelCenterOffsetY);

	if (IntMath::Subtract(ScreenX, Width) < 0)
	{
		ScreenX = IntMath::Add(ScreenX, IntMath::Subtract(Width, ScreenX));
	}

	DrawingContextLogic::SetColor(Runtime, Context, Palette::Highlight);
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, Width);
	const GameValue AdjustedIndex = IntMath::Subtract(Index, Height);
	const GameValue ScaledWidth = IntMath::ShiftLeft(Width, 1);
	DrawingContextLogic::FillRectangle(
		Runtime, Context, AdjustedScreenX, AdjustedIndex, ScaledWidth, IntMath::ShiftLeft(Height, 1));
	DrawingContextLogic::SetColor(Runtime, Context, Palette::Umber);
	const GameValue AdjustedScreenX2 = IntMath::Subtract(ScreenX, Width);
	const GameValue AdjustedIndex2 = IntMath::Subtract(Index, Height);
	const GameValue ScaledWidth2 = IntMath::ShiftLeft(Width, 1);
	DrawingContextLogic::DrawRectangle(
		Runtime, Context, AdjustedScreenX2, AdjustedIndex2, ScaledWidth2, IntMath::ShiftLeft(Height, 1));
	DrawingContextLogic::SetColor(Runtime, Context, Palette::GoldEdge);
	const GameValue AdjustedScreenX3 = IntMath::Add(IntMath::Subtract(ScreenX, Width), 1);
	const GameValue AdjustedIndex3 = IntMath::Add(IntMath::Subtract(Index, Height), 1);
	const GameValue ScaledWidth3 = IntMath::ShiftLeft(IntMath::Subtract(Width, 1), 1);
	DrawingContextLogic::DrawRectangle(Runtime,
		Context,
		AdjustedScreenX3,
		AdjustedIndex3,
		ScaledWidth3,
		IntMath::ShiftLeft(IntMath::Subtract(Height, 1), 1));

	if (WidgetLogic::Width(Runtime, Self) < LayoutRules::StageLabelHalfWidth)
	{
		return;
	}

	const GameValue StageLabels = Runtime.Static(Kind::StageName, Shared::StageNameStageLabels);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.At(StageLabels, Runtime.Field(Self, FieldId::StageNameNameIndex)),
		ScreenX,
		Index,
		3,
		Palette::Shadow,
		Palette::Ivory);
}

void StageNameLogic::EnableHighlight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::StageNameHighlighted) = 1;
}

void StageNameLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StageName, __FUNCTION__);

	const GameValue NameCoordinates = Runtime.Array(Kind::ArrayOfObject, 15);
	Runtime.FillRows(NameCoordinates, 0, Kind::ArrayOfByte, GameTables::StageNameNameCoordinates);
	Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates) = NameCoordinates;
	const GameValue StageLabels = Runtime.Array(Kind::ArrayOfObject, 15);
	Runtime.Fill(StageLabels,
		0,
		{Runtime.Intern(GameText::StageNameInitializeLine1),
			Runtime.Intern(GameText::StageNameInitializeLine2),
			Runtime.Intern(GameText::StageNameInitializeLine3),
			Runtime.Intern(GameText::StageNameInitializeLine4),
			Runtime.Intern(GameText::StageNameInitializeLine5),
			Runtime.Intern(GameText::StageNameInitializeLine6),
			Runtime.Intern(GameText::StageNameInitializeLine7),
			Runtime.Intern(GameText::StageNameInitializeLine8),
			Runtime.Intern(GameText::StageNameInitializeLine9),
			Runtime.Intern(GameText::StageNameInitializeLine10),
			Runtime.Intern(GameText::StageNameInitializeLine11),
			Runtime.Intern(GameText::StageNameInitializeLine12),
			Runtime.Intern(GameText::StageNameInitializeLine13),
			Runtime.Intern(GameText::StageNameInitializeLine14),
			Runtime.Intern(GameText::StageNameInitializeLine15)});
	Runtime.Static(Kind::StageName, Shared::StageNameStageLabels) = StageLabels;
	const GameValue BattleLabels = Runtime.Array(Kind::ArrayOfObject, 26);
	Runtime.Fill(BattleLabels,
		0,
		{Runtime.Intern(GameText::StageNameInitializeLine2),
			Runtime.Intern(GameText::StageNameInitializeLine3),
			Runtime.Intern(GameText::StageNameInitializeLine16),
			Runtime.Intern(GameText::StageNameInitializeLine17),
			Runtime.Intern(GameText::StageNameInitializeLine18),
			Runtime.Intern(GameText::StageNameInitializeLine5),
			Runtime.Intern(GameText::StageNameInitializeLine6),
			Runtime.Intern(GameText::StageNameInitializeLine19),
			Runtime.Intern(GameText::StageNameInitializeLine20),
			Runtime.Intern(GameText::StageNameInitializeLine21),
			Runtime.Intern(GameText::StageNameInitializeLine8),
			Runtime.Intern(GameText::StageNameInitializeLine22),
			Runtime.Intern(GameText::StageNameInitializeLine23),
			Runtime.Intern(GameText::StageNameInitializeLine24),
			Runtime.Intern(GameText::StageNameInitializeLine10),
			Runtime.Intern(GameText::StageNameInitializeLine25),
			Runtime.Intern(GameText::StageNameInitializeLine26),
			Runtime.Intern(GameText::StageNameInitializeLine27),
			Runtime.Intern(GameText::StageNameInitializeLine12),
			Runtime.Intern(GameText::StageNameInitializeLine28),
			Runtime.Intern(GameText::StageNameInitializeLine29),
			Runtime.Intern(GameText::StageNameInitializeLine30),
			Runtime.Intern(GameText::StageNameInitializeLine31),
			Runtime.Intern(GameText::StageNameInitializeLine32),
			Runtime.Intern(GameText::StageNameInitializeLine14),
			Runtime.Intern(L"")});
	Runtime.Static(Kind::StageName, Shared::StageNameBattleLabels) = BattleLabels;
}

void StageNameLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HalfWidth = WidgetLogic::Width(Runtime, Self);
	const GameValue TargetWidth =
		Runtime.Field(Self, FieldId::StageNameHighlighted) ? LayoutRules::StageLabelHalfWidth : 0;
	const GameValue Step = LayoutRules::StageLabelExpansionStep;
	const GameValue WidthChange = std::clamp(TargetWidth - HalfWidth, -Step, Step);

	if (WidthChange != 0)
	{
		WidgetLogic::ResizeBy(Runtime, Self, WidthChange, 0);
	}
}
