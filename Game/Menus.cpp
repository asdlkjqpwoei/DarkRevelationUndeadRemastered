#include "Behavior.h"
#include "InventoryGrid.h"
#include "MenuFlow.h"
#include "Symbols.h"
#include "IntegerMath.h"
#include <algorithm>

void BackpackLogic::BuildBackpack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	const GameValue Text = Runtime.Intern(GameText::BackpackCreateLine1);
	PanelLogic::SetHints(Runtime, Self, Text, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool BackpackLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	if (ButtonMask == 32)
	{
		ButtonMask = 16;
	}

	if (EventType == 1 && PanelLogic::Phase(Runtime, Panel) == 1)
	{
		InventoryGrid Grid(Runtime, Panel);

		if (Grid.HandleButton(ButtonMask, Runtime.Static(Kind::Backpack, Shared::BackpackActions)))
		{
			return false;
		}
	}

	return SlidingPanelLogic::HandleInput(Runtime, Panel, EventType, ButtonMask);
}

void BackpackLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Backpack, __FUNCTION__);

	const GameValue Actions = Runtime.Array(Kind::ArrayOfObject, 2);
	const GameValue ActionsRow0 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(ActionsRow0,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::InventoryEquipLine2),
			Runtime.Intern(GameText::BackpackInitializeLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 0) = ActionsRow0;
	const GameValue ActionsRow1 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(ActionsRow1,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 1) = ActionsRow1;
	Runtime.Static(Kind::Backpack, Shared::BackpackActions) = Actions;
}

void BackpackLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::BackpackOnAttachPanelBorderOriginX,
		LayoutRules::BackpackOnAttachPanelBorderOriginY,
		LayoutRules::BackpackOnAttachPanelBorderPanelWidth,
		LayoutRules::BackpackOnAttachPanelBorderPanelHeight);
	Runtime.Field(Self, FieldId::BackpackBagBorder) = PanelBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue DetailsBorder = Runtime.New(Kind::PanelBorder);
	const GameValue RightEdge = Behavior::WidgetRightEdge(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder));
	const GameValue ContentWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::BackpackOnAttachWidthInset);
	const GameValue EquipmentPanelWidth =
		IntMath::Subtract(ContentWidth, WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder)));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		DetailsBorder,
		RightEdge,
		LayoutRules::BackpackOnAttachPanelBorderOriginY,
		EquipmentPanelWidth,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder)));
	Runtime.Field(Self, FieldId::BackpackDetailsBorder) = DetailsBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, DetailsBorder);
	const GameValue SelectionBorder2 = Runtime.New(Kind::PanelBorder);
	const GameValue BottomEdge = Behavior::WidgetBottomEdge(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder));
	const GameValue PreviewWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::BackpackOnAttachWidthInset);
	const GameValue Height = WidgetLogic::Height(Runtime, Self);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		SelectionBorder2,
		LayoutRules::BackpackOnAttachPanelBorderOriginX,
		BottomEdge,
		PreviewWidth,
		IntMath::Subtract(
			IntMath::Subtract(IntMath::Subtract(Height,
								  WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder))),
				LayoutRules::BackpackOnAttachHeightInsetStep2),
			LayoutRules::BackpackOnAttachHeightInset));
	Runtime.Field(Self, FieldId::BackpackSelectionBorder) = SelectionBorder2;
	Behavior::WidgetGroupAddChild(Runtime, Self, SelectionBorder2);
	const GameValue BagArea4 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, BagArea4);
	Runtime.Field(Self, FieldId::BackpackBagArea) = BagArea4;
	Behavior::WidgetGroupAddChild(Runtime, Self, BagArea4);
	const GameValue EquipmentArea3 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, EquipmentArea3);
	Runtime.Field(Self, FieldId::BackpackEquipmentArea) = EquipmentArea3;
	Behavior::WidgetGroupAddChild(Runtime, Self, EquipmentArea3);
	const GameValue TabArea3 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, TabArea3);
	Runtime.Field(Self, FieldId::BackpackTabArea) = TabArea3;
	Behavior::WidgetGroupAddChild(Runtime, Self, TabArea3);
	const GameValue DetailsArea3 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, DetailsArea3);
	Runtime.Field(Self, FieldId::BackpackDetailsArea) = DetailsArea3;
	Behavior::WidgetGroupAddChild(Runtime, Self, DetailsArea3);
	GameValue WidgetGroup6 = 0;
	GameValue Index = 0;

	while (Index < 4)
	{
		if (BagPageLogic::IsSelected(Runtime, SaveGameLogic::BagPageAt(Runtime, Index)) != 0)
		{
			WidgetGroup6 = Index;
		}

		Index = int8_t(IntMath::Add(Index, 1));
	}

	const GameValue BagArea = Runtime.Field(Self, FieldId::BackpackBagArea);
	const GameValue BagX =
		IntMath::Add(WidgetLogic::LocalX(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder)), 8);
	WidgetLogic::MoveTo(Runtime,
		BagArea,
		BagX,
		IntMath::Add(WidgetLogic::LocalY(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder)), 8));
	Runtime.Field(Self, FieldId::BackpackBagCells) = Runtime.Array(Kind::ArrayOfObject, 16);

	for (GameValue Index2 = 0; Index2 < 16; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue BagArea2 = Runtime.Field(Self, FieldId::BackpackBagArea);
		const GameValue BagCells = Runtime.Field(Self, FieldId::BackpackBagCells);
		const GameValue ItemCell = Runtime.New(Kind::ItemCell);
		const GameValue BagItem = SaveGameLogic::BagItem(Runtime, WidgetGroup6, Index2);
		const GameValue ScaledIndex =
			IntMath::Multiply(Runtime.Remainder(Index2, 4), LayoutRules::BackpackOnAttachSlotSpacing);
		ItemCellLogic::BuildItemCell(Runtime,
			ItemCell,
			BagItem,
			ScaledIndex,
			IntMath::Multiply(Runtime.Divide(Index2, 4), LayoutRules::BackpackOnAttachSlotSpacing));
		Runtime.At(BagCells, Index2) = ItemCell;
		Behavior::WidgetGroupAddChild(Runtime, BagArea2, ItemCell);
	}

	const GameValue EquipmentArea = Runtime.Field(Self, FieldId::BackpackEquipmentArea);
	const GameValue EquipmentX =
		IntMath::Add(WidgetLogic::LocalX(Runtime, Runtime.Field(Self, FieldId::BackpackDetailsBorder)), 8);
	WidgetLogic::MoveTo(Runtime,
		EquipmentArea,
		EquipmentX,
		IntMath::Add(WidgetLogic::LocalY(Runtime, Runtime.Field(Self, FieldId::BackpackDetailsBorder)), 8));
	Runtime.Field(Self, FieldId::BackpackEquippedCells) = Runtime.Array(Kind::ArrayOfObject, 5);

	for (GameValue Index3 = 0; Index3 < 5; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue EquipmentArea2 = Runtime.Field(Self, FieldId::BackpackEquipmentArea);
		const GameValue EquippedCells = Runtime.Field(Self, FieldId::BackpackEquippedCells);
		const GameValue EquippedCell = Runtime.New(Kind::EquippedCell);
		const GameValue EquippedItem = SaveGameLogic::EquippedItem(Runtime, Index3);
		EquippedCellLogic::BuildEquippedCell(Runtime,
			EquippedCell,
			EquippedItem,
			0,
			IntMath::Multiply(Index3, LayoutRules::BackpackOnAttachSlotSpacing));
		Runtime.At(EquippedCells, Index3) = EquippedCell;
		Behavior::WidgetGroupAddChild(Runtime, EquipmentArea2, EquippedCell);
	}

	const GameValue BagArea3 = Runtime.Field(Self, FieldId::BackpackBagArea);
	const GameValue SelectionBorder = Runtime.New(Kind::SelectionBorder);
	const GameValue BagCells2 = Runtime.Field(Self, FieldId::BackpackBagCells);
	const GameValue AdjustedBagCells = IntMath::Subtract(
		Behavior::WidgetScreenX(Runtime, Runtime.At(BagCells2, Runtime.Field(Self, FieldId::BackpackItemIndex))),
		LayoutRules::BackpackOnAttachBagCellsInset);
	const GameValue BagCells3 = Runtime.Field(Self, FieldId::BackpackBagCells);
	SelectionBorderLogic::BuildSelectionBorder(Runtime,
		SelectionBorder,
		AdjustedBagCells,
		IntMath::Subtract(
			Behavior::WidgetScreenY(Runtime, Runtime.At(BagCells3, Runtime.Field(Self, FieldId::BackpackItemIndex))),
			LayoutRules::BackpackOnAttachScreenYInset),
		24,
		24);
	Runtime.Field(Self, FieldId::BackpackCursor) = SelectionBorder;
	Behavior::WidgetGroupAddChild(Runtime, BagArea3, SelectionBorder);
	const GameValue TabArea = Runtime.Field(Self, FieldId::BackpackTabArea);
	const GameValue TabX =
		IntMath::Add(WidgetLogic::LocalX(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder)), 8);
	WidgetLogic::MoveTo(Runtime,
		TabArea,
		TabX,
		IntMath::Subtract(Behavior::WidgetBottomEdge(Runtime, Runtime.Field(Self, FieldId::BackpackBagBorder)), 28));
	Runtime.Field(Self, FieldId::BackpackTabs) = Runtime.Array(Kind::ArrayOfObject, 4);

	for (GameValue Index4 = 0; Index4 < 4; Index4 = IntMath::Add(Index4, 1))
	{
		const GameValue TabArea2 = Runtime.Field(Self, FieldId::BackpackTabArea);
		const GameValue Tabs = Runtime.Field(Self, FieldId::BackpackTabs);
		const GameValue BagTab = Runtime.New(Kind::BagTab);
		const GameValue BagPageAt = SaveGameLogic::BagPageAt(Runtime, Index4);
		BagTabLogic::BuildBagTab(
			Runtime, BagTab, BagPageAt, IntMath::Multiply(Index4, LayoutRules::BackpackOnAttachSlotSpacing), 0);
		Runtime.At(Tabs, Index4) = BagTab;
		Behavior::WidgetGroupAddChild(Runtime, TabArea2, BagTab);
	}

	const GameValue GoldDisplay = Runtime.New(Kind::GoldDisplay);
	GoldDisplayLogic::BuildGoldDisplay(Runtime,
		GoldDisplay,
		SaveGameLogic::Gold(Runtime),
		LayoutRules::BackpackOnAttachGoldDisplayOriginX,
		LayoutRules::BackpackOnAttachGoldDisplayOriginY);
	Behavior::WidgetGroupAddChild(Runtime, Self, GoldDisplay);
	const GameValue DetailsArea = Runtime.Field(Self, FieldId::BackpackDetailsArea);
	const GameValue DetailsX =
		IntMath::Add(WidgetLogic::LocalX(Runtime, Runtime.Field(Self, FieldId::BackpackSelectionBorder)), 6);
	WidgetLogic::MoveTo(Runtime,
		DetailsArea,
		DetailsX,
		IntMath::Add(WidgetLogic::LocalY(Runtime, Runtime.Field(Self, FieldId::BackpackSelectionBorder)), 6));
	const GameValue DetailsArea2 = Runtime.Field(Self, FieldId::BackpackDetailsArea);
	const GameValue ItemPreviewCell = Runtime.New(Kind::ItemPreviewCell);
	const GameValue BagCells4 = Runtime.Field(Self, FieldId::BackpackBagCells);
	const GameValue Item =
		ItemCellLogic::Item(Runtime, Runtime.At(BagCells4, Runtime.Field(Self, FieldId::BackpackItemIndex)));
	const GameValue DetailsWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::BackpackSelectionBorder)),
			LayoutRules::BackpackOnAttachWidthInsetStep2);
	ItemPreviewCellLogic::BuildItemPreviewCell(Runtime,
		ItemPreviewCell,
		Item,
		2,
		2,
		DetailsWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::BackpackSelectionBorder)),
			LayoutRules::BackpackOnAttachHeightInsetStep3));
	Runtime.Field(Self, FieldId::BackpackDescription) = ItemPreviewCell;
	Behavior::WidgetGroupAddChild(Runtime, DetailsArea2, ItemPreviewCell);
}

