#include "Behavior.h"
#include "InventoryGrid.h"
#include "ShopLayout.h"
#include "Symbols.h"
#include "IntegerMath.h"
#include "MenuFlow.h"
#include <algorithm>

void TownLabelLogic::BuildTownLabel(Engine& Runtime,
	GameValue Self,
	GameValue IncomingTownView,
	GameValue LocationIndex,
	GameValue OriginX,
	GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::TownLabelLocation) = LocationIndex;
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	WidgetLogic::ResizeTo(Runtime, Self, 0, LayoutRules::TownLabelHalfHeight);
}

void TownLabelLogic::Collapse(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TownLabelExpanded) = 0;
}

void TownLabelLogic::Draw(Engine& Runtime, GameValue Label, GameValue Context)
{
	Frame Scope(Runtime, Label, __FUNCTION__);
	const GameValue HalfWidth = WidgetLogic::Width(Runtime, Label);
	const GameValue HalfHeight = WidgetLogic::Height(Runtime, Label);

	if (HalfWidth <= 0)
	{
		return;
	}

	const GameValue View = WidgetLogic::ParentGroup(Runtime, Label);
	const GameValue Right = WidgetLogic::Width(Runtime, View) - 1;
	const GameValue Center = std::clamp(Behavior::WidgetScreenX(Runtime, Label), HalfWidth, Right - HalfWidth);
	const GameValue Bottom = Behavior::WidgetScreenY(Runtime, Label) - LayoutRules::TownLabelBottomInset;
	const GameValue Left = Center - HalfWidth;
	const GameValue Top = Bottom - 2 * HalfHeight;
	DrawingContextLogic::SetColor(Runtime, Context, Palette::Highlight);
	DrawingContextLogic::FillRectangle(Runtime, Context, Left, Top, 2 * HalfWidth, 2 * HalfHeight);
	DrawingContextLogic::SetColor(Runtime, Context, Palette::Umber);
	DrawingContextLogic::DrawRectangle(Runtime, Context, Left, Top, 2 * HalfWidth, 2 * HalfHeight);
	DrawingContextLogic::SetColor(Runtime, Context, Palette::GoldEdge);
	DrawingContextLogic::DrawRectangle(Runtime, Context, Left + 1, Top + 1, 2 * HalfWidth - 2, 2 * HalfHeight - 2);

	if (HalfWidth >= LayoutRules::TownLabelHalfWidth)
	{
		const GameValue Names = Runtime.Static(Kind::TownLabel, Shared::TownLabelNames);
		const GameValue Text = Runtime.At(Names, Runtime.Field(Label, FieldId::TownLabelLocation));
		DrawingContextLogic::DrawStyledText(
			Runtime, Context, Text, Center, Bottom - HalfHeight, 3, Palette::Shadow, Palette::Ivory);
	}
}

void TownLabelLogic::Expand(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TownLabelExpanded) = 1;
}

void TownLabelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TownLabel, __FUNCTION__);

	const GameValue Names = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.Fill(Names,
		0,
		{Runtime.Intern(GameText::TownLabelInitializeLine1),
			Runtime.Intern(GameText::TownLabelInitializeLine2),
			Runtime.Intern(GameText::TownLabelInitializeLine3),
			Runtime.Intern(GameText::TownLabelInitializeLine4),
			Runtime.Intern(GameText::TownLabelInitializeLine5),
			Runtime.Intern(GameText::TownLabelInitializeLine6)});
	Runtime.Static(Kind::TownLabel, Shared::TownLabelNames) = Names;
}

void TownLabelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HalfWidth = WidgetLogic::Width(Runtime, Self);
	const GameValue TargetWidth = Runtime.Field(Self, FieldId::TownLabelExpanded) ? LayoutRules::TownLabelHalfWidth : 0;
	const GameValue Step = LayoutRules::TownLabelExpansionStep;
	const GameValue WidthChange = std::clamp(TargetWidth - HalfWidth, -Step, Step);

	if (WidthChange != 0)
	{
		WidgetLogic::ResizeBy(Runtime, Self, WidthChange, 0);
	}
}

GameValue ShopPanelLogic::BagArea(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ShopPanelBagArea);
}

GameValue ShopPanelLogic::BagCell(Engine& Runtime, GameValue Self, GameValue BagSlot)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::ShopPanelBagCells), BagSlot);
}

void ShopPanelLogic::BuildShopPanel(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TownPanelLogic::BuildTownPanel(Runtime, Self);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	const GameValue Title = Runtime.New(Kind::Label);
	LabelLogic::InitializeLabelState(Runtime, Title, Text, 0, 0, 3, Palette::Copper, Palette::Parchment, 1);
	Runtime.Field(Self, FieldId::ShopPanelTitle) = Title;
}

GameValue ShopPanelLogic::Cursor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ShopPanelCursor);
}

void ShopPanelLogic::DrawContent(Engine& Runtime, GameValue Panel, GameValue Context)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	GameValue Left = Behavior::WidgetScreenX(Runtime, Panel);
	GameValue Top = Behavior::WidgetScreenY(Runtime, Panel);
	GameValue Right = Left + WidgetLogic::Width(Runtime, Panel);
	GameValue Bottom = Top + WidgetLogic::Height(Runtime, Panel);
	GameValue Assets = MenuAssetsLogic::Instance(Runtime);
	GameValue Corner = Runtime.Field(Assets, FieldId::MenuAssetsTexture);
	DrawingContextLogic::DrawImage(Runtime, Context, Corner, Left, Top, 20);
	DrawingContextLogic::DrawTransformedImage(Runtime, Context, Corner, Left, Bottom, 36, 1);
	DrawingContextLogic::DrawTransformedImage(Runtime, Context, Corner, Right, Top, 24, 2);
	DrawingContextLogic::DrawTransformedImage(Runtime, Context, Corner, Right, Bottom, 40, 3);
}

void ShopPanelLogic::DrawFooter(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Footer = Runtime.Field(Self, FieldId::ShopPanelFooter);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	PanelIconsLogic::DrawContent(Runtime,
		Footer,
		Context,
		ScreenX,
		IntMath::Subtract(
			IntMath::Add(ScreenY, WidgetLogic::Height(Runtime, Self)), LayoutRules::ShopPanelDrawFooterScreenYInset));
	PanelLogic::DrawChildren(Runtime, Self, Context);
}

GameValue ShopPanelLogic::EquipmentArea(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ShopPanelEquipmentArea);
}

GameValue ShopPanelLogic::EquippedCell(Engine& Runtime, GameValue Self, GameValue EquipmentSlot)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::ShopPanelEquippedCells), EquipmentSlot);
}

bool ShopPanelLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	if (EventType == 1 && PanelLogic::Phase(Runtime, Panel) == 1)
	{
		InventoryGrid Grid(Runtime, Panel);
		Grid.HandleButton(ButtonMask, 0);
	}

	return false;
}

