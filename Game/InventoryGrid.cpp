#include "Behavior.h"
#include "InventoryGrid.h"
#include "MenuFlow.h"

InventoryGrid::InventoryGrid(Engine& InRuntime, GameValue InPanel)
	: Runtime(InRuntime), Panel(InPanel), Backpack(Runtime.Is(Panel, Kind::Backpack))
{
	Cursor = Runtime.Field(Panel, Backpack ? FieldId::BackpackCursor : FieldId::ShopPanelCursor);
	Area = WidgetLogic::ParentGroup(Runtime, Cursor);
	Index = Runtime.Field(Panel, Backpack ? FieldId::BackpackItemIndex : FieldId::ShopPanelSelectedIndex);
	BagArea = Runtime.Field(Panel, Backpack ? FieldId::BackpackBagArea : FieldId::ShopPanelBagArea);
	EquipmentArea = Runtime.Field(Panel, Backpack ? FieldId::BackpackEquipmentArea : FieldId::ShopPanelEquipmentArea);
	TabArea = Runtime.Field(Panel, Backpack ? FieldId::BackpackTabArea : FieldId::ShopPanelTabArea);
	StockArea = Backpack ? 0 : Runtime.Field(Panel, FieldId::ShopPanelStockArea);
	Bag = Runtime.Field(Panel, Backpack ? FieldId::BackpackBagCells : FieldId::ShopPanelBagCells);
	Equipment = Runtime.Field(Panel, Backpack ? FieldId::BackpackEquippedCells : FieldId::ShopPanelEquippedCells);
	Tabs = Runtime.Field(Panel, Backpack ? FieldId::BackpackTabs : FieldId::ShopPanelTabs);

	if (Runtime.Is(Panel, Kind::EquipmentShop))
	{
		Stock = Runtime.Field(Panel, FieldId::EquipmentShopStock);
	}
	else if (Runtime.Is(Panel, Kind::GambleShop))
	{
		Stock = Runtime.Field(Panel, FieldId::GambleShopStock);
	}
	else if (Runtime.Is(Panel, Kind::Warehouse))
	{
		Stock = Runtime.Field(Panel, FieldId::WarehouseStock);
	}
}

bool InventoryGrid::HandleButton(GameValue Button, GameValue Actions)
{
	if (Button == 1 || Button == 2048)
	{
		MoveUp();
		return true;
	}
	else if (Button == 2 || Button == 131072)
	{
		MoveDown();
		return true;
	}
	else if (Button == 4 || Button == 8192)
	{
		MoveLeft();
		return true;
	}
	else if (Button == 8 || Button == 32768)
	{
		MoveRight();
		return true;
	}
	else if (Button == 16 || Button == 32 || Button == 16384)
	{
		if (Actions)
		{
			Activate(Actions);
		}

		return true;
	}
	else if (Button == 64)
	{
		if (!Backpack)
		{
			Behavior::PanelStartClosing(Runtime, Panel);
			return true;
		}

		return false;
	}
	else
	{
		return false;
	}
}

void InventoryGrid::PositionStockCursor(GameValue InIndex)
{
	PositionCursor(Runtime.At(Stock, InIndex));
}

void InventoryGrid::RefreshPreview(GameValue Preview, ItemPresenter ShowItem)
{
	// The base panel selects the initial slot before the shop creates its preview.
	if (!Preview || Area == TabArea)
	{
		return;
	}

	if (ShowItem == TradePreviewLogic::ShowItem)
	{
		TradePreviewLogic::SetBuying(Runtime, Preview, Area == StockArea);
	}

	GameValue Item = ItemCellLogic::Item(Runtime, SelectedCell());
	ShowItem(Runtime, Preview, Item);
}

void InventoryGrid::SelectCell(GameValue InIndex)
{
	Index = InIndex;
	Runtime.Field(Panel, Backpack ? FieldId::BackpackItemIndex : FieldId::ShopPanelSelectedIndex) = Index;

	if (Area == StockArea)
	{
		Behavior::ShopPanelPositionStockCursor(Runtime, Panel, Index);
	}
	else
	{
		GameValue Cell = SelectedCell();
		PositionCursor(Cell);

		if (Backpack)
		{
			GameValue Description = Runtime.Field(Panel, FieldId::BackpackDescription);
			GameValue Item = Area == TabArea ? 0 : ItemCellLogic::Item(Runtime, Cell);
			Behavior::ItemCellSetItem(Runtime, Description, Item);
		}
	}

	GameValue Flash = Runtime.New(Kind::CursorFlash);
	CursorFlashLogic::BuildCursorFlash(Runtime, Flash, Cursor);
	Behavior::WidgetGroupAddChild(Runtime, Area, Flash);
}

void InventoryGrid::Activate(GameValue Actions)
{
	if (Area == TabArea)
	{
		ChangePage();
		return;
	}

	GameValue Item = ItemCellLogic::Item(Runtime, SelectedCell());

	if (EquipmentLogic::IsEmpty(Runtime, Item))
	{
		return;
	}

	// Stock panels put their purchase or withdrawal actions before the two player lists.
	GameValue List = Area == StockArea ? 0 : (Stock ? 1 : 0) + (Area == EquipmentArea ? 1 : 0);

	if (Runtime.Is(Panel, Kind::AppraisalShop) && !EquipmentLogic::IsIdentified(Runtime, Item))
	{
		List += 2;
	}

	GameValue Choices = Runtime.At(Actions, List);
	GameValue X = WidgetLogic::AbsoluteX(Runtime, Cursor);
	GameValue Y = WidgetLogic::AbsoluteY(Runtime, Cursor);
	GameValue Popup = Runtime.New(Kind::ItemActions);
	ItemActionsLogic::BuildItemActions(Runtime, Popup, Panel, Choices, X, Y, Item);
	MenuFlow::Attach(Runtime, Panel, Popup);
}