void BackpackLogic::SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InventoryGrid Grid(Runtime, Self);
	Grid.SelectCell(CellIndex);
}

void ChoiceListLogic::Activate(Engine& Runtime, GameValue Self, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ChoiceListLogic::BuildChoiceList(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
}

bool ChoiceListLogic::HandleInput(Engine& Runtime, GameValue List, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, List, __FUNCTION__);

	if (EventType == 1)
	{
		if (ButtonMask == 1 || ButtonMask == 2048)
		{
			ChoiceListLogic::PreviousChoice(Runtime, List);
		}
		else if (ButtonMask == 2 || ButtonMask == 131072)
		{
			ChoiceListLogic::NextChoice(Runtime, List);
		}
		else if (ButtonMask == 16 || ButtonMask == 32 || ButtonMask == 16384)
		{
			GameValue ChildCount = WidgetGroupLogic::ChildCount(Runtime, List);
			GameValue Index = Runtime.Field(List, FieldId::ChoiceListSelectedIndex);

			if (Index >= 0 && Index < ChildCount && Behavior::WidgetIsEnabled(Runtime, List))
			{
				GameValue ChildAt = WidgetGroupLogic::ChildAt(Runtime, List, Index);
				GameValue Choice = Runtime.ObjectDescription(ChildAt);
				Behavior::ChoiceListActivate(Runtime, List, Choice);
			}
		}
	}

	return !Behavior::WidgetIsEnabled(Runtime, List);
}

void ChoiceListLogic::NextChoice(Engine& Runtime, GameValue List)
{
	Frame Scope(Runtime, List, __FUNCTION__);
	GameValue Next = Runtime.Field(List, FieldId::ChoiceListSelectedIndex) + 1;

	if (Next < WidgetGroupLogic::ChildCount(Runtime, List))
	{
		ChoiceListLogic::SelectIndex(Runtime, List, Next);
	}
}

void ChoiceListLogic::PreviousChoice(Engine& Runtime, GameValue List)
{
	Frame Scope(Runtime, List, __FUNCTION__);
	GameValue Index = Runtime.Field(List, FieldId::ChoiceListSelectedIndex);

	if (Index > 0 && WidgetGroupLogic::ChildCount(Runtime, List) > 0)
	{
		ChoiceListLogic::SelectIndex(Runtime, List, Index - 1);
	}
}

GameValue ChoiceListLogic::SelectedIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ChoiceListSelectedIndex);
}

void ChoiceListLogic::SelectIndex(Engine& Runtime, GameValue Self, GameValue NewIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue SelectedIndex = Runtime.Field(Self, FieldId::ChoiceListSelectedIndex);
	Runtime.Field(Self, FieldId::ChoiceListSelectedIndex) = NewIndex;

	if (Runtime.Field(Self, FieldId::ChoiceListSelectedIndex) == SelectedIndex)
	{
		return;
	}

	Behavior::ChoiceListSelectionChanged(
		Runtime, Self, SelectedIndex, Runtime.Field(Self, FieldId::ChoiceListSelectedIndex));
}

void ChoiceListLogic::SelectionChanged(
	Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ChoiceMenuLogic::Activate(Engine& Runtime, GameValue Menu, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Menu, __FUNCTION__);
	GameValue Owner = Runtime.Field(Menu, FieldId::ChoiceMenuOwner);
	Behavior::PanelOnChoice(Runtime, Owner, Menu, SelectedLabel);
}

void ChoiceMenuLogic::BuildChoiceMenu(
	Engine& Runtime, GameValue Self, GameValue Panel, GameValue StringList, GameValue MenuWidth, GameValue MenuHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceMenuLogic::BuildPositionedMenu(Runtime, Self, Panel, StringList, 0, 0, MenuWidth, MenuHeight);
}

void ChoiceMenuLogic::BuildPositionedMenu(Engine& Runtime,
	GameValue Self,
	GameValue Panel,
	GameValue StringList,
	GameValue OriginX,
	GameValue OriginY,
	GameValue MenuWidth,
	GameValue MenuHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceMenuLogic::BuildSelectableMenu(Runtime, Self, Panel, StringList, OriginX, OriginY, MenuWidth, MenuHeight, 1);
}

void ChoiceMenuLogic::BuildSelectableMenu(Engine& Runtime,
	GameValue Self,
	GameValue Panel,
	GameValue StringList,
	GameValue OriginX,
	GameValue OriginY,
	GameValue MenuWidth,
	GameValue MenuHeight,
	GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceListLogic::BuildChoiceList(Runtime, Self);
	Runtime.Field(Self, FieldId::ChoiceMenuChoicePending) = 1;
	Behavior::WidgetSetBounds(Runtime, Self, OriginX, OriginY, MenuWidth, MenuHeight);
	Runtime.Field(Self, FieldId::ChoiceMenuOwner) = Panel;
	const GameValue CenterX = IntMath::ShiftRight(MenuWidth, 1);
	const GameValue LineSpacing = Runtime.Divide(MenuHeight, IntMath::Add(Runtime.Length(StringList), 1));

	if (Enabled != 0)
	{
		const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
		PanelBorderLogic::BuildPanelBorder(Runtime, PanelBorder, 0, 0, MenuWidth, MenuHeight);
		Runtime.Field(Self, FieldId::ChoiceMenuBackground) = PanelBorder;
	}

	Runtime.Field(Self, FieldId::ChoiceMenuLabels) = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(StringList));

	for (GameValue Index = 0; Index < Runtime.Length(StringList); Index = IntMath::Add(Index, 1))
	{
		const GameValue Labels = Runtime.Field(Self, FieldId::ChoiceMenuLabels);
		const GameValue Label = Runtime.New(Kind::Label);
		LabelLogic::SetPlainLabel(Runtime, Label, Runtime.At(StringList, Index));
		Runtime.At(Labels, Index) = Label;
		const GameValue Label2 = Runtime.At(Runtime.Field(Self, FieldId::ChoiceMenuLabels), Index);
		WidgetLogic::MoveTo(Runtime, Label2, CenterX, IntMath::Multiply(IntMath::Add(Index, 1), LineSpacing));
		LabelLogic::SetAnchor(Runtime, Runtime.At(Runtime.Field(Self, FieldId::ChoiceMenuLabels), Index), 3);
		LabelLogic::SetOutlineColor(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::ChoiceMenuLabels), Index), Palette::Copper);
		LabelLogic::SetTextColor(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::ChoiceMenuLabels), Index), Palette::Parchment);
		Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::ChoiceMenuLabels), Index));
	}

	const GameValue SelectionBorder = Runtime.New(Kind::SelectionBorder);
	const GameValue CursorTop = IntMath::Subtract(
		Behavior::WidgetScreenY(Runtime, Runtime.At(Runtime.Field(Self, FieldId::ChoiceMenuLabels), 0)),
		LayoutRules::ChoiceMenuBuildSelectableMenuScreenYInset);
	SelectionBorderLogic::BuildSelectionBorder(Runtime,
		SelectionBorder,
		LayoutRules::ChoiceMenuBuildSelectableMenuSelectionBorderOriginX,
		CursorTop,
		IntMath::Subtract(MenuWidth, LayoutRules::ChoiceMenuBuildSelectableMenuWidthInset),
		24);
	Runtime.Field(Self, FieldId::ChoiceMenuCursor) = SelectionBorder;
}

GameValue ChoiceMenuLogic::ChoiceLabel(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::ChoiceMenuLabels), Index);
}

void ChoiceMenuLogic::ClearPendingChoice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ChoiceMenuChoicePending) = 0;
}

void ChoiceMenuLogic::Dismiss(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::SetVisible(Runtime, Self, 0);
	Behavior::WidgetSetEnabled(Runtime, Self, 0);
	WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
}

void ChoiceMenuLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	if (Runtime.Field(Self, FieldId::ChoiceMenuBackground) != 0)
	{
		const GameValue Width = WidgetLogic::Width(Runtime, Self);
		PanelBorderLogic::DrawContent(Runtime, Context, ScreenX, ScreenY, Width, WidgetLogic::Height(Runtime, Self));
	}

	if (Behavior::WidgetIsEnabled(Runtime, Self) == 0)
	{
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, Palette::DarkRed);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::ChoiceMenuDrawContentScreenXOffset);
	const GameValue Labels = Runtime.Field(Self, FieldId::ChoiceMenuLabels);
	const GameValue AdjustedScreenY = IntMath::Subtract(
		IntMath::Add(ScreenY,
			Behavior::WidgetScreenY(Runtime, Runtime.At(Labels, ChoiceListLogic::SelectedIndex(Runtime, Self)))),
		LayoutRules::ChoiceMenuDrawContentScreenYInset);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		AdjustedScreenX,
		AdjustedScreenY,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::ChoiceMenuDrawContentWidthInset),
		LayoutRules::ChoiceMenuFillHeight);
	const GameValue Cursor = Runtime.Field(Self, FieldId::ChoiceMenuCursor);
	const GameValue AdjustedScreenX2 = IntMath::Add(ScreenX, LayoutRules::ChoiceMenuDrawContentScreenXOffsetStep2);
	const GameValue Labels2 = Runtime.Field(Self, FieldId::ChoiceMenuLabels);
	WidgetLogic::MoveTo(Runtime,
		Cursor,
		AdjustedScreenX2,
		IntMath::Subtract(
			IntMath::Add(ScreenY,
				Behavior::WidgetScreenY(Runtime, Runtime.At(Labels2, ChoiceListLogic::SelectedIndex(Runtime, Self)))),
			LayoutRules::ChoiceMenuDrawContentScreenYInsetStep2));
	SelectionBorderLogic::Draw(Runtime, Runtime.Field(Self, FieldId::ChoiceMenuCursor), Context);
}

bool ChoiceMenuLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Runtime.Field(Self, FieldId::ChoiceMenuOwner)) == 1)
	{
		switch (int(EventType))
		{
			case 1:
			{
				switch (int(ButtonMask))
				{
					case 64:
					{
						if (Behavior::WidgetIsEnabled(Runtime, Self) != 0 &&
							Runtime.Field(Self, FieldId::ChoiceMenuChoicePending) != 0)
						{
							ChoiceMenuLogic::Dismiss(Runtime, Self);
						}

						break;
					}
					default:
					{
						break;
					}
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

GameValue ChoiceMenuLogic::OwnerPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ChoiceMenuOwner);
}

void ChoiceMenuLogic::SelectionChanged(
	Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelOnSelection(Runtime, Runtime.Field(Self, FieldId::ChoiceMenuOwner), Self, CurrentSelection);
}

void EquipmentChangeLogic::BuildEquipmentChange(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::EquipmentChangeItem) = Equipment;
}

bool EquipmentChangeLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) == 1)
	{
		switch (int(EventType))
		{
			case 1:
			{
				const int ButtonCode = int(ButtonMask);

				if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
				{
					Behavior::PanelStartClosing(Runtime, Self);
					return false;
				}
				else
				{
					return false;
				}

				break;
			}
			default:
			{
				break;
			}
		}
	}

	return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void EquipmentChangeLogic::OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget)
{
	Frame Scope(Runtime, Panel, __FUNCTION__);
	WidgetLogic::OnAttach(Runtime, Panel, ParentWidget);
	GameValue Border = Runtime.New(Kind::PanelBorder);
	GameValue Width = WidgetLogic::Width(Runtime, Panel);
	GameValue Height = WidgetLogic::Height(Runtime, Panel);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		Border,
		LayoutRules::EquipmentChangeOnAttachPanelBorderOriginX,
		LayoutRules::EquipmentChangeOnAttachPanelBorderOriginY,
		Width - LayoutRules::EquipmentChangeWidthInset,
		Height - LayoutRules::EquipmentChangeHeightInset);
	Behavior::WidgetGroupAddChild(Runtime, Panel, Border);

	GameValue HeroStats = SaveGameLogic::CurrentHero(Runtime);
	GameValue Before = HeroStatsLogic::Snapshot(Runtime, HeroStats);
	Runtime.Field(Panel, FieldId::EquipmentChangeBefore) = Before;
	Inventory::SwapEquipment(Runtime, Runtime.Field(Panel, FieldId::EquipmentChangeItem));
	GameValue After = HeroStatsLogic::Snapshot(Runtime, HeroStats);
	Runtime.Field(Panel, FieldId::EquipmentChangeAfter) = After;
	GameValue HeroActor = HeroActorLogic::CurrentHero(Runtime);

	if (HeroActor)
	{
		GameValue HealthBeforeSwap = HeroActorLogic::CurrentHealth(Runtime, HeroActor);
		GameValue NewMaximumHealth = HeroActorLogic::MaximumValue(Runtime, HeroActor);
		GameValue ClampedHealth = GameRandomLogic::MinimumLong(Runtime, HealthBeforeSwap, NewMaximumHealth);
		CombatantLogic::SetHealth(Runtime, HeroActor, ClampedHealth);
		HeroActorLogic::RefreshEquipment(Runtime, HeroActor);
	}

	GameValue Comparison = Runtime.New(Kind::StatComparison);
	StatComparisonLogic::InitializeStatComparisonState(Runtime, Comparison, Before, After);
	Runtime.Field(Panel, FieldId::EquipmentChangeComparison) = Comparison;
	Behavior::WidgetGroupAddChild(Runtime, Panel, Comparison);
	WidgetLogic::MoveTo(Runtime,
		Comparison,
		LayoutRules::EquipmentChangeOnAttachMoveToTargetX,
		LayoutRules::EquipmentChangeOnAttachMoveToTargetY);
	PanelLogic::SetHints(Runtime, Panel, Runtime.Intern(GameText::BackpackCreateLine1), 0);
}

void GameMenuLogic::BuildGameMenu(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::GameMenuSelectedAction) = -1;
	const GameValue ScreenHeight = GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, ScreenHeight, GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)), 1);
	Runtime.Field(Self, FieldId::GameMenuInputEnabled) = Enabled;
}

bool GameMenuLogic::HandleInput(Engine& Runtime, GameValue Menu, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Menu, __FUNCTION__);

	if (EventType != 1 || PanelLogic::Phase(Runtime, Menu) != 1)
	{
		return false;
	}

	const GameValue Tab = Runtime.Field(Menu, FieldId::GameMenuSelectedTab);

	if (ButtonMask == 4 || ButtonMask == 8192 || ButtonMask == 8 || ButtonMask == 32768)
	{
		const GameValue Count = Runtime.Length(Runtime.Static(Kind::GameMenu, Shared::GameMenuTabNames));
		const GameValue Step = ButtonMask == 4 || ButtonMask == 8192 ? -1 : 1;
		GameMenuLogic::SelectTab(Runtime, Menu, (Tab + Count + Step) % Count);
		return false;
	}

	switch (ButtonMask)
	{
		case 64:
		{
			Behavior::PanelStartClosing(Runtime, Menu);
			return false;
		}
		case 16:
		{
			break;
		}
		case 32:
		{
			break;
		}
		case 16384:
		{
			break;
		}
		default:
		{
			return false;
		}
	}

	switch (Tab)
	{
		case 0:
		{
			MenuFlow::Open(Runtime, Menu, Kind::HeroStatus, HeroStatusLogic::BuildHeroStatus);
			break;
		}
		case 1:
		{
			MenuFlow::Open(Runtime, Menu, Kind::Backpack, BackpackLogic::BuildBackpack);
			break;
		}
		case 2:
		{
			MenuFlow::Open(Runtime, Menu, Kind::SkillsPanel, SkillsPanelLogic::BuildSkillsPanel);
			break;
		}
		case 3:
		{
			MenuFlow::Open(Runtime, Menu, Kind::StatisticsPanel, StatisticsPanelLogic::BuildStatisticsPanel);
			break;
		}
		case 4:
		{
			if (Runtime.Field(Menu, FieldId::GameMenuWidget))
			{
				MenuFlow::Notify(Runtime, Menu, GameText::GameMenuHandleInputLine1);
				return false;
			}

			const GameValue System = Runtime.New(Kind::SystemMenu);
			SystemMenuLogic::BuildSystemMenu(Runtime, System, Runtime.Field(Menu, FieldId::GameMenuInputEnabled));
			MenuFlow::Attach(Runtime, Menu, System);
			break;
		}
		default:
		{
			return false;
		}
	}

	// Only the top panel receives ticks. Leave the selected tab alive beneath its child.
	WidgetLogic::SetDrawEnabled(Runtime, Menu, 0);
	return false;
}

void GameMenuLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameMenu, __FUNCTION__);

	const GameValue TabNames = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(TabNames,
		0,
		{Runtime.Intern(GameText::GameMenuInitializeLine1),
			Runtime.Intern(GameText::GameMenuInitializeLine2),
			Runtime.Intern(GameText::GameMenuInitializeLine3),
			Runtime.Intern(GameText::GameMenuInitializeLine4),
			Runtime.Intern(GameText::GameMenuInitializeLine5)});
	Runtime.Static(Kind::GameMenu, Shared::GameMenuTabNames) = TabNames;
}

void GameMenuLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::GameMenuOnAttachPanelBorderOriginX,
		0,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::GameMenuOnAttachWidthInset),
		LayoutRules::GameMenuOnAttachPanelBorderPanelHeight);
	Runtime.Field(Self, FieldId::GameMenuPanelBorder) = PanelBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue WidgetGroup2 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		WidgetGroup2,
		LayoutRules::GameMenuOnAttachGroupBoundsOriginX,
		0,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::GameMenuOnAttachWidthInset),
		LayoutRules::GameMenuOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::GameMenuWidgetGroup) = WidgetGroup2;
	Behavior::WidgetGroupAddChild(Runtime, Self, WidgetGroup2);
	const GameValue ClassAttributes = Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassAttributes);
	const GameValue ClassEntries =
		Runtime.At(ClassAttributes, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime)));
	const GameValue Width = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::GameMenuWidgetGroup));
	const GameValue ScaledWidth = Runtime.Divide(Width, IntMath::Add(Runtime.Length(ClassEntries), 1));
	Runtime.Field(Self, FieldId::GameMenuPictures) = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(ClassEntries));

	for (GameValue PictureIndex = 0; PictureIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameMenuPictures));
		PictureIndex = IntMath::Add(PictureIndex, 1))
	{
		const GameValue WidgetGroup3 = Runtime.Field(Self, FieldId::GameMenuWidgetGroup);
		const GameValue Pictures = Runtime.Field(Self, FieldId::GameMenuPictures);
		const GameValue Picture = Runtime.New(Kind::Picture);
		const GameValue Main = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsMain);
		PictureLogic::SetHorizontalCrop(Runtime,
			Picture,
			Main,
			IntMath::Multiply(Runtime.At(ClassEntries, PictureIndex), LayoutRules::GameMenuOnAttachSlotSpacing),
			20,
			20);
		Runtime.At(Pictures, PictureIndex) = Picture;
		Behavior::WidgetGroupAddChild(Runtime, WidgetGroup3, Picture);
		const GameValue Picture2 = Runtime.At(Runtime.Field(Self, FieldId::GameMenuPictures), PictureIndex);
		WidgetLogic::MoveTo(Runtime,
			Picture2,
			IntMath::Subtract(IntMath::Multiply(IntMath::Add(PictureIndex, 1), ScaledWidth),
				LayoutRules::GameMenuOnAttachWidthInsetStep2),
			0);
	}

	const GameValue WidgetGroup4 = Runtime.Field(Self, FieldId::GameMenuWidgetGroup);
	const GameValue SelectionBorder = Runtime.New(Kind::SelectionBorder);
	const GameValue Pictures2 = Runtime.Field(Self, FieldId::GameMenuPictures);
	const GameValue AdjustedSelectedTab = IntMath::Subtract(
		Behavior::WidgetScreenX(Runtime, Runtime.At(Pictures2, Runtime.Field(Self, FieldId::GameMenuSelectedTab))),
		LayoutRules::GameMenuOnAttachSelectedTabInset);
	const GameValue Pictures3 = Runtime.Field(Self, FieldId::GameMenuPictures);
	SelectionBorderLogic::BuildSelectionBorder(Runtime,
		SelectionBorder,
		AdjustedSelectedTab,
		IntMath::Subtract(
			Behavior::WidgetScreenY(Runtime, Runtime.At(Pictures3, Runtime.Field(Self, FieldId::GameMenuSelectedTab))),
			LayoutRules::GameMenuOnAttachScreenYInset),
		24,
		24);
	Runtime.Field(Self, FieldId::GameMenuSelectionBorder) = SelectionBorder;
	Behavior::WidgetGroupAddChild(Runtime, WidgetGroup4, SelectionBorder);
	const GameValue WidgetGroup5 = Runtime.Field(Self, FieldId::GameMenuWidgetGroup);
	const GameValue Label = Runtime.New(Kind::Label);
	const GameValue TabNames = Runtime.Static(Kind::GameMenu, Shared::GameMenuTabNames);
	LabelLogic::SetPlainLabel(Runtime, Label, Runtime.At(TabNames, Runtime.Field(Self, FieldId::GameMenuSelectedTab)));
	Runtime.Field(Self, FieldId::GameMenuLabel) = Label;
	Behavior::WidgetGroupAddChild(Runtime, WidgetGroup5, Label);
	const GameValue Label2 = Runtime.Field(Self, FieldId::GameMenuLabel);
	WidgetLogic::MoveTo(Runtime,
		Label2,
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::GameMenuWidgetGroup)), 1),
		LayoutRules::GameMenuOnAttachMoveToTargetY);
	LabelLogic::SetOutlineColor(Runtime, Runtime.Field(Self, FieldId::GameMenuLabel), Palette::Copper);
	LabelLogic::SetTextColor(Runtime, Runtime.Field(Self, FieldId::GameMenuLabel), Palette::Parchment);
	LabelLogic::EnableOutline(Runtime, Runtime.Field(Self, FieldId::GameMenuLabel));
	LabelLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::GameMenuLabel), 3);
	GameMenuLogic::SelectTab(Runtime, Self, Runtime.Field(Self, FieldId::GameMenuSelectedTab));
}

void GameMenuLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
}

void GameMenuLogic::OpenMenuAtTab(Engine& Runtime, GameValue Self, GameValue IncomingWidget, GameValue SelectedTab)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameMenuLogic::BuildGameMenu(Runtime, Self, 0);
	Runtime.Field(Self, FieldId::GameMenuSelectedTab) = SelectedTab;
	Runtime.Field(Self, FieldId::GameMenuWidget) = 0;
	Runtime.Field(Self, FieldId::GameMenuSelectedAction) = SelectedTab;
}

void GameMenuLogic::SelectTab(Engine& Runtime, GameValue Self, GameValue TabIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GameMenuSelectedTab) = TabIndex;
	const GameValue SelectionBorder = Runtime.Field(Self, FieldId::GameMenuSelectionBorder);
	const GameValue Pictures = Runtime.Field(Self, FieldId::GameMenuPictures);
	const GameValue AdjustedSelectedTab = IntMath::Subtract(
		Behavior::WidgetScreenX(Runtime, Runtime.At(Pictures, Runtime.Field(Self, FieldId::GameMenuSelectedTab))),
		LayoutRules::GameMenuSelectTabSelectedTabInset);
	const GameValue Pictures2 = Runtime.Field(Self, FieldId::GameMenuPictures);
	WidgetLogic::MoveTo(Runtime,
		SelectionBorder,
		AdjustedSelectedTab,
		IntMath::Subtract(
			Behavior::WidgetScreenY(Runtime, Runtime.At(Pictures2, Runtime.Field(Self, FieldId::GameMenuSelectedTab))),
			LayoutRules::GameMenuSelectTabScreenYInset));
	const GameValue Label = Runtime.Field(Self, FieldId::GameMenuLabel);
	const GameValue TabNames = Runtime.Static(Kind::GameMenu, Shared::GameMenuTabNames);
	LabelLogic::SetText(Runtime, Label, Runtime.At(TabNames, Runtime.Field(Self, FieldId::GameMenuSelectedTab)));
	const GameValue ParentGroup =
		WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::GameMenuSelectionBorder));
	const GameValue CursorFlash = Runtime.New(Kind::CursorFlash);
	CursorFlashLogic::BuildCursorFlash(Runtime, CursorFlash, Runtime.Field(Self, FieldId::GameMenuSelectionBorder));
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup, CursorFlash);
}

void GameMenuLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(PanelLogic::Phase(Runtime, Self)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::GameMenuAnimationStep) < 4)
			{
				Runtime.Field(Self, FieldId::GameMenuAnimationStep) =
					IntMath::Add(Runtime.Field(Self, FieldId::GameMenuAnimationStep), 1);
				WidgetLogic::MoveBy(
					Runtime, Runtime.Field(Self, FieldId::GameMenuPanelBorder), 0, AttackRules::GameMenuTickDeltaY);
				WidgetLogic::MoveBy(Runtime,
					Runtime.Field(Self, FieldId::GameMenuWidgetGroup),
					0,
					AttackRules::GameMenuTickDeltaYStep2);
				return;
			}

			PanelLogic::Activate(Runtime, Self, 1);
			const GameValue Text = Runtime.Intern(GameText::BackpackCreateLine1);
			PanelLogic::SetHints(Runtime, Self, Text, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
			return;
		}
		case 1:
		{
			if (!Behavior::WidgetIsDrawEnabled(Runtime, Self))
			{
				WidgetLogic::SetDrawEnabled(Runtime, Self, 1);
			}

			WidgetGroupLogic::Tick(Runtime, Self);
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::GameMenuAnimationStep) > 0)
			{
				Runtime.Field(Self, FieldId::GameMenuAnimationStep) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::GameMenuAnimationStep), 1);
				WidgetLogic::MoveBy(Runtime,
					Runtime.Field(Self, FieldId::GameMenuPanelBorder),
					0,
					AttackRules::GameMenuTickDeltaYStep3);
				WidgetLogic::MoveBy(Runtime,
					Runtime.Field(Self, FieldId::GameMenuWidgetGroup),
					0,
					AttackRules::GameMenuTickDeltaYStep4);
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

void HeroSelectLogic::BuildHeroSelection(Engine& Runtime, GameValue Select)
{
	Frame Scope(Runtime, Select, __FUNCTION__);
	PanelLogic::BuildPanel(Runtime, Select);
	GameValue Loop = GameLoopLogic::Instance(Runtime);
	GameValue Width = GameLoopLogic::ScreenWidth(Runtime, Loop);
	GameValue Height = GameLoopLogic::ScreenHeight(Runtime, Loop);
	Behavior::WidgetSetBounds(Runtime, Select, 0, 0, Width, Height);
	GameValue Slot = SaveGameLogic::CurrentSlot(Runtime);

	// Older saves do not persist the selected slot. Prefer an occupied slot over an empty first slot.

	if (!SaveGameLogic::HasHero(Runtime, Slot))
	{
		for (int Candidate = 0; Candidate < 3; ++Candidate)
		{
			if (SaveGameLogic::HasHero(Runtime, Candidate))
			{
				Slot = Candidate;
				SaveGameLogic::SelectSlot(Runtime, Slot);
				break;
			}
		}
	}

	Runtime.Field(Select, FieldId::HeroSelectSlot) = Slot;
	PanelLogic::Activate(Runtime, Select, 1);
}

GameValue HeroSelectLogic::GetClassNames(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Static(Kind::HeroSelect, Shared::HeroSelectClassNames);
}

GameValue HeroSelectLogic::GetDescription(Engine& Runtime, GameValue HeroSelect)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Field(HeroSelect, FieldId::HeroSelectDescription);
}

GameValue HeroSelectLogic::GetHeroFrames(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Static(Kind::HeroSelect, Shared::HeroSelectHeroFrames);
}

GameValue HeroSelectLogic::GetLevel(Engine& Runtime, GameValue HeroSelect)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Field(HeroSelect, FieldId::HeroSelectLevel);
}

GameValue HeroSelectLogic::GetName(Engine& Runtime, GameValue HeroSelect)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Field(HeroSelect, FieldId::HeroSelectName);
}

GameValue HeroSelectLogic::GetPortrait(Engine& Runtime, GameValue HeroSelect)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Field(HeroSelect, FieldId::HeroSelectPortrait);
}

GameValue HeroSelectLogic::GetSelectionFrames(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Static(Kind::HeroSelect, Shared::HeroSelectSelectionFrames);
}

GameValue HeroSelectLogic::GetSlot(Engine& Runtime, GameValue Slot)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Field(Slot, FieldId::HeroSelectSlot);
}

GameValue HeroSelectLogic::GetStats(Engine& Runtime, GameValue HeroSelect)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	return Runtime.Field(HeroSelect, FieldId::HeroSelectStats);
}

