#pragma once
#include "Engine.h"

class ShopLayout
{
	public:
		explicit ShopLayout(Engine& InRuntime);

		GameValue AddAmount(GameValue Parent, GameValue Amount, GameValue Y);
		void AddBorder(GameValue Parent);
		GameValue AddGroup(GameValue Parent, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		GameValue AddLabel(GameValue Parent, const Wide& Text, GameValue X, GameValue Y, GameValue Anchor = 36);
		void AddStockCell(GameValue Panel, GameValue Stock, GameValue Slot, GameValue Item, GameValue FirstRow);
		void BuildInventory(GameValue Panel);
		void CreatePreview(GameValue Panel,
			FieldId::Index Gold,
			FieldId::Index Preview,
			Kind::Index Type,
			PanelInitializer InitializePanel);
		void RefreshGold(GameValue Display);

	private:
		Engine& Runtime;
};