void InventoryGrid::ChangePage()
{
	GameValue Selected = BagTabLogic::Page(Runtime, Runtime.At(Tabs, Index));

	if (!BagPageLogic::IsUnlocked(Runtime, Selected) || !BagPageLogic::CanSelect(Runtime, Selected))
	{
		return;
	}

	for (GameValue Tab = 0; Tab < Runtime.Length(Tabs); ++Tab)
	{
		GameValue Page = BagTabLogic::Page(Runtime, Runtime.At(Tabs, Tab));
		BagPageLogic::Deselect(Runtime, Page);
	}

	BagPageLogic::Select(Runtime, Selected);

	for (GameValue Slot = 0; Slot < Runtime.Length(Bag); ++Slot)
	{
		GameValue Item = SaveGameLogic::BagItem(Runtime, Index, Slot);
		Behavior::ItemCellSetItem(Runtime, Runtime.At(Bag, Slot), Item);
	}
}

void InventoryGrid::Focus(GameValue Destination, GameValue NewIndex)
{
	if (Area != Destination)
	{
		Behavior::WidgetGroupAddChild(Runtime, Destination, Cursor);
	}

	if (Backpack)
	{
		BackpackLogic::SelectCell(Runtime, Panel, NewIndex);
	}
	else
	{
		Behavior::ShopPanelSelectCell(Runtime, Panel, NewIndex);
	}
}

void InventoryGrid::MoveDown()
{
	if (Area == BagArea)
	{
		if (Index + BagColumns < Runtime.Length(Bag))
		{
			Focus(BagArea, Index + BagColumns);
		}
		else if (Index % BagColumns < Runtime.Length(Tabs))
		{
			Focus(TabArea, Index % BagColumns);
		}
	}
	else if (Area == EquipmentArea && Index + 1 < Runtime.Length(Equipment))
	{
		Focus(EquipmentArea, Index + 1);
	}
	else if (Area == StockArea && Stock)
	{
		if (Index + StockColumns < Runtime.Length(Stock))
		{
			Focus(StockArea, Index + StockColumns);
		}
		else if (Index % StockColumns < BagColumns)
		{
			Focus(BagArea, Index % StockColumns);
		}
	}
}

void InventoryGrid::MoveLeft()
{
	if (Area == EquipmentArea)
	{
		// The fifth equipment slot is aligned with the tabs, below the four bag rows.
		if (Index < Runtime.Length(Bag) / BagColumns)
		{
			Focus(BagArea, (Index + 1) * BagColumns - 1);
		}
		else
		{
			Focus(TabArea, Runtime.Length(Tabs) - 1);
		}
	}
	else if ((Area == BagArea && Index % BagColumns > 0) || (Area == TabArea && Index > 0) ||
		(Area == StockArea && Index % StockColumns > 0))
	{
		Focus(Area, Index - 1);
	}
}

void InventoryGrid::MoveRight()
{
	if (Area == BagArea)
	{
		if (Index % BagColumns + 1 < BagColumns)
		{
			Focus(BagArea, Index + 1);
		}
		else
		{
			Focus(EquipmentArea, Index / BagColumns);
		}
	}
	else if (Area == TabArea)
	{
		if (Index + 1 < Runtime.Length(Tabs))
		{
			Focus(TabArea, Index + 1);
		}
		else
		{
			Focus(EquipmentArea, Runtime.Length(Equipment) - 1);
		}
	}
	else if (Area == StockArea && Index % StockColumns + 1 < StockColumns)
	{
		Focus(StockArea, Index + 1);
	}
}

void InventoryGrid::MoveUp()
{
	if (Area == BagArea)
	{
		if (Index >= BagColumns)
		{
			Focus(BagArea, Index - BagColumns);
		}
		else if (Stock)
		{
			Focus(StockArea, Runtime.Length(Stock) - StockColumns + Index);
		}
	}
	else if (Area == EquipmentArea && Index > 0)
	{
		Focus(EquipmentArea, Index - 1);
	}
	else if (Area == TabArea)
	{
		Focus(BagArea, Runtime.Length(Bag) - BagColumns + Index);
	}
	else if (Area == StockArea && Index >= StockColumns)
	{
		Focus(StockArea, Index - StockColumns);
	}
}

void InventoryGrid::PositionCursor(GameValue Cell)
{
	GameValue X = Behavior::WidgetScreenX(Runtime, Cell) - LayoutRules::InventoryCursorInset;
	GameValue Y = Behavior::WidgetScreenY(Runtime, Cell) - LayoutRules::InventoryCursorInset;
	WidgetLogic::MoveTo(Runtime, Cursor, X, Y);
}

GameValue InventoryGrid::SelectedCell() const
{
	if (Area == BagArea)
	{
		return Runtime.At(Bag, Index);
	}

	if (Area == EquipmentArea)
	{
		return Runtime.At(Equipment, Index);
	}

	return Runtime.At(Area == TabArea ? Tabs : Stock, Index);
}