bool HeroSelectLogic::HandleInput(Engine& Runtime, GameValue Selection, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Selection, __FUNCTION__);

	if (EventType == 1)
	{
		if (ButtonMask == 64)
		{
			MenuFlow::ChangeScene(Runtime, Selection, Kind::TitleScene, TitleSceneLogic::PrepareTitleScene);
			Behavior::PanelStartClosing(Runtime, Selection);
		}
		else if (ButtonMask == 4 || ButtonMask == 8192)
		{
			MenuFlow::CycleHero(Runtime, Selection, -1);
		}
		else if (ButtonMask == 8 || ButtonMask == 32768)
		{
			MenuFlow::CycleHero(Runtime, Selection, 1);
		}
		else if (ButtonMask == 16 || ButtonMask == 32 || ButtonMask == 16384)
		{
			GameValue Slot = Runtime.Field(Selection, FieldId::HeroSelectSlot);
			SaveGameLogic::SelectSlot(Runtime, Slot);

			if (SaveGameLogic::HasHero(Runtime, Slot))
			{
				MenuFlow::ShowChoices(Runtime, Selection, Runtime.Field(Selection, FieldId::HeroSelectContinueMenu));
			}
			else
			{
				SaveGameLogic::SetDifficulty(Runtime, 0);
				MenuFlow::ChangeScene(Runtime, Selection, Kind::Prologue, PrologueLogic::PreparePrologue);
			}
		}
	}

	return WidgetGroupLogic::HandleInput(Runtime, Selection, EventType, ButtonMask);
}

void HeroSelectLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroSelect, __FUNCTION__);

	const GameValue HeroNames = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(HeroNames,
		0,
		{Runtime.Intern(GameResource::AssetN111Xma),
			Runtime.Intern(GameResource::AssetNT22Xma),
			Runtime.Intern(GameResource::AssetNT3Xma)});
	Runtime.Static(Kind::HeroSelect, Shared::HeroSelectHeroNames) = HeroNames;
	const GameValue SelectionFrames = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.FillRows(SelectionFrames, 0, Kind::ArrayOfInt, GameTables::HeroSelectSelectionFrames);
	Runtime.Static(Kind::HeroSelect, Shared::HeroSelectSelectionFrames) = SelectionFrames;
	const GameValue HeroFrames = Runtime.Array(Kind::ArrayOfObject, 3);
	const GameValue HeroFramesRow0 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.FillRows(HeroFramesRow0, 0, Kind::ArrayOfInt, GameTables::HeroSelectHeroFramesKnight);
	Runtime.At(HeroFrames, 0) = HeroFramesRow0;
	const GameValue HeroFramesRow1 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.FillRows(HeroFramesRow1, 0, Kind::ArrayOfInt, GameTables::HeroSelectHeroFramesHunter);
	Runtime.At(HeroFrames, 1) = HeroFramesRow1;
	const GameValue HeroFramesRow2 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.FillRows(HeroFramesRow2, 0, Kind::ArrayOfInt, GameTables::HeroSelectHeroFramesWitch);
	Runtime.At(HeroFrames, 2) = HeroFramesRow2;
	Runtime.Static(Kind::HeroSelect, Shared::HeroSelectHeroFrames) = HeroFrames;
	const GameValue ClassNames = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(ClassNames,
		0,
		{Runtime.Intern(GameResource::AssetJ1Xma),
			Runtime.Intern(GameResource::AssetG1Xma),
			Runtime.Intern(GameResource::AssetF1Xma)});
	Runtime.Static(Kind::HeroSelect, Shared::HeroSelectClassNames) = ClassNames;
	const GameValue Choices = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(Choices,
		0,
		{Runtime.Intern(GameText::HeroSelectInitializeLine1), Runtime.Intern(GameText::HeroSelectInitializeLine2)});
	Runtime.Static(Kind::HeroSelect, Shared::HeroSelectChoices) = Choices;
	const GameValue Difficulties = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(Difficulties,
		0,
		{Runtime.Intern(GameText::HeroSelectInitializeLine3),
			Runtime.Intern(GameText::HeroSelectInitializeLine4),
			Runtime.Intern(GameText::HeroSelectInitializeLine5)});
	Runtime.Static(Kind::HeroSelect, Shared::HeroSelectDifficulties) = Difficulties;
	const GameValue Rows = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(Rows,
		0,
		{Runtime.Intern(GameText::HeroSelectInitializeLine6), Runtime.Intern(GameText::HeroSelectInitializeLine2)});
}

void HeroSelectLogic::NextHero(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	MenuFlow::CycleHero(Runtime, Self, 1);
}

void HeroSelectLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	PanelBorderLogic::BuildPanelBorder(
		Runtime, PanelBorder, 0, 0, Width, IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 1));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue SelectionPanel = Runtime.New(Kind::WidgetGroup);
	const GameValue InnerWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::HeroSelectOnAttachWidthInset);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		SelectionPanel,
		LayoutRules::HeroSelectOnAttachGroupBoundsOriginX,
		LayoutRules::HeroSelectOnAttachGroupBoundsOriginY,
		InnerWidth,
		IntMath::ShiftRight(
			IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::HeroSelectOnAttachHeightInset), 1));
	Runtime.Field(Self, FieldId::HeroSelectSelectionPanel) = SelectionPanel;
	Behavior::WidgetGroupAddChild(Runtime, Self, SelectionPanel);
	const GameValue PortraitPanel7 = Runtime.New(Kind::WidgetGroup);
	const GameValue LowerHalfY = IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 1);
	const GameValue Width2 = WidgetLogic::Width(Runtime, Self);
	WidgetGroupLogic::InitializeGroupBounds(
		Runtime, PortraitPanel7, 0, LowerHalfY, Width2, IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 1));
	Runtime.Field(Self, FieldId::HeroSelectPortraitPanel) = PortraitPanel7;
	Behavior::WidgetGroupAddChild(Runtime, Self, PortraitPanel7);
	const GameValue LoadBitmapResource =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetCreateBackgroundImg));
	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(Runtime, Picture, LoadBitmapResource);

	const GameValue Picture3 = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(Runtime, Picture3, LoadBitmapResource);
	PictureLogic::SetTransform(Runtime, Picture3);
	WidgetLogic::MoveTo(Runtime, Picture3, LayoutRules::HeroSelectOnAttachMoveToTargetX, 0);
	Behavior::WidgetGroupAddChild(Runtime, Runtime.Field(Self, FieldId::HeroSelectSelectionPanel), Picture);
	Behavior::WidgetGroupAddChild(Runtime, Runtime.Field(Self, FieldId::HeroSelectSelectionPanel), Picture3);
	const GameValue Text = Runtime.Intern(GameText::BackpackCreateLine1);
	PanelLogic::SetHints(Runtime, Self, Text, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
	const GameValue PortraitPanel = Runtime.Field(Self, FieldId::HeroSelectPortraitPanel);
	const GameValue PanelBorder2 = Runtime.New(Kind::PanelBorder);
	const GameValue Width3 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::HeroSelectPortraitPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder2,
		0,
		0,
		Width3,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::HeroSelectPortraitPanel)));
	Behavior::WidgetGroupAddChild(Runtime, PortraitPanel, PanelBorder2);
	Runtime.Field(Self, FieldId::HeroSelectPortraits) = Runtime.Array(Kind::ArrayOfObject, 3);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue Portraits = Runtime.Field(Self, FieldId::HeroSelectPortraits);
		const GameValue HeroPortrait = Runtime.New(Kind::HeroPortrait);
		HeroPortraitLogic::BuildHeroPortrait(Runtime,
			HeroPortrait,
			Self,
			Index,
			IntMath::Add(90,
				IntMath::Multiply(IntMath::Subtract(Index, Runtime.Field(Self, FieldId::HeroSelectSlot)),
					LayoutRules::HeroSelectOnAttachSlotSpacing)));
		Runtime.At(Portraits, Index) = HeroPortrait;
		Behavior::WidgetGroupAddChild(
			Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::HeroSelectPortraits), Index));
	}

	const GameValue Portrait = Runtime.New(Kind::Picture);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameResource::HeroPortraitPrefix));
	const GameValue Builder2 = Runtime.AppendNumber(Builder, Runtime.Field(Self, FieldId::HeroSelectSlot));
	PictureLogic::BindBitmap(Runtime,
		Portrait,
		AssetLoaderLogic::LoadImageResource(
			Runtime, Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameResource::PngExtension)))));
	Runtime.Field(Self, FieldId::HeroSelectPortrait) = Portrait;
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::HeroSelectPortrait),
		LayoutRules::HeroSelectOnAttachMoveToTargetXStep2,
		LayoutRules::HeroSelectOnAttachMoveToTargetY);
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::HeroSelectPortrait), 36);
	const GameValue PortraitPanel2 = Runtime.Field(Self, FieldId::HeroSelectPortraitPanel);
	Behavior::WidgetGroupAddChild(Runtime, PortraitPanel2, Runtime.Field(Self, FieldId::HeroSelectPortrait));
	const GameValue AttributeBar = Runtime.New(Kind::AttributeBar);
	AttributeBarLogic::BuildAttributeBar(
		Runtime, AttributeBar, SaveGameLogic::HeroStatsAt(Runtime, Runtime.Field(Self, FieldId::HeroSelectSlot)));
	Runtime.Field(Self, FieldId::HeroSelectStats) = AttributeBar;
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::HeroSelectStats),
		LayoutRules::HeroSelectOnAttachMoveToTargetXStep3,
		LayoutRules::HeroSelectOnAttachMoveToTargetYStep2);
	const GameValue PortraitPanel3 = Runtime.Field(Self, FieldId::HeroSelectPortraitPanel);
	Behavior::WidgetGroupAddChild(Runtime, PortraitPanel3, Runtime.Field(Self, FieldId::HeroSelectStats));
	const GameValue PortraitPanel4 = Runtime.Field(Self, FieldId::HeroSelectPortraitPanel);
	const GameValue Name = Runtime.New(Kind::Label);
	const GameValue HeroClasses = Runtime.Static(Kind::GameData, Shared::HeroClasses);
	LabelLogic::InitializeLabelState(Runtime,
		Name,
		Runtime.Field(Runtime.At(HeroClasses, Runtime.Field(Self, FieldId::HeroSelectSlot)), FieldId::HeroName),
		LayoutRules::HeroSelectOnAttachLabelOriginX,
		LayoutRules::HeroSelectOnAttachLabelOriginY,
		0,
		Palette::Copper,
		Palette::Parchment,
		1);
	Runtime.Field(Self, FieldId::HeroSelectName) = Name;
	Behavior::WidgetGroupAddChild(Runtime, PortraitPanel4, Name);
	const GameValue PortraitPanel5 = Runtime.Field(Self, FieldId::HeroSelectPortraitPanel);
	const GameValue Level = Runtime.New(Kind::Label);
	const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder3 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::UpperLevelPrefix));
	const GameValue Builder4 = Runtime.AppendNumber(Builder3,
		HeroStatsLogic::Level(
			Runtime, SaveGameLogic::HeroStatsAt(Runtime, Runtime.Field(Self, FieldId::HeroSelectSlot))));
	const GameValue Builder5 = Runtime.AppendText(Builder4, Runtime.Intern(GameText::Space));
	const GameValue HeroClasses2 = Runtime.Static(Kind::GameData, Shared::HeroClasses);
	LabelLogic::InitializeLabelState(Runtime,
		Level,
		Runtime.FinishText(Runtime.AppendText(Builder5,
			Runtime.Field(
				Runtime.At(HeroClasses2, Runtime.Field(Self, FieldId::HeroSelectSlot)), FieldId::HeroClassName))),
		LayoutRules::HeroSelectOnAttachLabelOriginX,
		LayoutRules::HeroSelectOnAttachLabelOriginYStep2,
		0,
		Palette::Copper,
		Palette::Parchment,
		1);
	Runtime.Field(Self, FieldId::HeroSelectLevel) = Level;
	Behavior::WidgetGroupAddChild(Runtime, PortraitPanel5, Level);
	const GameValue PortraitPanel6 = Runtime.Field(Self, FieldId::HeroSelectPortraitPanel);
	const GameValue Paragraph = Runtime.New(Kind::Paragraph);
	const GameValue HeroClasses3 = Runtime.Static(Kind::GameData, Shared::HeroClasses);
	const GameValue HeroDescription =
		Runtime.Field(Runtime.At(HeroClasses3, Runtime.Field(Self, FieldId::HeroSelectSlot)), FieldId::HeroDescription);
	ParagraphLogic::WrapParagraphToBounds(Runtime,
		Paragraph,
		HeroDescription,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::HeroSelectPortraitPanel)),
			LayoutRules::HeroSelectOnAttachWidthInset),
		60);
	Runtime.Field(Self, FieldId::HeroSelectDescription) = Paragraph;
	Behavior::WidgetGroupAddChild(Runtime, PortraitPanel6, Paragraph);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::HeroSelectDescription),
		LayoutRules::HeroSelectOnAttachMoveToTargetXStep2,
		LayoutRules::HeroSelectOnAttachMoveToTargetYStep3);
	const GameValue ChoiceMenu = Runtime.New(Kind::ChoiceMenu);
	const GameValue Choices = Runtime.Static(Kind::HeroSelect, Shared::HeroSelectChoices);
	const GameValue Portraits2 = Runtime.Field(Self, FieldId::HeroSelectPortraits);
	const GameValue AdjustedPortraits = IntMath::Subtract(
		Behavior::WidgetScreenX(Runtime, Runtime.At(Portraits2, Runtime.Field(Self, FieldId::HeroSelectSlot))),
		LayoutRules::HeroSelectOnAttachPortraitsInset);
	const GameValue Portraits3 = Runtime.Field(Self, FieldId::HeroSelectPortraits);
	ChoiceMenuLogic::BuildPositionedMenu(Runtime,
		ChoiceMenu,
		Self,
		Choices,
		AdjustedPortraits,
		IntMath::Subtract(
			Behavior::WidgetScreenY(Runtime, Runtime.At(Portraits3, Runtime.Field(Self, FieldId::HeroSelectSlot))),
			LayoutRules::HeroSelectOnAttachScreenYInset),
		LayoutRules::HeroSelectOnAttachPositionedMenuMenuWidth,
		LayoutRules::HeroSelectOnAttachPositionedMenuMenuHeight);
	Runtime.Field(Self, FieldId::HeroSelectContinueMenu) = ChoiceMenu;
	const GameValue DifficultyMenu = Runtime.New(Kind::ChoiceMenu);
	const GameValue Difficulties = Runtime.Static(Kind::HeroSelect, Shared::HeroSelectDifficulties);
	const GameValue Portraits4 = Runtime.Field(Self, FieldId::HeroSelectPortraits);
	const GameValue AdjustedPortraits2 = IntMath::Subtract(
		Behavior::WidgetScreenX(Runtime, Runtime.At(Portraits4, Runtime.Field(Self, FieldId::HeroSelectSlot))),
		LayoutRules::HeroSelectOnAttachScreenXInset);
	const GameValue Portraits5 = Runtime.Field(Self, FieldId::HeroSelectPortraits);
	ChoiceMenuLogic::BuildPositionedMenu(Runtime,
		DifficultyMenu,
		Self,
		Difficulties,
		AdjustedPortraits2,
		IntMath::Subtract(
			Behavior::WidgetScreenY(Runtime, Runtime.At(Portraits5, Runtime.Field(Self, FieldId::HeroSelectSlot))),
			LayoutRules::HeroSelectOnAttachScreenYInset),
		LayoutRules::HeroSelectOnAttachPositionedMenuMenuWidth,
		LayoutRules::HeroSelectOnAttachPositionedMenuMenuHeight);
	Runtime.Field(Self, FieldId::HeroSelectDifficultyMenu) = DifficultyMenu;

	for (GameValue DifficultieIndex = 0;
		DifficultieIndex < Runtime.Length(Runtime.Static(Kind::HeroSelect, Shared::HeroSelectDifficulties));
		DifficultieIndex = IntMath::Add(DifficultieIndex, 1))
	{
		if (DifficultieIndex <= SaveGameLogic::UnlockedDifficulty(Runtime))
		{
			LabelLogic::SetOutlineColor(Runtime,
				ChoiceMenuLogic::ChoiceLabel(
					Runtime, Runtime.Field(Self, FieldId::HeroSelectDifficultyMenu), DifficultieIndex),
				Palette::Disabled);
			LabelLogic::SetTextColor(Runtime,
				ChoiceMenuLogic::ChoiceLabel(
					Runtime, Runtime.Field(Self, FieldId::HeroSelectDifficultyMenu), DifficultieIndex),
				Palette::White);
		}
		else
		{
			LabelLogic::SetOutlineColor(Runtime,
				ChoiceMenuLogic::ChoiceLabel(
					Runtime, Runtime.Field(Self, FieldId::HeroSelectDifficultyMenu), DifficultieIndex),
				Palette::DarkGray);
			LabelLogic::SetTextColor(Runtime,
				ChoiceMenuLogic::ChoiceLabel(
					Runtime, Runtime.Field(Self, FieldId::HeroSelectDifficultyMenu), DifficultieIndex),
				Palette::Disabled);
		}
	}
}

void HeroSelectLogic::OnChoice(Engine& Runtime, GameValue Select, GameValue List, GameValue Choice)
{
	Frame Scope(Runtime, Select, __FUNCTION__);
	GameValue DifficultyMenu = Runtime.Field(Select, FieldId::HeroSelectDifficultyMenu);

	if (List == Runtime.Field(Select, FieldId::HeroSelectContinueMenu))
	{
		Wide Action = Runtime.ToString(Choice);

		if (Action == GameText::HeroSelectInitializeLine1)
		{
			if (SaveGameLogic::HasCompletedTutorial(Runtime))
			{
				MenuFlow::ShowChoices(Runtime, Select, DifficultyMenu);
			}
			else
			{
				SaveGameLogic::SetDifficulty(Runtime, 0);
				MenuFlow::ChangeScene(Runtime, Select, Kind::BattleScene, nullptr);
			}
		}
		else if (Action == GameText::HeroSelectInitializeLine2)
		{
			SaveGameLogic::ResetSlot(Runtime, Runtime.Field(Select, FieldId::HeroSelectSlot));
			SaveGameLogic::SetDifficulty(Runtime, 0);
			MenuFlow::ChangeScene(Runtime, Select, Kind::Prologue, PrologueLogic::PreparePrologue);
		}
	}
	else if (List == DifficultyMenu)
	{
		GameValue Difficulty = ChoiceListLogic::SelectedIndex(Runtime, List);

		if (Difficulty <= SaveGameLogic::UnlockedDifficulty(Runtime))
		{
			SaveGameLogic::SetDifficulty(Runtime, Difficulty);
			MenuFlow::ChangeScene(Runtime, Select, Kind::TownScene, TownSceneLogic::PrepareTownScene);
		}
	}
}

void ItemActionsLogic::Activate(Engine& Runtime, GameValue Menu, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Menu, __FUNCTION__);
	GameValue Item = Runtime.Field(Menu, FieldId::ItemActionsItem);
	Wide Choice = Runtime.ToString(SelectedLabel);

	if (Choice == GameText::SkillActionsHandleSkillChoiceLine1)
	{
		GameValue Details = Runtime.New(Kind::ItemDetails);
		ItemDetailsLogic::BuildItemDetails(Runtime, Details, Item);
		MenuFlow::Attach(Runtime, Menu, Details);
	}
	else if (Choice == GameText::InventoryEquipLine2)
	{
		Inventory::Equip(Runtime, Menu, Item);
	}
	else if (Choice == GameText::BackpackInitializeLine1)
	{
		EquipmentLogic::Clear(Runtime, Item);
	}
	else if (Choice == GameText::ItemActionsActivateLine1 || Choice == GameText::ItemActionsActivateLine2)
	{
		ItemTransfer Transfer =
			Choice == GameText::ItemActionsActivateLine1 ? SaveGameLogic::StoreItem : SaveGameLogic::AddToBag;

		if (Transfer(Runtime, Item))
		{
			EquipmentLogic::Clear(Runtime, Item);
		}
	}
	else if (Choice == GameText::ItemActionsActivateLine3 || Choice == GameText::ItemActionsActivateLine4)
	{
		Inventory::Purchase(Runtime, Menu, Item, Choice == GameText::ItemActionsActivateLine4);
	}
	else if (Choice == GameText::ItemActionsActivateLine5)
	{
		GameValue Price = EquipmentLogic::SellPrice(Runtime, Item);
		SaveGameLogic::AddGold(Runtime, Price);
		GameValue Name = EquipmentLogic::ItemName(Runtime, Item);
		MenuFlow::Notify(Runtime, Menu, GameText::ItemActionsActivateLine6 + Runtime.ToString(Name));
		EquipmentLogic::Clear(Runtime, Item);
		SaveGameLogic::SaveHeroes(Runtime);
	}
	else if (Choice == GameText::InventoryUpgradeLine2)
	{
		Inventory::Upgrade(Runtime, Menu, Item);
	}
	else if (Choice == GameText::InventoryIdentifyLine2)
	{
		Inventory::Identify(Runtime, Menu, Item);
	}

	ChoiceMenuLogic::Activate(Runtime, Menu, SelectedLabel);
	ChoiceMenuLogic::Dismiss(Runtime, Menu);
}