void ShopPanelLogic::OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	WidgetLogic::OnAttach(Runtime, Panel, ParentWidget);
	ShopLayout Layout(Runtime);
	GameValue Width = WidgetLogic::Width(Runtime, Panel);
	GameValue Height = WidgetLogic::Height(Runtime, Panel);
	GameValue Footer = Runtime.New(Kind::PanelIcons);
	PanelIconsLogic::BuildPanelIcons(Runtime, Footer, Width);
	Runtime.Field(Panel, FieldId::ShopPanelFooter) = Footer;

	// The header and the content slide in from opposite sides of the viewport.
	constexpr GameValue Margin = LayoutRules::ShopPanelMargin;
	constexpr GameValue HeaderHeight = LayoutRules::ShopPanelHeaderHeight;
	constexpr GameValue BagWidth = LayoutRules::ShopPanelBagWidth;
	constexpr GameValue BagHeight = LayoutRules::ShopPanelBagHeight;
	GameValue Inside = Width - Margin * 2;
	GameValue BagTop = Height - HeaderHeight - BagHeight - LayoutRules::ShopFooterInset;
	GameValue Header = Layout.AddGroup(Panel, Margin, -HeaderHeight, Inside, HeaderHeight);
	GameValue Content = Layout.AddGroup(Panel, 0, Height, Width, Height - HeaderHeight);
	Runtime.Field(Panel, FieldId::ShopPanelHeader) = Header;
	Runtime.Field(Panel, FieldId::ShopPanelContent) = Content;
	Layout.AddBorder(Header);
	GameValue Title = Runtime.Field(Panel, FieldId::ShopPanelTitle);
	Behavior::WidgetGroupAddChild(Runtime, Header, Title);

	GameValue Bag = Layout.AddGroup(Content, Margin, BagTop, BagWidth, BagHeight);
	GameValue Equipment = Layout.AddGroup(Content, Margin + BagWidth, BagTop, Inside - BagWidth, BagHeight);
	GameValue Stock = Layout.AddGroup(Content, Margin, 0, Inside, BagTop);
	GameValue Tabs = Layout.AddGroup(Content,
		Margin + LayoutRules::ShopBagInset,
		BagTop + BagHeight - LayoutRules::ShopBagTabInset,
		BagWidth - LayoutRules::ShopBagTabTrim,
		LayoutRules::ShopCellSize);
	Runtime.Field(Panel, FieldId::ShopPanelBagArea) = Bag;
	Runtime.Field(Panel, FieldId::ShopPanelEquipmentArea) = Equipment;
	Runtime.Field(Panel, FieldId::ShopPanelStockArea) = Stock;
	Runtime.Field(Panel, FieldId::ShopPanelTabArea) = Tabs;
	Layout.AddBorder(Bag);
	Layout.AddBorder(Equipment);
	Layout.AddBorder(Stock);
	WidgetLogic::MoveTo(Runtime, Title, Inside / 2, HeaderHeight / 2);
	Layout.BuildInventory(Panel);
}

void ShopPanelLogic::PositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ShopPanelLogic::SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InventoryGrid Grid(Runtime, Self);
	Grid.SelectCell(CellIndex);
}

GameValue ShopPanelLogic::SelectedIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ShopPanelSelectedIndex);
}

GameValue ShopPanelLogic::StockArea(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ShopPanelStockArea);
}

GameValue ShopPanelLogic::Tab(Engine& Runtime, GameValue Self, GameValue TabIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::ShopPanelTabs), TabIndex);
}

GameValue ShopPanelLogic::TabArea(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ShopPanelTabArea);
}

void ShopPanelLogic::Tick(Engine& Runtime, GameValue Panel)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	GameValue Phase = PanelLogic::Phase(Runtime, Panel);

	if (Phase != 0 && Phase != 2)
	{
		return;
	}

	GameValue Header = Runtime.Field(Panel, FieldId::ShopPanelHeader);
	GameValue Content = Runtime.Field(Panel, FieldId::ShopPanelContent);
	GameValue HeaderY = Behavior::WidgetScreenY(Runtime, Header);
	GameValue ContentY = Behavior::WidgetScreenY(Runtime, Content);
	GameValue HeaderHeight = WidgetLogic::Height(Runtime, Header);
	GameValue ContentHeight = WidgetLogic::Height(Runtime, Content);

	if (Phase == 0)
	{
		if (HeaderY < 0)
		{
			GameValue Top = std::min<GameValue>(0, HeaderY + HeaderHeight / 4);
			WidgetLogic::MoveTo(Runtime, Header, Behavior::WidgetScreenX(Runtime, Header), Top);
		}

		if (ContentY > HeaderHeight)
		{
			GameValue Top = std::max(HeaderHeight, ContentY - ContentHeight / 4);
			WidgetLogic::MoveTo(Runtime, Content, Behavior::WidgetScreenX(Runtime, Content), Top);
		}

		if (HeaderY >= 0 && ContentY <= HeaderHeight)
		{
			PanelLogic::Activate(Runtime, Panel, 1);
		}

		return;
	}

	GameValue Screen = GameLoopLogic::Instance(Runtime);
	GameValue Bottom = GameLoopLogic::ScreenHeight(Runtime, Screen);

	if (HeaderY > -HeaderHeight)
	{
		WidgetLogic::MoveBy(Runtime, Header, 0, -HeaderHeight / 4);
	}

	if (ContentY < Bottom)
	{
		WidgetLogic::MoveBy(Runtime, Content, 0, ContentHeight / 4);
	}

	if (HeaderY <= -HeaderHeight && ContentY >= Bottom)
	{
		WidgetLogic::SetVisible(Runtime, Panel, 0);
	}
}

void EquipmentShopLogic::BuildEquipmentShop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::BuildShopPanel(Runtime, Self, Runtime.Intern(GameText::EquipmentShopCreateLine1));
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool EquipmentShopLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	if (EventType == 1 && PanelLogic::Phase(Runtime, Panel) == 1)
	{
		InventoryGrid Grid(Runtime, Panel);
		Grid.HandleButton(ButtonMask, Runtime.Static(Kind::EquipmentShop, Shared::EquipmentShopActions));
	}

	return false;
}

void EquipmentShopLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::EquipmentShop, __FUNCTION__);

	const GameValue Actions = Runtime.Array(Kind::ArrayOfObject, 3);
	const GameValue ActionsRow0 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(ActionsRow0,
		0,
		{Runtime.Intern(GameText::ItemActionsActivateLine3),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 0) = ActionsRow0;
	const GameValue ActionsRow1 = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(ActionsRow1,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::ItemActionsActivateLine5),
			Runtime.Intern(GameText::InventoryEquipLine2),
			Runtime.Intern(GameText::BackpackInitializeLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 1) = ActionsRow1;
	const GameValue ActionsRow2 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(ActionsRow2,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 2) = ActionsRow2;
	Runtime.Static(Kind::EquipmentShop, Shared::EquipmentShopActions) = Actions;
}

void EquipmentShopLogic::OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	ShopPanelLogic::OnAttach(Runtime, Panel, ParentWidget);
	ShopLayout Layout(Runtime);
	Layout.CreatePreview(Panel,
		FieldId::EquipmentShopGold,
		FieldId::EquipmentShopPreview,
		Kind::TradePreview,
		TradePreviewLogic::BuildTradePreview);
	GameValue Area = Runtime.Field(Panel, FieldId::ShopPanelStockArea);
	GameValue FirstRow = WidgetLogic::Height(Runtime, Area) - LayoutRules::ShopBagInset - 3 * LayoutRules::ShopCellSize;
	GameValue Stock = Runtime.Array(Kind::ArrayOfObject, 24);
	Runtime.Field(Panel, FieldId::EquipmentShopStock) = Stock;

	GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
	GameValue Level = HeroStatsLogic::Level(Runtime, CurrentHero);
	GameValue MinLevel = Difficulty == 0 ? std::min<GameValue>(Rewards::NormalShopLevelLimit, Level) : Level;
	GameValue HeroClass = HeroStatsLogic::HeroClass(Runtime, CurrentHero);
	GameValue Offers = EquipmentLogic::BuildShopStock(
		Runtime, MinLevel, MinLevel + Rewards::ShopOfferLevelSpan, HeroClass, Difficulty);
	GameValue Count = Runtime.Length(Offers);
	bool Sample = Count > Runtime.Length(Stock);

	// Keep small catalogues in order. Sample larger ones without replacement.
	for (GameValue Slot = 0; Slot < Runtime.Length(Stock); ++Slot)
	{
		GameValue Choice = Sample ? GameRandomLogic::NextBelow(Runtime, Count - Slot) : Slot;
		GameValue Item = 0;

		if (Slot < Count)
		{
			Item = Runtime.At(Offers, Choice);
			Runtime.Check(Item, Kind::Equipment);
		}
		else
		{
			Item = Runtime.New(Kind::Equipment);
			EquipmentLogic::InitializeEmptySlot(Runtime, Item);
		}

		Layout.AddStockCell(Panel, Stock, Slot, Item, FirstRow);

		if (Sample)
		{
			Runtime.RemoveElementAt(Offers, Choice);
		}
	}
}

void EquipmentShopLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Wide Choice = Runtime.ToString(SelectedLabel);

	if (Choice == GameText::ItemActionsActivateLine3 || Choice == GameText::ItemActionsActivateLine5)
	{
		ShopLayout Layout(Runtime);
		Layout.RefreshGold(Runtime.Field(Self, FieldId::EquipmentShopGold));
	}
}

