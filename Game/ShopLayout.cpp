#include "Behavior.h"
#include "ShopLayout.h"

ShopLayout::ShopLayout(Engine& InRuntime) : Runtime(InRuntime)
{
}

GameValue ShopLayout::AddAmount(GameValue Parent, GameValue Amount, GameValue Y)
{
	GameValue Display = Runtime.New(Kind::GoldDisplay);
	GoldDisplayLogic::BuildGoldDisplay(Runtime, Display, Amount, LayoutRules::ShopGoldX, Y);
	Behavior::WidgetGroupAddChild(Runtime, Parent, Display);
	return Display;
}

void ShopLayout::AddBorder(GameValue Parent)
{
	GameValue Width = WidgetLogic::Width(Runtime, Parent);
	GameValue Height = WidgetLogic::Height(Runtime, Parent);
	GameValue Border = Runtime.New(Kind::PanelBorder);
	PanelBorderLogic::BuildPanelBorder(Runtime, Border, 0, 0, Width, Height);
	Behavior::WidgetGroupAddChild(Runtime, Parent, Border);
}

GameValue ShopLayout::AddGroup(GameValue Parent, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	GameValue Group = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime, Group, X, Y, Width, Height);
	Behavior::WidgetGroupAddChild(Runtime, Parent, Group);
	return Group;
}

GameValue ShopLayout::AddLabel(GameValue Parent, const Wide& Text, GameValue X, GameValue Y, GameValue Anchor)
{
	GameValue Label = Runtime.New(Kind::Label);
	LabelLogic::InitializeLabelState(
		Runtime, Label, Runtime.Intern(Text), X, Y, Anchor, Palette::Copper, Palette::Parchment, 1);
	Behavior::WidgetGroupAddChild(Runtime, Parent, Label);
	return Label;
}

void ShopLayout::AddStockCell(GameValue Panel, GameValue Stock, GameValue Slot, GameValue Item, GameValue FirstRow)
{
	GameValue Area = Runtime.Field(Panel, FieldId::ShopPanelStockArea);
	GameValue Cell = Runtime.New(Kind::ItemCell);
	ItemCellLogic::BuildItemCell(Runtime,
		Cell,
		Item,
		LayoutRules::ShopStockInset + Slot % 8 * LayoutRules::ShopCellSize,
		FirstRow + Slot / 8 * LayoutRules::ShopCellSize);
	Runtime.At(Stock, Slot) = Cell;
	Behavior::WidgetGroupAddChild(Runtime, Area, Cell);
}

void ShopLayout::BuildInventory(GameValue Panel)
{
	GameValue Page = 0;

	for (GameValue Index = 0; Index < 4; ++Index)
	{
		GameValue State = SaveGameLogic::BagPageAt(Runtime, Index);

		if (BagPageLogic::IsSelected(Runtime, State))
		{
			Page = Index;
		}
	}

	GameValue Bag = Runtime.Array(Kind::ArrayOfObject, 16);
	Runtime.Field(Panel, FieldId::ShopPanelBagCells) = Bag;
	GameValue BagArea = Runtime.Field(Panel, FieldId::ShopPanelBagArea);

	for (GameValue Index = 0; Index < 16; ++Index)
	{
		GameValue Item = SaveGameLogic::BagItem(Runtime, Page, Index);
		GameValue Cell = Runtime.New(Kind::ItemCell);
		ItemCellLogic::BuildItemCell(Runtime,
			Cell,
			Item,
			LayoutRules::ShopBagInset + Index % 4 * LayoutRules::ShopCellSize,
			LayoutRules::ShopBagInset + Index / 4 * LayoutRules::ShopCellSize);
		Runtime.At(Bag, Index) = Cell;
		Behavior::WidgetGroupAddChild(Runtime, BagArea, Cell);
	}

	GameValue Equipment = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Field(Panel, FieldId::ShopPanelEquippedCells) = Equipment;
	GameValue EquipmentArea = Runtime.Field(Panel, FieldId::ShopPanelEquipmentArea);

	for (GameValue Index = 0; Index < 5; ++Index)
	{
		GameValue Item = SaveGameLogic::EquippedItem(Runtime, Index);
		GameValue Cell = Runtime.New(Kind::EquippedCell);
		EquippedCellLogic::BuildEquippedCell(Runtime,
			Cell,
			Item,
			LayoutRules::ShopBagInset,
			LayoutRules::ShopBagInset + Index * LayoutRules::ShopCellSize);
		Runtime.At(Equipment, Index) = Cell;
		Behavior::WidgetGroupAddChild(Runtime, EquipmentArea, Cell);
	}

	GameValue Tabs = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Field(Panel, FieldId::ShopPanelTabs) = Tabs;
	GameValue TabArea = Runtime.Field(Panel, FieldId::ShopPanelTabArea);

	for (GameValue Index = 0; Index < 4; ++Index)
	{
		GameValue State = SaveGameLogic::BagPageAt(Runtime, Index);
		GameValue Tab = Runtime.New(Kind::BagTab);
		BagTabLogic::BuildBagTab(Runtime, Tab, State, Index * LayoutRules::ShopCellSize, 0);
		Runtime.At(Tabs, Index) = Tab;
		Behavior::WidgetGroupAddChild(Runtime, TabArea, Tab);
	}

	GameValue Cursor = Runtime.New(Kind::SelectionBorder);
	SelectionBorderLogic::BuildSelectionBorder(
		Runtime, Cursor, 0, 0, LayoutRules::ShopCursorSize, LayoutRules::ShopCursorSize);
	Runtime.Field(Panel, FieldId::ShopPanelCursor) = Cursor;
	Behavior::WidgetGroupAddChild(Runtime, BagArea, Cursor);
	Behavior::ShopPanelSelectCell(Runtime, Panel, 0);
}

void ShopLayout::CreatePreview(
	GameValue Panel, FieldId::Index Gold, FieldId::Index Preview, Kind::Index Type, PanelInitializer InitializePanel)
{
	GameValue Area = Runtime.Field(Panel, FieldId::ShopPanelStockArea);
	AddLabel(Area, GameText::ShopLayoutCreatePreviewLine1, LayoutRules::ShopBagInset, LayoutRules::ShopCellSize);
	Runtime.Field(Panel, Gold) = AddAmount(Area, SaveGameLogic::Gold(Runtime), LayoutRules::ShopGoldY);
	GameValue FirstCell = ShopPanelLogic::BagCell(Runtime, Panel, 0);
	GameValue Item = ItemCellLogic::Item(Runtime, FirstCell);
	GameValue Details = Runtime.New(Type);
	InitializePanel(Runtime, Details, Item, LayoutRules::ShopBagInset, LayoutRules::ShopDetailsY);
	Runtime.Field(Panel, Preview) = Details;
	Behavior::WidgetGroupAddChild(Runtime, Area, Details);
}

void ShopLayout::RefreshGold(GameValue Display)
{
	GameValue Digits = GoldDisplayLogic::Digits(Runtime, Display);
	GameValue Gold = SaveGameLogic::Gold(Runtime);
	GaugeSegmentLogic::SetDigits(Runtime, Digits, Runtime.String(std::to_wstring(Gold)));
}