void ItemActionsLogic::BuildItemActions(Engine& Runtime,
	GameValue Menu,
	GameValue Owner,
	GameValue Choices,
	GameValue CellLeft,
	GameValue CellTop,
	GameValue Item)
{
	GameValue* Live[] = {&Menu, &Owner, &Choices, &Item};
	Frame Scope(Runtime, Menu, __FUNCTION__, Live);

	constexpr GameValue Width = LayoutRules::ItemActionsWidth;
	constexpr GameValue CellCenter = LayoutRules::ItemActionsCellCenter;
	constexpr GameValue FooterHeight = LayoutRules::ItemActionsFooterHeight;
	GameValue Loop = GameLoopLogic::Instance(Runtime);
	GameValue Right = GameLoopLogic::ScreenWidth(Runtime, Loop);
	GameValue Bottom = GameLoopLogic::ScreenHeight(Runtime, Loop) - FooterHeight;
	GameValue Font = Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont);
	GameValue LineHeight = Runtime.FontHeight(Font) + LayoutRules::ItemActionsLineSpacing;
	GameValue Height = Runtime.Length(Choices) * LineHeight + LayoutRules::ItemActionsVerticalPadding;

	// The popup has no parent yet. Its cursor anchor is already in scene coordinates.
	GameValue AnchorX = CellLeft + CellCenter;
	GameValue AnchorY = CellTop + CellCenter;
	GameValue Left = AnchorX + Width <= Right ? AnchorX : AnchorX - Width;
	GameValue Top = AnchorY + Height <= Bottom ? AnchorY : AnchorY - Height;
	Left = std::clamp(Left, GameValue{0}, std::max<GameValue>(0, Right - Width));
	Top = std::clamp(Top, GameValue{0}, std::max<GameValue>(0, Bottom - Height));
	ChoiceMenuLogic::BuildPositionedMenu(Runtime, Menu, Owner, Choices, Left, Top, Width, Height);
	Runtime.Field(Menu, FieldId::ItemActionsItem) = Item;
}

void PauseDialogLogic::BuildPauseDialog(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
}

void PauseDialogLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	PanelBorderLogic::DrawContent(
		Runtime, Context, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
	const GameValue Text = Runtime.Intern(GameText::PauseDialogDrawLine1);
	const GameValue CenterX =
		IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)), 1);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text,
		CenterX,
		IntMath::ShiftRight(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)), 1),
		3);
	const GameValue Text2 = Runtime.Intern(GameText::HeroSelectInitializeLine1);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text2,
		0,
		IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
			LayoutRules::PauseDialogDrawHeightInset),
		36);
	const GameValue Text3 = Runtime.Intern(GameText::PauseDialogDrawLine2);
	const GameValue HintRight = IntMath::Subtract(
		GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)), LayoutRules::PauseDialogDrawWidthInset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text3,
		HintRight,
		IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
			LayoutRules::PauseDialogDrawHeightInset),
		40);
}

bool PauseDialogLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ButtonMask == 16 || ButtonMask == 16384)
	{
		ButtonMask = 32;
	}

	switch (int(EventType))
	{
		case 1:
		{
			switch (int(ButtonMask))
			{
				case 32:
				{
					WidgetLogic::SetVisible(Runtime, Self, 0);
					return false;
				}
				case 64:
				{
					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
					const GameValue TitleScene = Runtime.New(Kind::TitleScene);
					TitleSceneLogic::PrepareTitleScene(Runtime, TitleScene);
					SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, TitleScene);
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
					return false;
				}
				default:
				{
					return false;
				}
			}
		}
		default:
		{
			return false;
		}
	}
}

void ReturnToTitleLogic::BuildReturnToTitle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	const GameValue PanelTop =
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
								LayoutRules::ReturnToTitleBuildHeightInset),
			1);
	Behavior::WidgetSetBounds(Runtime,
		Self,
		LayoutRules::ReturnToTitleBuildSetBoundsLeft,
		PanelTop,
		IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)),
			LayoutRules::ReturnToTitleBuildWidthInset),
		LayoutRules::ReturnToTitleBuildSetBoundsHeight);
	const GameValue Text = Runtime.Intern(GameText::BackpackCreateLine1);
	PanelLogic::SetHints(Runtime, Self, Text, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool ReturnToTitleLogic::HandleInput(Engine& Runtime, GameValue Dialog, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Dialog, __FUNCTION__);

	if (EventType != 1)
	{
		return false;
	}

	if (ButtonMask == 64)
	{
		WidgetLogic::SetVisible(Runtime, Dialog, 0);
	}
	else if (ButtonMask == 32 || ButtonMask == 16 || ButtonMask == 16384)
	{
		// Loading a hero at the next launch depends on the system record being present.
		SaveGameLogic::SaveSystem(Runtime);
		SaveGameLogic::SaveHeroes(Runtime);
		MenuFlow::ChangeScene(Runtime, Dialog, Kind::TitleScene, TitleSceneLogic::PrepareTitleScene);
	}

	return false;
}

void ReturnToTitleLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	PanelBorderLogic::BuildPanelBorder(Runtime, PanelBorder, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue Label = Runtime.New(Kind::Label);
	const GameValue Text = Runtime.Intern(GameText::ReturnToTitleOnAttachLine1);
	const GameValue CenterX = IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1);
	LabelLogic::InitializeLabelState(Runtime,
		Label,
		Text,
		CenterX,
		IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 1),
		3,
		Palette::Copper,
		Palette::Parchment,
		1);
	Behavior::WidgetGroupAddChild(Runtime, Self, Label);
}

void SystemMenuLogic::BuildSystemMenu(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::SystemMenuCanReturnToTown) = Enabled;
}

void SystemMenuLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SystemMenu, __FUNCTION__);

	const GameValue Choices = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.Fill(Choices,
		0,
		{Runtime.Intern(GameText::HeroSelectInitializeLine1),
			Runtime.Intern(GameText::SystemMenuInitializeLine1),
			Runtime.Intern(GameText::SystemMenuInitializeLine2),
			Runtime.Intern(GameText::SystemMenuInitializeLine3),
			Runtime.Intern(GameText::SystemMenuInitializeLine4),
			Runtime.Intern(GameText::SystemMenuInitializeLine5)});
	Runtime.Static(Kind::SystemMenu, Shared::SystemMenuChoices) = Choices;
}

void SystemMenuLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue BorderWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::SystemMenuOnAttachWidthInset);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::SystemMenuOnAttachPanelBorderOriginX,
		LayoutRules::SystemMenuOnAttachPanelBorderOriginY,
		BorderWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::SystemMenuOnAttachHeightInset));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue ChoiceMenu = Runtime.New(Kind::ChoiceMenu);
	const GameValue Choices = Runtime.Static(Kind::SystemMenu, Shared::SystemMenuChoices);
	const GameValue MenuWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::SystemMenuOnAttachWidthInset);
	ChoiceMenuLogic::BuildSelectableMenu(Runtime,
		ChoiceMenu,
		Self,
		Choices,
		LayoutRules::SystemMenuOnAttachSelectableMenuOriginX,
		LayoutRules::SystemMenuOnAttachSelectableMenuOriginY,
		MenuWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::SystemMenuOnAttachHeightInset),
		0);
	Behavior::WidgetGroupAddChild(Runtime, Self, ChoiceMenu);
	const GameValue Text = Runtime.Intern(GameText::BackpackCreateLine1);
	PanelLogic::SetHints(Runtime, Self, Text, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

void SystemMenuLogic::OnChoice(Engine& Runtime, GameValue Menu, GameValue SourceMenu, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Menu, __FUNCTION__);
	Wide Choice = Runtime.ToString(SelectedLabel);

	if (Choice == GameText::HeroSelectInitializeLine1)
	{
		// Explicit resume dismisses both levels. Back still pops just the system panel.
		const GameValue Scene = Behavior::WidgetParentScene(Runtime, Menu);
		const GameValue ChildCount = WidgetGroupLogic::ChildCount(Runtime, Scene);

		if (ChildCount >= 2 && WidgetGroupLogic::TopChild(Runtime, Scene) == Menu)
		{
			const GameValue Parent = WidgetGroupLogic::ChildAt(Runtime, Scene, ChildCount - 2);

			if (Runtime.Is(Parent, Kind::GameMenu))
			{
				Behavior::PanelStartClosing(Runtime, Parent);
			}
		}

		Behavior::PanelStartClosing(Runtime, Menu);
	}
	else if (Choice == GameText::SystemMenuInitializeLine1)
	{
		MenuFlow::Open(Runtime, Menu, Kind::AudioPanel, AudioPanelLogic::BuildAudioPanel);
	}
	else if (Choice == GameText::SystemMenuInitializeLine2)
	{
		MenuFlow::Open(Runtime, Menu, Kind::HelpPanel, HelpPanelLogic::BuildHelpPanel);
	}
	else if (Choice == GameText::SystemMenuInitializeLine3)
	{
		MenuFlow::Open(Runtime, Menu, Kind::CreditsPanel, CreditsPanelLogic::BuildCreditsPanel);
	}
	else if (Choice == GameText::SystemMenuInitializeLine4)
	{
		if (Runtime.Field(Menu, FieldId::SystemMenuCanReturnToTown))
		{
			MenuFlow::ChangeScene(Runtime, Menu, Kind::TownScene, TownSceneLogic::PrepareTownScene);
		}
		else
		{
			MenuFlow::Notify(Runtime, Menu, GameText::SystemMenuOnChoiceLine1);
		}
	}
	else if (Choice == GameText::SystemMenuInitializeLine5)
	{
		MenuFlow::Open(Runtime, Menu, Kind::ReturnToTitle, ReturnToTitleLogic::BuildReturnToTitle);
	}
}

void TitleMenuLogic::BuildTitleMenu(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	const GameValue PanelOffsets = Runtime.Array(Kind::ArrayOfInt, 10);
	Runtime.WriteRow(PanelOffsets, 0, GameTables::TitleMenuPanelOffsets);
	Runtime.Field(Self, FieldId::TitleMenuPanelOffsets) = PanelOffsets;
}

void TitleMenuLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::DrawImage(Runtime, Context, Runtime.Field(Self, FieldId::TitleMenuTitleImage), 0, 0, 0);

	if (WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::TitleMenuSplash)) != 0)
	{
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue FooterTop =
		IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
			LayoutRules::TitleMenuDrawContentHeightInset);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		0,
		FooterTop,
		GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)),
		LayoutRules::TitleMenuFillHeight);
}

bool TitleMenuLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EventType))
	{
		case 1:
		{
			if (WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::TitleMenuSplash)) != 0)
			{
				WidgetLogic::SetVisible(Runtime, Runtime.Field(Self, FieldId::TitleMenuSplash), 0);
				Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::TitleMenuBanner));
				Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::TitleMenuPreviousArrow));
				Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::TitleMenuNextArrow));
			}
			else
			{
				const int ButtonCode = int(ButtonMask);

				if (ButtonCode == 4 || ButtonCode == 8192)
				{
					if (Runtime.Field(Self, FieldId::TitleMenuSelectedAction) > 0)
					{
						TitleMenuLogic::SelectAction(
							Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::TitleMenuSelectedAction), 1));
					}
					else
					{
						TitleMenuLogic::SelectAction(Runtime,
							Self,
							IntMath::Subtract(
								Runtime.Length(Runtime.Static(Kind::TitleMenu, Shared::TitleMenuActionTable)), 1));
					}

					TitleArrowLogic::Activate(Runtime, Runtime.Field(Self, FieldId::TitleMenuPreviousArrow));
				}
				else if (ButtonCode == 8 || ButtonCode == 32768)
				{
					const GameValue SelectedAction = Runtime.Field(Self, FieldId::TitleMenuSelectedAction);

					if (SelectedAction <
						IntMath::Subtract(
							Runtime.Length(Runtime.Static(Kind::TitleMenu, Shared::TitleMenuActionTable)), 1))
					{
						TitleMenuLogic::SelectAction(
							Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::TitleMenuSelectedAction), 1));
					}
					else
					{
						TitleMenuLogic::SelectAction(Runtime, Self, 0);
					}

					TitleArrowLogic::Activate(Runtime, Runtime.Field(Self, FieldId::TitleMenuNextArrow));
				}
				else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
				{
					switch (int(Runtime.Field(Self, FieldId::TitleMenuSelectedAction)))
					{
						case 0:
						{
							const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
							const GameValue HeroScene = Runtime.New(Kind::HeroScene);
							HeroSceneLogic::PrepareHeroScene(Runtime, HeroScene);
							SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, HeroScene);
							Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
							break;
						}
						case 1:
						{
							const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue HelpPanel = Runtime.New(Kind::HelpPanel);
							HelpPanelLogic::BuildHelpPanel(Runtime, HelpPanel);
							Behavior::WidgetGroupAddChild(Runtime, ParentScene, HelpPanel);
							break;
						}
						case 2:
						{
							const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue CreditsPanel = Runtime.New(Kind::CreditsPanel);
							CreditsPanelLogic::BuildCreditsPanel(Runtime, CreditsPanel);
							Behavior::WidgetGroupAddChild(Runtime, ParentScene, CreditsPanel);
							break;
						}
						case 3:
						{
							const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue AudioPanel = Runtime.New(Kind::AudioPanel);
							AudioPanelLogic::BuildAudioPanel(Runtime, AudioPanel);
							Behavior::WidgetGroupAddChild(Runtime, ParentScene, AudioPanel);
							break;
						}
						case 4:
						{
							GameLoopLogic::RequestExit(Runtime, GameLoopLogic::Instance(Runtime));
							break;
						}
						default:
						{
							break;
						}
					}
				}
			}

			break;
		}
		default:
		{
			break;
		}
	}

	return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void TitleMenuLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TitleMenu, __FUNCTION__);

	const GameValue ActionTable = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.FillRows(ActionTable, 0, Kind::ArrayOfByte, GameTables::TitleMenuActionTable);
	Runtime.Static(Kind::TitleMenu, Shared::TitleMenuActionTable) = ActionTable;
}

void TitleMenuLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	Runtime.Field(Self, FieldId::TitleMenuTitleImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetFMPng));
	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(
		Runtime, Picture, AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetAnykeyPng)));
	Runtime.Field(Self, FieldId::TitleMenuSplash) = Picture;
	Behavior::WidgetGroupAddChild(Runtime, Self, Picture);
	const GameValue CenterX =
		IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)), 1);
	const GameValue SplashY = IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
		LayoutRules::TitleMenuOnAttachHeightInset);
	WidgetLogic::MoveTo(Runtime, Runtime.Field(Self, FieldId::TitleMenuSplash), CenterX, SplashY);
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::TitleMenuSplash), 3);
	const GameValue TitleBanner = Runtime.New(Kind::TitleBanner);
	const GameValue ActionTable = Runtime.Static(Kind::TitleMenu, Shared::TitleMenuActionTable);
	TitleBannerLogic::BuildTitleBanner(
		Runtime, TitleBanner, Runtime.At(ActionTable, Runtime.Field(Self, FieldId::TitleMenuSelectedAction)));
	Runtime.Field(Self, FieldId::TitleMenuBanner) = TitleBanner;
	WidgetLogic::MoveTo(Runtime, Runtime.Field(Self, FieldId::TitleMenuBanner), CenterX, SplashY);
	const GameValue TitleArrow = Runtime.New(Kind::TitleArrow);
	TitleArrowLogic::BuildTitleArrow(Runtime, TitleArrow, 0);
	Runtime.Field(Self, FieldId::TitleMenuPreviousArrow) = TitleArrow;
	const GameValue PreviousArrow = Runtime.Field(Self, FieldId::TitleMenuPreviousArrow);
	WidgetLogic::MoveTo(Runtime, PreviousArrow, IntMath::Subtract(CenterX, 48), SplashY);
	const GameValue NextArrow2 = Runtime.New(Kind::TitleArrow);
	TitleArrowLogic::BuildTitleArrow(Runtime, NextArrow2, 2);
	Runtime.Field(Self, FieldId::TitleMenuNextArrow) = NextArrow2;
	const GameValue NextArrow = Runtime.Field(Self, FieldId::TitleMenuNextArrow);
	WidgetLogic::MoveTo(Runtime, NextArrow, IntMath::Add(CenterX, 48), SplashY);
	const GameValue LeftPanel = Runtime.New(Kind::Picture);
	PictureLogic::PlaceCroppedBitmap(Runtime,
		LeftPanel,
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetCoverEffectImg)),
		0,
		0,
		61,
		32,
		LayoutRules::TitleMenuOnAttachPlaceCroppedBitmapOriginX,
		LayoutRules::TitleMenuOnAttachPlaceCroppedBitmapOriginY);
	Runtime.Field(Self, FieldId::TitleMenuLeftPanel) = LeftPanel;
	PictureLogic::SetTransform(Runtime, Runtime.Field(Self, FieldId::TitleMenuLeftPanel));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::TitleMenuLeftPanel));
	const GameValue RightPanel = Runtime.New(Kind::Picture);
	PictureLogic::PlaceCroppedBitmap(Runtime,
		RightPanel,
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetCoverEffectImg)),
		0,
		0,
		61,
		32,
		LayoutRules::TitleMenuOnAttachPlaceCroppedBitmapOriginXStep2,
		LayoutRules::TitleMenuOnAttachPlaceCroppedBitmapOriginY);
	Runtime.Field(Self, FieldId::TitleMenuRightPanel) = RightPanel;
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::TitleMenuRightPanel));
}

void TitleMenuLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Runtime.Field(Self, FieldId::TitleMenuTitleImage) = 0;
	Runtime.Field(Self, FieldId::TitleMenuSplash) = 0;
	Runtime.Field(Self, FieldId::TitleMenuBanner) = 0;
	Runtime.Field(Self, FieldId::TitleMenuPreviousArrow) = 0;
	Runtime.Field(Self, FieldId::TitleMenuNextArrow) = 0;
}

void TitleMenuLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RightPanel = Runtime.Field(Self, FieldId::TitleMenuRightPanel);
	const GameValue PanelOffsets = Runtime.Field(Self, FieldId::TitleMenuPanelOffsets);
	PictureLogic::SetOffset(Runtime,
		RightPanel,
		0,
		IntMath::ShiftLeft(Runtime.At(PanelOffsets, Runtime.Field(Self, FieldId::TitleMenuAnimationStep)), 5));
	const GameValue LeftPanel = Runtime.Field(Self, FieldId::TitleMenuLeftPanel);
	const GameValue PanelOffsets2 = Runtime.Field(Self, FieldId::TitleMenuPanelOffsets);
	PictureLogic::SetOffset(Runtime,
		LeftPanel,
		0,
		IntMath::ShiftLeft(Runtime.At(PanelOffsets2, Runtime.Field(Self, FieldId::TitleMenuAnimationStep)), 5));
	const GameValue AnimationStep = Runtime.Field(Self, FieldId::TitleMenuAnimationStep);

	if (AnimationStep < IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::TitleMenuPanelOffsets)), 1))
	{
		Runtime.Field(Self, FieldId::TitleMenuAnimationStep) =
			IntMath::Add(Runtime.Field(Self, FieldId::TitleMenuAnimationStep), 1);
	}
	else
	{
		Runtime.Field(Self, FieldId::TitleMenuAnimationStep) = 0;
	}

	if (WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::TitleMenuSplash)) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::TitleMenuElapsedTicks) < 4)
	{
		Runtime.Field(Self, FieldId::TitleMenuElapsedTicks) =
			IntMath::Add(Runtime.Field(Self, FieldId::TitleMenuElapsedTicks), 1);
		return;
	}

	Runtime.Field(Self, FieldId::TitleMenuElapsedTicks) = 0;
	const GameValue Splash = Runtime.Field(Self, FieldId::TitleMenuSplash);
	const GameValue IsDrawEnabled =
		Behavior::WidgetIsDrawEnabled(Runtime, Runtime.Field(Self, FieldId::TitleMenuSplash)) == 0;
	WidgetLogic::SetDrawEnabled(Runtime, Splash, IsDrawEnabled);
}

void TitleMenuLogic::SelectAction(Engine& Runtime, GameValue Self, GameValue Selection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TitleMenuSelectedAction) = Selection;
	const GameValue Banner = Runtime.Field(Self, FieldId::TitleMenuBanner);
	TitleBannerLogic::SetActionFrames(
		Runtime, Banner, Runtime.At(Runtime.Static(Kind::TitleMenu, Shared::TitleMenuActionTable), Selection));
}
