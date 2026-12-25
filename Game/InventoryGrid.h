#pragma once
#include "Engine.h"

// A single input or selection change. The owning panel keeps all widget references alive.
class InventoryGrid
{
	public:
		InventoryGrid(Engine& InRuntime, GameValue InPanel);

		bool HandleButton(GameValue Button, GameValue Actions);
		void PositionStockCursor(GameValue Index);
		void RefreshPreview(GameValue Preview, ItemPresenter ShowItem);
		void SelectCell(GameValue Index);

	protected:
		void Activate(GameValue Actions);
		void ChangePage();
		void Focus(GameValue Area, GameValue Index);
		void MoveDown();
		void MoveLeft();
		void MoveRight();
		void MoveUp();
		void PositionCursor(GameValue Cell);
		GameValue SelectedCell() const;

	private:
		static constexpr int BagColumns = 4;
		static constexpr int StockColumns = 8;
		Engine& Runtime;
		GameValue Panel;
		bool Backpack;
		GameValue Cursor;
		GameValue Area;
		GameValue Index;
		GameValue BagArea;
		GameValue EquipmentArea;
		GameValue TabArea;
		GameValue StockArea;
		GameValue Bag;
		GameValue Equipment;
		GameValue Tabs;
		GameValue Stock = 0;
};