void EquipmentShopLogic::PositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InventoryGrid Grid(Runtime, Self);
	Grid.PositionStockCursor(StockIndex);
}

void EquipmentShopLogic::SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::SelectCell(Runtime, Self, CellIndex);
	InventoryGrid Grid(Runtime, Self);
	Grid.RefreshPreview(Runtime.Field(Self, FieldId::EquipmentShopPreview), TradePreviewLogic::ShowItem);
}

void UpgradeShopLogic::BuildUpgradeShop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::BuildShopPanel(Runtime, Self, Runtime.Intern(GameText::UpgradeShopCreateLine1));
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool UpgradeShopLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	if (EventType == 1 && PanelLogic::Phase(Runtime, Panel) == 1)
	{
		InventoryGrid Grid(Runtime, Panel);
		Grid.HandleButton(ButtonMask, Runtime.Static(Kind::UpgradeShop, Shared::UpgradeShopActions));
	}

	return false;
}

void UpgradeShopLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::UpgradeShop, __FUNCTION__);

	const GameValue Actions = Runtime.Array(Kind::ArrayOfObject, 2);
	const GameValue ActionsRow0 = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(ActionsRow0,
		0,
		{Runtime.Intern(GameText::InventoryUpgradeLine2),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::InventoryEquipLine2),
			Runtime.Intern(GameText::BackpackInitializeLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 0) = ActionsRow0;
	const GameValue ActionsRow1 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(ActionsRow1,
		0,
		{Runtime.Intern(GameText::InventoryUpgradeLine2),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 1) = ActionsRow1;
	Runtime.Static(Kind::UpgradeShop, Shared::UpgradeShopActions) = Actions;
}

void UpgradeShopLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue ParentWidget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::OnAttach(Runtime, Self, ParentWidget);
	ShopLayout Layout(Runtime);
	Layout.CreatePreview(Self,
		FieldId::UpgradeShopGold,
		FieldId::UpgradeShopPreview,
		Kind::UpgradePreview,
		UpgradePreviewLogic::BuildUpgradePreview);
}

void UpgradeShopLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Wide Choice = Runtime.ToString(SelectedLabel);

	if (Choice == GameText::InventoryUpgradeLine2)
	{
		ShopLayout Layout(Runtime);
		Layout.RefreshGold(Runtime.Field(Self, FieldId::UpgradeShopGold));
	}
}

void UpgradeShopLogic::SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::SelectCell(Runtime, Self, CellIndex);
	InventoryGrid Grid(Runtime, Self);
	Grid.RefreshPreview(Runtime.Field(Self, FieldId::UpgradeShopPreview), UpgradePreviewLogic::ShowItem);
}

void PotionShopLogic::BuildPotionShop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TownPanelLogic::BuildTownPanel(Runtime, Self);
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
	const GameValue PanelTop =
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
								LayoutRules::PotionShopBuildHeightInset),
			1);
	Behavior::WidgetSetBounds(Runtime,
		Self,
		0,
		PanelTop,
		GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)),
		LayoutRules::PotionShopBuildSetBoundsHeight);
}

bool PotionShopLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	GameValue Quantity = Runtime.Field(Panel, FieldId::PotionShopQuantity);

	if (EventType == 2)
	{
		GameValue Remaining = SaveGameLogic::PotionCapacity(Runtime) - SaveGameLogic::PotionCount(Runtime);

		if (ButtonMask == 1 || ButtonMask == 2048)
		{
			PotionShopLogic::SetQuantity(Runtime, Panel, 0);
		}
		else if (ButtonMask == 2 || ButtonMask == 131072)
		{
			PotionShopLogic::SetQuantity(Runtime, Panel, Remaining);
		}
		else if (ButtonMask == 4 || ButtonMask == 8192)
		{
			if (Quantity > 0)
			{
				PotionShopLogic::SetQuantity(Runtime, Panel, Quantity - 1);
			}
		}
		else if (ButtonMask == 8 || ButtonMask == 32768)
		{
			if (Quantity < Remaining)
			{
				PotionShopLogic::SetQuantity(Runtime, Panel, Quantity + 1);
			}
		}

		return false;
	}

	if (EventType != 1)
	{
		return false;
	}

	if (ButtonMask == 16 || ButtonMask == 32 || ButtonMask == 16384)
	{
		GameValue Cost = Quantity * Rewards::PotionUnitPrice;

		if (SaveGameLogic::Gold(Runtime) < Cost)
		{
			MenuFlow::Notify(Runtime, Panel, GameText::PotionShopHandleInputLine1);
			return false;
		}

		SaveGameLogic::SpendGold(Runtime, Cost);
		GameValue PotionCount = SaveGameLogic::PotionCount(Runtime);
		SaveGameLogic::SetPotionCount(Runtime, PotionCount + Quantity);
	}
	else if (ButtonMask != 64)
	{
		return false;
	}

	WidgetLogic::SetVisible(Runtime, Panel, 0);
	return false;
}

void PotionShopLogic::OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	WidgetLogic::OnAttach(Runtime, Panel, ParentWidget);
	ShopLayout Layout(Runtime);
	GameValue Width = WidgetLogic::Width(Runtime, Panel);
	GameValue Height = WidgetLogic::Height(Runtime, Panel);
	GameValue Content = Layout.AddGroup(Panel, 0, 0, Width, Height);
	Runtime.Field(Panel, FieldId::PotionShopContent) = Content;
	Layout.AddBorder(Content);
	Layout.AddLabel(
		Content, GameText::ShopLayoutCreatePreviewLine1, LayoutRules::PotionLabelX, LayoutRules::PotionGoldLabelY);
	Layout.AddAmount(Content, SaveGameLogic::Gold(Runtime), LayoutRules::PotionGoldAmountY);
	Layout.AddLabel(
		Content, GameText::PotionShopOnAttachLine1, LayoutRules::PotionLabelX, LayoutRules::PotionCostLabelY);
	Runtime.Field(Panel, FieldId::PotionShopPrice) = Layout.AddAmount(Content, 0, LayoutRules::PotionCostAmountY);
	Layout.AddLabel(
		Content, GameText::PotionShopOnAttachLine2, LayoutRules::PotionLabelX, LayoutRules::PotionQuantityLabelY);
	Runtime.Field(Panel, FieldId::PotionShopQuantityLabel) =
		Layout.AddLabel(Content, {}, LayoutRules::PotionQuantityX, LayoutRules::PotionQuantityLabelY, 33);
	PotionShopLogic::SetQuantity(Runtime, Panel, 0);
	OrderedCall(PanelLogic::SetHints,
		Runtime,
		{Panel, Runtime.Intern(GameText::BackpackCreateLine1), Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
}

void PotionShopLogic::SetQuantity(Engine& Runtime, GameValue Panel, GameValue Quantity)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	Runtime.Field(Panel, FieldId::PotionShopQuantity) = Quantity;
	GameValue Remaining = SaveGameLogic::PotionCapacity(Runtime) - SaveGameLogic::PotionCount(Runtime);
	Wide Counter = GameText::LeftMarker + std::to_wstring(Quantity) + GameText::FractionDivider +
		std::to_wstring(Remaining) + GameText::RightMarker;
	OrderedCall(LabelLogic::SetText,
		Runtime,
		{Runtime.Field(Panel, FieldId::PotionShopQuantityLabel), Runtime.String(Counter)});
	GoldDisplayLogic::SetAmount(
		Runtime, Runtime.Field(Panel, FieldId::PotionShopPrice), Quantity * Rewards::PotionUnitPrice);
}

void AppraisalShopLogic::BuildAppraisalShop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::BuildShopPanel(Runtime, Self, Runtime.Intern(GameText::AppraisalShopCreateLine1));
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool AppraisalShopLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	if (EventType == 1 && PanelLogic::Phase(Runtime, Panel) == 1)
	{
		InventoryGrid Grid(Runtime, Panel);
		Grid.HandleButton(ButtonMask, Runtime.Static(Kind::AppraisalShop, Shared::AppraisalShopActions));
	}

	return false;
}

void AppraisalShopLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AppraisalShop, __FUNCTION__);

	const GameValue Actions = Runtime.Array(Kind::ArrayOfObject, 4);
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
	const GameValue ActionsRow2 = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(ActionsRow2,
		0,
		{Runtime.Intern(GameText::InventoryIdentifyLine2),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::InventoryEquipLine2),
			Runtime.Intern(GameText::BackpackInitializeLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 2) = ActionsRow2;
	const GameValue ActionsRow3 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(ActionsRow3,
		0,
		{Runtime.Intern(GameText::InventoryIdentifyLine2),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 3) = ActionsRow3;
	Runtime.Static(Kind::AppraisalShop, Shared::AppraisalShopActions) = Actions;
}

void AppraisalShopLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue ParentWidget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::OnAttach(Runtime, Self, ParentWidget);
	ShopLayout Layout(Runtime);
	Layout.CreatePreview(Self,
		FieldId::AppraisalShopGold,
		FieldId::AppraisalShopPreview,
		Kind::AppraisalPreview,
		AppraisalPreviewLogic::BuildAppraisalPreview);
}

void AppraisalShopLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Wide Choice = Runtime.ToString(SelectedLabel);

	if (Choice == GameText::InventoryIdentifyLine2)
	{
		ShopLayout Layout(Runtime);
		Layout.RefreshGold(Runtime.Field(Self, FieldId::AppraisalShopGold));
	}
}

void AppraisalShopLogic::SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::SelectCell(Runtime, Self, CellIndex);
	InventoryGrid Grid(Runtime, Self);
	Grid.RefreshPreview(Runtime.Field(Self, FieldId::AppraisalShopPreview), AppraisalPreviewLogic::ShowItem);
}

void TownChoicesLogic::Activate(Engine& Runtime, GameValue Panel, GameValue SelectedLabel)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	GameValue Dialogue = ChoiceMenuLogic::OwnerPanel(Runtime, Panel);
	Runtime.Check(Dialogue, Kind::TownDialogue);
	Wide Choice = Runtime.ToString(SelectedLabel);

	if (Choice == GameText::TownChoicesActivateLine1)
	{
		GameValue Paragraph = TownDialogueLogic::Text(Runtime, Dialogue);

		if (ParagraphLogic::Finished(Runtime, Paragraph))
		{
			GameValue Advice = Runtime.Static(Kind::TownDialogue, Shared::TownDialogueAdvice);
			GameValue Index = GameRandomLogic::NextBelow(Runtime, Runtime.Length(Advice));
			ParagraphLogic::SetText(Runtime, Paragraph, Runtime.At(Advice, Index));
		}
		else
		{
			ParagraphLogic::Reveal(Runtime, Paragraph);
		}

		return;
	}

	if (Choice == GameText::TownChoicesActivateLine2 || Choice == GameText::TownChoicesActivateLine3 ||
		Choice == GameText::TownChoicesActivateLine4)
	{
		Behavior::PanelStartClosing(Runtime, Dialogue);
		return;
	}

	GameValue Controller = TownDialogueLogic::Controller(Runtime, Dialogue);
	GameValue Child = 0;
	bool Warehouse = Choice == GameText::TownChoicesActivateLine5;

	if (Warehouse)
	{
		Behavior::PanelStartClosing(Runtime, Dialogue);
		Child = Runtime.New(Kind::Warehouse);
		WarehouseLogic::BuildWarehouse(Runtime, Child);
	}
	else if (Choice == GameText::TownChoicesActivateLine6)
	{
		Child = Runtime.New(Kind::EquipmentShop);
		EquipmentShopLogic::BuildEquipmentShop(Runtime, Child);
	}
	else if (Choice == GameText::UpgradeShopCreateLine1)
	{
		Child = Runtime.New(Kind::UpgradeShop);
		UpgradeShopLogic::BuildUpgradeShop(Runtime, Child);
	}
	else if (Choice == GameText::TownChoicesActivateLine7)
	{
		if (SaveGameLogic::PotionCount(Runtime) >= SaveGameLogic::PotionCapacity(Runtime))
		{
			Child = Runtime.New(Kind::Notification);
			NotificationLogic::ShowMessage(Runtime, Child, Runtime.Intern(GameText::TownChoicesActivateLine8));
		}
		else
		{
			Child = Runtime.New(Kind::PotionShop);
			PotionShopLogic::BuildPotionShop(Runtime, Child);
		}
	}
	else if (Choice == GameText::AppraisalShopCreateLine1)
	{
		Child = Runtime.New(Kind::AppraisalShop);
		AppraisalShopLogic::BuildAppraisalShop(Runtime, Child);
	}
	else if (Choice == GameText::TownChoicesActivateLine9)
	{
		Child = Runtime.New(Kind::GambleShop);
		GambleShopLogic::BuildGambleShop(Runtime, Child);
	}
	else
	{
		return;
	}

	Behavior::WidgetGroupAddChild(Runtime, Controller, Child);

	if (!Warehouse)
	{
		Behavior::PanelStartClosing(Runtime, Dialogue);
	}
}

void TownChoicesLogic::BuildTownChoices(Engine& Runtime,
	GameValue Self,
	GameValue TownDialogue,
	GameValue StringList,
	GameValue MenuWidth,
	GameValue MenuHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceMenuLogic::BuildChoiceMenu(Runtime, Self, TownDialogue, StringList, MenuWidth, MenuHeight);
}

bool TownChoicesLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	GameValue Owner = ChoiceMenuLogic::OwnerPanel(Runtime, Panel);

	if (PanelLogic::Phase(Runtime, Owner) != 1)
	{
		return false;
	}

	if (EventType == 1 && ButtonMask == 64)
	{
		Behavior::PanelStartClosing(Runtime, Owner);
	}

	return ChoiceMenuLogic::HandleInput(Runtime, Panel, EventType, ButtonMask);
}

void TownPanelLogic::BuildTownPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
}

void GambleShopLogic::BuildGambleShop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::BuildShopPanel(Runtime, Self, Runtime.Intern(GameText::GambleShopCreateLine1));
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool GambleShopLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	if (EventType == 1 && PanelLogic::Phase(Runtime, Panel) == 1)
	{
		InventoryGrid Grid(Runtime, Panel);
		Grid.HandleButton(ButtonMask, Runtime.Static(Kind::GambleShop, Shared::GambleShopActions));
	}

	return false;
}

void GambleShopLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GambleShop, __FUNCTION__);

	const GameValue Actions = Runtime.Array(Kind::ArrayOfObject, 3);
	const GameValue ActionsRow0 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(ActionsRow0,
		0,
		{Runtime.Intern(GameText::ItemActionsActivateLine4), Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 0) = ActionsRow0;
	const GameValue ActionsRow1 = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(ActionsRow1,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::ItemActionsActivateLine5),
			Runtime.Intern(GameText::InventoryEquipLine2),
			Runtime.Intern(GameText::BackpackInitializeLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 1) = ActionsRow1;
	const GameValue ActionsRow2 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(ActionsRow2,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 2) = ActionsRow2;
	Runtime.Static(Kind::GambleShop, Shared::GambleShopActions) = Actions;
}

void GambleShopLogic::OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	ShopPanelLogic::OnAttach(Runtime, Panel, ParentWidget);
	ShopLayout Layout(Runtime);
	Layout.CreatePreview(Panel,
		FieldId::GambleShopGold,
		FieldId::GambleShopPreview,
		Kind::TradePreview,
		TradePreviewLogic::BuildTradePreview);
	TradePreviewLogic::SetGambling(Runtime, Runtime.Field(Panel, FieldId::GambleShopPreview));
	GameValue Area = Runtime.Field(Panel, FieldId::ShopPanelStockArea);
	GameValue FirstRow = WidgetLogic::Height(Runtime, Area) - LayoutRules::ShopBagInset - 3 * LayoutRules::ShopCellSize;
	GameValue Stock = Runtime.Array(Kind::ArrayOfObject, 24);
	Runtime.Field(Panel, FieldId::GambleShopStock) = Stock;

	for (GameValue Slot = 0; Slot < Runtime.Length(Stock); ++Slot)
	{
		GameValue GambleItem = EquipmentLogic::RollGambleItem(Runtime);
		Layout.AddStockCell(Panel, Stock, Slot, GambleItem, FirstRow);
	}
}

void GambleShopLogic::OnChoice(Engine& Runtime, GameValue Panel, GameValue SourceMenu, GameValue SelectedLabel)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	Wide Choice = Runtime.ToString(SelectedLabel);

	if (Choice == GameText::ItemActionsActivateLine4)
	{
		GameValue Stock = Runtime.Field(Panel, FieldId::GambleShopStock);
		GameValue Slot = ShopPanelLogic::SelectedIndex(Runtime, Panel);
		GameValue Replacement = EquipmentLogic::RollGambleItem(Runtime);
		Behavior::ItemCellSetItem(Runtime, Runtime.At(Stock, Slot), Replacement);
	}

	if (Choice == GameText::ItemActionsActivateLine4 || Choice == GameText::ItemActionsActivateLine5)
	{
		ShopLayout Layout(Runtime);
		Layout.RefreshGold(Runtime.Field(Panel, FieldId::GambleShopGold));
	}
}

void GambleShopLogic::PositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InventoryGrid Grid(Runtime, Self);
	Grid.PositionStockCursor(StockIndex);
}

void GambleShopLogic::SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::SelectCell(Runtime, Self, CellIndex);
	InventoryGrid Grid(Runtime, Self);
	Grid.RefreshPreview(Runtime.Field(Self, FieldId::GambleShopPreview), TradePreviewLogic::ShowItem);
}

void WarehouseLogic::BuildWarehouse(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShopPanelLogic::BuildShopPanel(Runtime, Self, Runtime.Intern(GameText::TownLabelInitializeLine2));
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool WarehouseLogic::HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	if (EventType == 1 && PanelLogic::Phase(Runtime, Panel) == 1)
	{
		InventoryGrid Grid(Runtime, Panel);
		Grid.HandleButton(ButtonMask, Runtime.Static(Kind::Warehouse, Shared::WarehouseActions));
	}

	return false;
}

void WarehouseLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Warehouse, __FUNCTION__);

	const GameValue Actions = Runtime.Array(Kind::ArrayOfObject, 3);
	const GameValue ActionsRow0 = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(ActionsRow0,
		0,
		{Runtime.Intern(GameText::ItemActionsActivateLine2),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::InventoryEquipLine2),
			Runtime.Intern(GameText::BackpackInitializeLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 0) = ActionsRow0;
	const GameValue ActionsRow1 = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(ActionsRow1,
		0,
		{Runtime.Intern(GameText::ItemActionsActivateLine1),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::InventoryEquipLine2),
			Runtime.Intern(GameText::BackpackInitializeLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 1) = ActionsRow1;
	const GameValue ActionsRow2 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(ActionsRow2,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(Actions, 2) = ActionsRow2;
	Runtime.Static(Kind::Warehouse, Shared::WarehouseActions) = Actions;
}

void WarehouseLogic::OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	ShopPanelLogic::OnAttach(Runtime, Panel, ParentWidget);
	ShopLayout Layout(Runtime);
	GameValue Stock = Runtime.Array(Kind::ArrayOfObject, 48);
	Runtime.Field(Panel, FieldId::WarehouseStock) = Stock;

	for (GameValue Slot = 0; Slot < Runtime.Length(Stock); ++Slot)
	{
		GameValue WarehouseItem = SaveGameLogic::StoredItem(Runtime, Slot);
		Layout.AddStockCell(Panel, Stock, Slot, WarehouseItem, LayoutRules::WarehouseFirstRowY);
	}
}

void WarehouseLogic::PositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InventoryGrid Grid(Runtime, Self);
	Grid.PositionStockCursor(StockIndex);
}

void TownDialogueLogic::BuildTownDialogue(
	Engine& Runtime, GameValue Self, GameValue TownController, GameValue SpeakerIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TownPanelLogic::BuildTownPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::TownDialogueController) = TownController;
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	Runtime.Field(Self, FieldId::TownDialogueSpeaker) = SpeakerIndex;
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

GameValue TownDialogueLogic::Controller(Engine& Runtime, GameValue Panel)
{
	Frame Scope(Runtime, Kind::TownDialogue, __FUNCTION__);

	return Runtime.Field(Panel, FieldId::TownDialogueController);
}

void TownDialogueLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TownDialogue, __FUNCTION__);

	const GameValue Names = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(Names,
		0,
		{Runtime.Intern(GameText::TownDialogueInitializeLine1),
			Runtime.Intern(GameText::TownDialogueInitializeLine2),
			Runtime.Intern(GameText::TownDialogueInitializeLine3),
			Runtime.Intern(GameText::TownDialogueInitializeLine4),
			Runtime.Intern(GameText::TownDialogueInitializeLine5)});
	Runtime.Static(Kind::TownDialogue, Shared::TownDialogueNames) = Names;
	const GameValue Choices = Runtime.Array(Kind::ArrayOfObject, 5);
	const GameValue ChoicesRow0 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(ChoicesRow0,
		0,
		{Runtime.Intern(GameText::TownChoicesActivateLine1), Runtime.Intern(GameText::TownChoicesActivateLine2)});
	Runtime.At(Choices, 0) = ChoicesRow0;
	const GameValue ChoicesRow1 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(ChoicesRow1,
		0,
		{Runtime.Intern(GameText::TownChoicesActivateLine5), Runtime.Intern(GameText::TownChoicesActivateLine2)});
	Runtime.At(Choices, 1) = ChoicesRow1;
	const GameValue ChoicesRow2 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(ChoicesRow2,
		0,
		{Runtime.Intern(GameText::TownChoicesActivateLine6),
			Runtime.Intern(GameText::UpgradeShopCreateLine1),
			Runtime.Intern(GameText::TownChoicesActivateLine2)});
	Runtime.At(Choices, 2) = ChoicesRow2;
	const GameValue ChoicesRow3 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(ChoicesRow3,
		0,
		{Runtime.Intern(GameText::TownChoicesActivateLine7),
			Runtime.Intern(GameText::AppraisalShopCreateLine1),
			Runtime.Intern(GameText::TownChoicesActivateLine2)});
	Runtime.At(Choices, 3) = ChoicesRow3;
	const GameValue ChoicesRow4 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(ChoicesRow4,
		0,
		{Runtime.Intern(GameText::TownChoicesActivateLine9), Runtime.Intern(GameText::TownChoicesActivateLine2)});
	Runtime.At(Choices, 4) = ChoicesRow4;
	Runtime.Static(Kind::TownDialogue, Shared::TownDialogueChoices) = Choices;
	const GameValue Greetings = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(Greetings,
		0,
		{Runtime.Intern(GameText::TownDialogueInitializeLine6),
			Runtime.Intern(GameText::TownDialogueInitializeLine7),
			Runtime.Intern(GameText::TownDialogueInitializeLine8),
			Runtime.Intern(GameText::TownDialogueInitializeLine9),
			Runtime.Intern(GameText::TownDialogueInitializeLine10)});
	Runtime.Static(Kind::TownDialogue, Shared::TownDialogueGreetings) = Greetings;
	const GameValue Advice = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.Fill(Advice,
		0,
		{Runtime.Intern(GameText::TownDialogueInitializeLine11),
			Runtime.Intern(GameText::TownDialogueInitializeLine12),
			Runtime.Intern(GameText::TownDialogueInitializeLine13),
			Runtime.Intern(GameText::TownDialogueInitializeLine14),
			Runtime.Intern(GameText::TownDialogueInitializeLine15),
			Runtime.Intern(GameText::TownDialogueInitializeLine16)});
	Runtime.Static(Kind::TownDialogue, Shared::TownDialogueAdvice) = Advice;
}

void TownDialogueLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue Choices = Runtime.Static(Kind::TownDialogue, Shared::TownDialogueChoices);
	const GameValue AdjustedChoices = IntMath::Add(
		IntMath::Multiply(Runtime.Length(Runtime.At(Choices, Runtime.Field(Self, FieldId::TownDialogueSpeaker))), 22),
		16);
	const GameValue MessageBox3 = Runtime.New(Kind::WidgetGroup);
	const GameValue Height = WidgetLogic::Height(Runtime, Self);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		MessageBox3,
		0,
		Height,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::TownDialogueOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::TownDialogueMessageBox) = MessageBox3;
	Behavior::WidgetGroupAddChild(Runtime, Self, MessageBox3);
	const GameValue Options2 = Runtime.New(Kind::WidgetGroup);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	const GameValue Height2 = WidgetLogic::Height(Runtime, Self);
	const GameValue AdjustedHeight = IntMath::Subtract(
		IntMath::Subtract(Height2, WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox))),
		AdjustedChoices);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		Options2,
		Width,
		AdjustedHeight,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::TownDialogueOnAttachWidthInset),
		AdjustedChoices);
	Runtime.Field(Self, FieldId::TownDialogueOptions) = Options2;
	Behavior::WidgetGroupAddChild(Runtime, Self, Options2);
	const GameValue PortraitBox4 = Runtime.New(Kind::WidgetGroup);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions));
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		PortraitBox4,
		LayoutRules::TownDialogueOnAttachGroupBoundsOriginX,
		ScreenY,
		LayoutRules::TownDialogueOnAttachGroupBoundsInitialWidth,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)));
	Runtime.Field(Self, FieldId::TownDialoguePortraitBox) = PortraitBox4;
	Behavior::WidgetGroupAddChild(Runtime, Self, PortraitBox4);
	const GameValue MessageBox = Runtime.Field(Self, FieldId::TownDialogueMessageBox);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width2 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		0,
		0,
		Width2,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox)));
	Behavior::WidgetGroupAddChild(Runtime, MessageBox, PanelBorder);
	const GameValue MessageBox2 = Runtime.Field(Self, FieldId::TownDialogueMessageBox);
	const GameValue Paragraph = Runtime.New(Kind::Paragraph);
	const GameValue Greetings = Runtime.Static(Kind::TownDialogue, Shared::TownDialogueGreetings);
	const GameValue Greeting = Runtime.At(Greetings, Runtime.Field(Self, FieldId::TownDialogueSpeaker));
	const GameValue TextWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox)),
			LayoutRules::TownDialogueOnAttachWidthInsetStep2);
	ParagraphLogic::WrapParagraphToBounds(Runtime,
		Paragraph,
		Greeting,
		TextWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox)),
			LayoutRules::TownDialogueOnAttachHeightInset));
	Runtime.Field(Self, FieldId::TownDialogueText) = Paragraph;
	Behavior::WidgetGroupAddChild(Runtime, MessageBox2, Paragraph);
	const GameValue Options = Runtime.Field(Self, FieldId::TownDialogueOptions);
	const GameValue TownChoices = Runtime.New(Kind::TownChoices);
	const GameValue Choices2 = Runtime.Static(Kind::TownDialogue, Shared::TownDialogueChoices);
	const GameValue Choice = Runtime.At(Choices2, Runtime.Field(Self, FieldId::TownDialogueSpeaker));
	const GameValue Width3 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions));
	TownChoicesLogic::BuildTownChoices(Runtime,
		TownChoices,
		Self,
		Choice,
		Width3,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)));
	Behavior::WidgetGroupAddChild(Runtime, Options, TownChoices);
	const GameValue PortraitBox = Runtime.Field(Self, FieldId::TownDialoguePortraitBox);
	const GameValue PanelBorder2 = Runtime.New(Kind::PanelBorder);
	const GameValue TextHeight =
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)),
			LayoutRules::TownDialogueOnAttachHeightInsetStep2);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder2,
		0,
		TextHeight,
		WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)),
		LayoutRules::TownDialogueOnAttachPanelBorderPanelHeight);
	Behavior::WidgetGroupAddChild(Runtime, PortraitBox, PanelBorder2);
	const GameValue PortraitBox2 = Runtime.Field(Self, FieldId::TownDialoguePortraitBox);
	const GameValue Label = Runtime.New(Kind::Label);
	const GameValue Names = Runtime.Static(Kind::TownDialogue, Shared::TownDialogueNames);
	const GameValue Name = Runtime.At(Names, Runtime.Field(Self, FieldId::TownDialogueSpeaker));
	const GameValue NameCenterX =
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)), 1);
	LabelLogic::InitializeLabelState(Runtime,
		Label,
		Name,
		NameCenterX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)),
			LayoutRules::TownDialogueOnAttachHeightInset),
		3,
		Palette::Copper,
		Palette::Parchment,
		1);
	Behavior::WidgetGroupAddChild(Runtime, PortraitBox2, Label);
	const GameValue Picture = Runtime.New(Kind::Picture);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameResource::NpcPrefix));
	const GameValue Builder2 = Runtime.AppendNumber(Builder, Runtime.Field(Self, FieldId::TownDialogueSpeaker));
	PictureLogic::BindBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(
			Runtime, Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameResource::ImageExtension)))));
	Runtime.Field(Self, FieldId::TownDialoguePortrait) = Picture;
	const GameValue Portrait = Runtime.Field(Self, FieldId::TownDialoguePortrait);
	const GameValue PortraitCenterX =
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)), 1);
	WidgetLogic::MoveTo(Runtime,
		Portrait,
		PortraitCenterX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)),
			LayoutRules::TownDialogueOnAttachHeightInsetStep2));
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortrait), 33);
	const GameValue PortraitBox3 = Runtime.Field(Self, FieldId::TownDialoguePortraitBox);
	Behavior::WidgetGroupAddChild(Runtime, PortraitBox3, Runtime.Field(Self, FieldId::TownDialoguePortrait));
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::TownDialogueText),
		LayoutRules::TownDialogueOnAttachMoveToTargetX,
		LayoutRules::TownDialogueOnAttachMoveToTargetY);
	ParagraphLogic::AdvanceText(Runtime, Runtime.Field(Self, FieldId::TownDialogueText));
	const GameValue Height3 = WidgetLogic::Height(Runtime, Self);
	Runtime.Field(Self, FieldId::TownDialogueMessageTop) =
		IntMath::Subtract(Height3, WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox)));
	const GameValue Width4 = WidgetLogic::Width(Runtime, Self);
	Runtime.Field(Self, FieldId::TownDialogueOptionsLeft) =
		IntMath::Subtract(Width4, WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)));
}

GameValue TownDialogueLogic::Text(Engine& Runtime, GameValue Panel)
{
	Frame Scope(Runtime, Kind::TownDialogue, __FUNCTION__);

	return Runtime.Field(Panel, FieldId::TownDialogueText);
}

void TownDialogueLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(PanelLogic::Phase(Runtime, Self)))
	{
		case 0:
		{
			GameValue AnimationFinished = 1;
			const GameValue ScreenY =
				Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox));

			if (ScreenY > Runtime.Field(Self, FieldId::TownDialogueMessageTop))
			{
				const GameValue MessageHalfHeight = IntMath::ShiftRight(
					WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox)), 2);
				const GameValue MessageBox = Runtime.Field(Self, FieldId::TownDialogueMessageBox);
				const GameValue ScreenX =
					Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox));
				WidgetLogic::MoveTo(Runtime,
					MessageBox,
					ScreenX,
					IntMath::Subtract(
						Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox)),
						MessageHalfHeight));
				AnimationFinished = 0;
			}

			const GameValue WidgetScreenX2 =
				Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions));

			if (WidgetScreenX2 > Runtime.Field(Self, FieldId::TownDialogueOptionsLeft))
			{
				const GameValue OptionQuarterWidth = IntMath::ShiftRight(
					WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)), 2);
				const GameValue Options = Runtime.Field(Self, FieldId::TownDialogueOptions);
				const GameValue AdjustedScaledValue = IntMath::Subtract(
					Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)),
					OptionQuarterWidth);
				WidgetLogic::MoveTo(Runtime,
					Options,
					AdjustedScaledValue,
					Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)));
				AnimationFinished = 0;
			}

			if (Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)) < 0)
			{
				const GameValue PortraitHalfWidth = IntMath::ShiftRight(
					WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)), 2);
				const GameValue PortraitBox = Runtime.Field(Self, FieldId::TownDialoguePortraitBox);
				const GameValue AdjustedScaledValue = IntMath::Add(
					Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)),
					PortraitHalfWidth);
				WidgetLogic::MoveTo(Runtime,
					PortraitBox,
					AdjustedScaledValue,
					Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)));
				AnimationFinished = 0;
			}

			if (AnimationFinished == 0)
			{
				return;
			}

			PanelLogic::Activate(Runtime, Self, 1);
			return;
		}
		case 2:
		{
			GameValue AnimationFinished = 1;
			const GameValue ScreenY =
				Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox));

			if (ScreenY < WidgetLogic::Height(Runtime, Self))
			{
				const GameValue MessageHalfHeight = IntMath::ShiftRight(
					WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox)), 2);
				const GameValue MessageBox = Runtime.Field(Self, FieldId::TownDialogueMessageBox);
				const GameValue ScreenX =
					Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox));
				const GameValue Height = WidgetLogic::Height(Runtime, Self);
				WidgetLogic::MoveTo(Runtime,
					MessageBox,
					ScreenX,
					std::min<GameValue>(Height,
						IntMath::Add(
							Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialogueMessageBox)),
							MessageHalfHeight)));
				AnimationFinished = 0;
			}

			const GameValue WidgetScreenX2 =
				Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions));

			if (WidgetScreenX2 < WidgetLogic::Width(Runtime, Self))
			{
				const GameValue OptionQuarterWidth = IntMath::ShiftRight(
					WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)), 2);
				const GameValue Options = Runtime.Field(Self, FieldId::TownDialogueOptions);
				const GameValue Width = WidgetLogic::Width(Runtime, Self);
				const GameValue SmallerDimension = std::min<GameValue>(Width,
					IntMath::Add(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)),
						OptionQuarterWidth));
				WidgetLogic::MoveTo(Runtime,
					Options,
					SmallerDimension,
					Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialogueOptions)));
				AnimationFinished = 0;
			}

			if (Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)) > -100)
			{
				const GameValue PortraitHalfWidth = IntMath::ShiftRight(
					WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)), 2);
				const GameValue PortraitBox = Runtime.Field(Self, FieldId::TownDialoguePortraitBox);
				const GameValue AdjustedScaledValue = IntMath::Subtract(
					Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)),
					PortraitHalfWidth);
				WidgetLogic::MoveTo(Runtime,
					PortraitBox,
					AdjustedScaledValue,
					Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::TownDialoguePortraitBox)));
				AnimationFinished = 0;
			}

			if (AnimationFinished == 0)
			{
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

void TownViewLogic::BuildTownView(
	Engine& Runtime, GameValue Panel, GameValue TownController, GameValue Width, GameValue Height)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Panel);
	WidgetLogic::ResizeTo(Runtime, Panel, Width, Height);
	Runtime.Field(Panel, FieldId::TownViewController) = TownController;
	GameValue TownBitmap =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetTownBackgroundPng));
	Runtime.Field(Panel, FieldId::TownViewBackground) = TownBitmap;
	GameValue Bounds = Runtime.New(Kind::ViewCoordinates);
	OrderedCall(ViewCoordinatesLogic::InitializeViewCoordinatesState,
		Runtime,
		{Bounds, Runtime.BitmapWidth(TownBitmap), Runtime.BitmapHeight(TownBitmap)});

	GameValue Fountain = Runtime.New(Kind::AnimatedSprite);
	GameValue Clip = AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetMAPChengzhen09Xma));
	AnimatedSpriteLogic::BindAnimationClip(Runtime, Fountain, Clip);
	Runtime.Field(Panel, FieldId::TownViewFountain) = Fountain;
	WidgetLogic::MoveTo(
		Runtime, Fountain, LayoutRules::TownViewBuildMoveToTargetX, LayoutRules::TownViewBuildMoveToTargetY);
	Behavior::WidgetGroupAddChild(Runtime, Panel, Fountain);

	GameValue Cursor = Runtime.New(Kind::TownMap);
	TownMapLogic::PrepareTownMap(Runtime, Cursor, Panel, Width / 2, Height / 2);
	Runtime.Field(Panel, FieldId::TownViewCursor) = Cursor;
	Behavior::WidgetGroupAddChild(Runtime, Panel, Cursor);
	GameValue Points = Runtime.Static(Kind::TownView, Shared::TownViewCoordinates);
	GameValue Labels = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Points));
	Runtime.Field(Panel, FieldId::TownViewLabels) = Labels;

	for (GameValue Location = 0; Location < Runtime.Length(Points); ++Location)
	{
		GameValue Point = Runtime.At(Points, Location);
		GameValue Label = Runtime.New(Kind::TownLabel);
		OrderedCall(TownLabelLogic::BuildTownLabel,
			Runtime,
			{Label, Panel, Location, Runtime.At(Point, 0), Runtime.At(Point, 1)});
		Runtime.At(Labels, Location) = Label;
		Behavior::WidgetGroupAddChild(Runtime, Panel, Label);
	}

	for (int Index = 0; Index < 4; ++Index)
	{
		GameValue Particle = Runtime.New(Kind::TownParticle);
		TownParticleLogic::BuildTownParticle(Runtime, Particle);
		Behavior::WidgetGroupAddChild(Runtime, Panel, Particle);
	}

	for (int Index = 0; Index < 2; ++Index)
	{
		GameValue Cloud = Runtime.New(Kind::TownCloud);
		TownCloudLogic::BuildTownCloud(Runtime, Cloud);
		Behavior::WidgetGroupAddChild(Runtime, Panel, Cloud);
	}

	GameValue Target = TargetCoordinates(Runtime);
	OrderedCall(WidgetLogic::MoveTo, Runtime, {Cursor, Runtime.At(Target, 0), Runtime.At(Target, 1)});
}

GameValue TownViewLogic::ChapterTargets(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TownView, __FUNCTION__);

	return Runtime.Static(Kind::TownView, Shared::TownViewChapterTargets);
}

GameValue TownViewLogic::Controller(Engine& Runtime, GameValue TownView)
{
	Frame Scope(Runtime, Kind::TownView, __FUNCTION__);

	return Runtime.Field(TownView, FieldId::TownViewController);
}

GameValue TownViewLogic::Coordinates(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TownView, __FUNCTION__);

	return Runtime.Static(Kind::TownView, Shared::TownViewCoordinates);
}

void TownViewLogic::DrawContent(Engine& Runtime, GameValue Panel, GameValue Context)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	GameValue X = Behavior::WidgetScreenX(Runtime, Panel);
	GameValue Y = Behavior::WidgetScreenY(Runtime, Panel);
	DrawingContextLogic::DrawImage(Runtime, Context, Runtime.Field(Panel, FieldId::TownViewBackground), X, Y, 20);
	GameValue Target = TargetCoordinates(Runtime);
	OrderedCall(StatPainterLogic::DrawContent, Runtime, {Context, Runtime.At(Target, 0), Runtime.At(Target, 1)});

	GameValue Assets = MenuAssetsLogic::Instance(Runtime);
	GameValue Loop = GameLoopLogic::Instance(Runtime);
	GameValue Width = GameLoopLogic::ScreenWidth(Runtime, Loop);
	GameValue Height = GameLoopLogic::ScreenHeight(Runtime, Loop);
	DrawingContextLogic::DrawImage(Runtime, Context, Runtime.Field(Assets, FieldId::MenuAssetsMainLeft), 0, Height, 36);
	DrawingContextLogic::DrawImage(
		Runtime, Context, Runtime.Field(Assets, FieldId::MenuAssetsMainRight), Width, Height, 40);
}

void TownViewLogic::FlashLocation(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Index < 0)
	{
		return;
	}

	const GameValue CursorFlash = Runtime.New(Kind::CursorFlash);
	const GameValue CursorLeft =
		IntMath::Subtract(Runtime.At(Runtime.At(Runtime.Static(Kind::TownView, Shared::TownViewCoordinates), Index), 0),
			LayoutRules::TownCursorRadius);
	CursorFlashLogic::SetCursorBounds(Runtime,
		CursorFlash,
		CursorLeft,
		IntMath::Subtract(Runtime.At(Runtime.At(Runtime.Static(Kind::TownView, Shared::TownViewCoordinates), Index), 1),
			LayoutRules::TownCursorRadius),
		2 * LayoutRules::TownCursorRadius,
		2 * LayoutRules::TownCursorRadius);
	Behavior::WidgetGroupAddChild(Runtime, Self, CursorFlash);
}

void TownViewLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TownView, __FUNCTION__);
	const GameValue Points = Runtime.Array(Kind::ArrayOfObject, std::size(GameTables::TownServiceCenters));
	Runtime.FillRows(Points, 0, Kind::ArrayOfInt, GameTables::TownServiceCenters);
	Runtime.Static(Kind::TownView, Shared::TownViewCoordinates) = Points;
	Runtime.Static(Kind::TownView, Shared::TownViewChapterTargets) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::TownChapterTargets);
}

GameValue TownViewLogic::Labels(Engine& Runtime, GameValue TownView)
{
	Frame Scope(Runtime, Kind::TownView, __FUNCTION__);

	return Runtime.Field(TownView, FieldId::TownViewLabels);
}

void TownViewLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	Runtime.Field(Self, FieldId::TownViewBackground) = 0;
	Runtime.Field(Self, FieldId::TownViewCursor) = 0;
	Runtime.Field(Self, FieldId::TownViewLabels) = 0;
	AnimationClipLogic::ReleaseSheets(
		Runtime, AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::TownViewFountain)));
	Runtime.Field(Self, FieldId::TownViewFountain) = 0;
}

void TownViewLogic::ShowGuide(Engine& Runtime, GameValue Self, GameValue GuideStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(GuideStep))
	{
		case 0:
		{
			const GameValue ChapterDialogue = Runtime.New(Kind::ChapterDialogue);
			ChapterDialogueLogic::BuildChapterDialogue(Runtime, ChapterDialogue, Self, 0);
			Behavior::WidgetGroupAddChild(Runtime, Self, ChapterDialogue);
			return;
		}
		case 1:
		{
			const GameValue ChapterDialogue = Runtime.New(Kind::ChapterDialogue);
			ChapterDialogueLogic::BuildChapterDialogue(Runtime, ChapterDialogue, Self, 7);
			Behavior::WidgetGroupAddChild(Runtime, Self, ChapterDialogue);
			return;
		}
		case 2:
		{
			const GameValue ChapterDialogue = Runtime.New(Kind::ChapterDialogue);
			ChapterDialogueLogic::BuildChapterDialogue(Runtime, ChapterDialogue, Self, 13);
			Behavior::WidgetGroupAddChild(Runtime, Self, ChapterDialogue);
			return;
		}
		case 3:
		{
			const GameValue ChapterDialogue = Runtime.New(Kind::ChapterDialogue);
			ChapterDialogueLogic::BuildChapterDialogue(Runtime, ChapterDialogue, Self, 14);
			Behavior::WidgetGroupAddChild(Runtime, Self, ChapterDialogue);
			return;
		}
		case 8:
		{
			const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
			const GameValue GameMenu = Runtime.New(Kind::GameMenu);
			GameMenuLogic::OpenMenuAtTab(Runtime, GameMenu, 0, 1);
			Behavior::WidgetGroupAddChild(Runtime, ParentScene, GameMenu);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue TownViewLogic::TargetCoordinates(Engine& Runtime)
{
	// The first four visits direct the player to a particular service before chapter routing takes over.

	GameValue Visit = SaveGameLogic::TownProgress(Runtime);
	GameValue Location = 0;

	if (Visit >= 0 && Visit < GameValue(std::size(GameTables::TownFirstVisits)))
	{
		Location = GameTables::TownFirstVisits[Visit];
	}
	else
	{
		GameValue Progress = SaveGameLogic::ReadProgress(Runtime);
		GameValue Chapter = ProgressDataLogic::Chapter(Runtime, Progress);
		Location = Runtime.At(Runtime.Static(Kind::TownView, Shared::TownViewChapterTargets), Chapter);
	}

	return Runtime.At(Runtime.Static(Kind::TownView, Shared::TownViewCoordinates), Location);
}

void TownParticleLogic::BuildTownParticle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, Self, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetMAPChengzhen10Xma)));
	const GameValue ParticleX = GameRandomLogic::NextInRange(
		Runtime, RandomRanges::TownParticleBuildMinimum, RandomRanges::TownParticleBuildMaximum);
	WidgetLogic::MoveTo(Runtime,
		Self,
		ParticleX,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::TownParticleBuildMinimumStep2, RandomRanges::TownParticleBuildMaximumStep2));
	Runtime.Field(Self, FieldId::TownParticleSpeed) = GameRandomLogic::NextInRange(
		Runtime, RandomRanges::TownParticleBuildSpeedMinimum, RandomRanges::TownParticleBuildSpeedMaximum);
}

void TownParticleLogic::Tick(Engine& Runtime, GameValue Panel)
{
	GameValue* Live[] = {&Panel};
	Frame Scope(Runtime, Panel, __FUNCTION__, Live);

	AnimatedSpriteLogic::Tick(Runtime, Panel);

	if (Behavior::WidgetScreenX(Runtime, Panel) <= -10 || Behavior::WidgetScreenY(Runtime, Panel) <= -10)
	{
		GameValue X = GameRandomLogic::NextInRange(
			Runtime, RandomRanges::TownParticleTickXMinimum, RandomRanges::TownParticleTickXMaximum);
		GameValue Y = GameRandomLogic::NextInRange(
			Runtime, RandomRanges::TownParticleTickYMinimum, RandomRanges::TownParticleTickYMaximum);
		WidgetLogic::MoveTo(Runtime, Panel, X, Y);
		Runtime.Field(Panel, FieldId::TownParticleSpeed) = GameRandomLogic::NextInRange(
			Runtime, RandomRanges::TownParticleTickSpeedMinimum, RandomRanges::TownParticleTickSpeedMaximum);
	}
	else
	{
		GameValue Speed = Runtime.Field(Panel, FieldId::TownParticleSpeed);
		WidgetLogic::MoveBy(Runtime, Panel, -Speed, -Speed);
	}
}

void TownCloudLogic::BuildTownCloud(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	const GameValue CloudX =
		GameRandomLogic::NextInRange(Runtime, RandomRanges::TownCloudBuildMinimum, RandomRanges::TownCloudBuildMaximum);
	WidgetLogic::MoveTo(Runtime,
		Self,
		CloudX,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::TownCloudBuildMinimumStep2, RandomRanges::TownCloudBuildMaximumStep2));
	Runtime.Field(Self, FieldId::TownCloudSpeed) = GameRandomLogic::NextInRange(
		Runtime, RandomRanges::TownCloudBuildSpeedMinimum, RandomRanges::TownCloudBuildSpeedMaximum);
	Runtime.Field(Self, FieldId::TownCloudImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetMAPChengzhen11Png));
}

void TownCloudLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CloudBitmap = Runtime.Field(Self, FieldId::TownCloudImage);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, Behavior::WidgetScreenY(Runtime, Self), CloudBitmap);
	DrawingContextLogic::DrawImage(Runtime, Context, CloudBitmap, ScreenX, Behavior::WidgetScreenY(Runtime, Self), 20);
}

void TownCloudLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetScreenX(Runtime, Self) <= -80)
	{
		const GameValue RespawnX = GameRandomLogic::NextInRange(
			Runtime, RandomRanges::TownCloudTickMinimum, RandomRanges::TownCloudTickMaximum);
		WidgetLogic::MoveTo(Runtime,
			Self,
			RespawnX,
			GameRandomLogic::NextInRange(
				Runtime, RandomRanges::TownCloudTickMinimumStep2, RandomRanges::TownCloudTickMaximumStep2));
		Runtime.Field(Self, FieldId::TownCloudSpeed) = GameRandomLogic::NextInRange(
			Runtime, RandomRanges::TownCloudTickSpeedMinimum, RandomRanges::TownCloudTickSpeedMaximum);
		return;
	}

	WidgetLogic::MoveBy(Runtime, Self, IntMath::Subtract(0, Runtime.Field(Self, FieldId::TownCloudSpeed)), 0);
}
