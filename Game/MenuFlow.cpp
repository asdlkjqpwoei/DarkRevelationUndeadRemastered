#include "Behavior.h"
#include "MenuFlow.h"
#include "IntegerMath.h"

void MenuFlow::Attach(Engine& Runtime, GameValue Owner, GameValue Child)
{
	GameValue Scene = Behavior::WidgetParentScene(Runtime, Owner);
	Behavior::WidgetGroupAddChild(Runtime, Scene, Child);
}

void MenuFlow::ChangeScene(Engine& Runtime, GameValue Owner, Kind::Index SceneType, ViewInitializer InitializeView)
{
	GameValue Transition = Runtime.New(Kind::SceneTransition);
	GameValue Scene = Runtime.New(SceneType);

	if (SceneType == Kind::BattleScene)
	{
		// A save from the tutorial stores the character, but has no intra-level position.
		BattleSceneLogic::BeginStageBattle(Runtime, Scene, -1, 0);
	}
	else
	{
		InitializeView(Runtime, Scene);
	}

	SceneTransitionLogic::PrepareSceneTransition(Runtime, Transition, Scene);
	Attach(Runtime, Owner, Transition);
}

void MenuFlow::CycleHero(Engine& Runtime, GameValue Selection, int Step)
{
	GameValue Portraits = Runtime.Field(Selection, FieldId::HeroSelectPortraits);

	for (int Index = 0; Index < 3; ++Index)
	{
		GameValue Portrait = Runtime.At(Portraits, Index);
		GameValue Position = HeroPortraitLogic::Position(Runtime, Portrait);
		GameValue Destination = HeroPortraitLogic::Destination(Runtime, Portrait);

		if (Position != Destination)
		{
			return;
		}
	}

	GameValue Slot = (Runtime.Field(Selection, FieldId::HeroSelectSlot) + Step + 3) % 3;
	Runtime.Field(Selection, FieldId::HeroSelectSlot) = Slot;
	SaveGameLogic::SelectSlot(Runtime, Slot);

	for (int Index = 0; Index < 3; ++Index)
	{
		GameValue Portrait = Runtime.At(Portraits, Index);
		GameValue Destination =
			HeroPortraitLogic::Destination(Runtime, Portrait) - LayoutRules::HeroSelectOnAttachSlotSpacing * Step;
		HeroPortraitLogic::SetDestination(Runtime, Portrait, Destination);
	}

	GameValue Path =
		Runtime.String(GameResource::HeroPortraitPrefix + std::to_wstring(Slot) + GameResource::PngExtension);
	GameValue PortraitBitmap = AssetLoaderLogic::LoadImageResource(Runtime, Path);
	PictureLogic::SetImage(Runtime, Runtime.Field(Selection, FieldId::HeroSelectPortrait), PortraitBitmap);
	GameValue Hero = SaveGameLogic::HeroStatsAt(Runtime, Slot);
	GameValue Stats = Runtime.Field(Selection, FieldId::HeroSelectStats);
	AttributeBarLogic::SetHero(Runtime, Stats, Hero);
	GameValue Data = Runtime.At(Runtime.Static(Kind::GameData, Shared::HeroClasses), Slot);
	GameValue Name = Runtime.Field(Data, FieldId::HeroName);
	GameValue Description = Runtime.Field(Data, FieldId::HeroDescription);
	GameValue Level = HeroStatsLogic::Level(Runtime, Hero);
	Wide Caption = GameText::UpperLevelPrefix + std::to_wstring(Level) + GameText::Space +
		Runtime.ToString(Runtime.Field(Data, FieldId::HeroClassName));
	LabelLogic::SetText(Runtime, Runtime.Field(Selection, FieldId::HeroSelectName), Name);
	OrderedCall(
		LabelLogic::SetText, Runtime, {Runtime.Field(Selection, FieldId::HeroSelectLevel), Runtime.String(Caption)});
	ParagraphLogic::SetText(Runtime, Runtime.Field(Selection, FieldId::HeroSelectDescription), Description);
}

void MenuFlow::Notify(Engine& Runtime, GameValue Owner, const Wide& Message)
{
	GameValue Popup = Runtime.New(Kind::Notification);
	NotificationLogic::ShowMessage(Runtime, Popup, Runtime.String(Message));
	Attach(Runtime, Owner, Popup);
}

void MenuFlow::Open(Engine& Runtime, GameValue Owner, Kind::Index Type, ViewInitializer InitializeView)
{
	GameValue Panel = Runtime.New(Type);
	InitializeView(Runtime, Panel);
	Attach(Runtime, Owner, Panel);
}

void MenuFlow::ShowChoices(Engine& Runtime, GameValue Owner, GameValue List)
{
	WidgetLogic::SetVisible(Runtime, List, 1);
	WidgetLogic::SetDrawEnabled(Runtime, List, 1);
	Behavior::WidgetSetEnabled(Runtime, List, 1);
	Attach(Runtime, Owner, List);
}

void Inventory::Equip(Engine& Runtime, GameValue Owner, GameValue Item)
{
	GameValue Hero = SaveGameLogic::CurrentHero(Runtime);
	GameValue Class = HeroStatsLogic::HeroClass(Runtime, Hero);
	GameValue Level = EquipmentLogic::RequiredLevel(Runtime, Item);

	if (Class != EquipmentLogic::RequiredClass(Runtime, Item))
	{
		GameValue Classes = Runtime.Static(Kind::GameData, Shared::HeroClasses);
		GameValue Name = Runtime.Field(Runtime.At(Classes, Class), FieldId::HeroClassName);
		MenuFlow::Notify(
			Runtime, Owner, Runtime.ToString(Name) + GameText::InventoryEquipLine1 + ItemName(Runtime, Item));
		return;
	}

	if (Level > HeroStatsLogic::Level(Runtime, Hero))
	{
		MenuFlow::Notify(Runtime,
			Owner,
			GameText::InventoryEquipLine2 + ItemName(Runtime, Item) + GameText::InventoryEquipLine3 +
				std::to_wstring(Level) + GameText::InventoryEquipLine4);
		return;
	}

	GameValue Comparison = Runtime.New(Kind::EquipmentChange);
	EquipmentChangeLogic::BuildEquipmentChange(Runtime, Comparison, Item);
	MenuFlow::Attach(Runtime, Owner, Comparison);
}

void Inventory::Identify(Engine& Runtime, GameValue Owner, GameValue Item)
{
	GameValue Cost = EquipmentLogic::IdentifyCost(Runtime, Item);

	if (!CanAfford(Runtime, Owner, Cost))
	{
		return;
	}

	if (EquipmentLogic::IsIdentified(Runtime, Item))
	{
		MenuFlow::Notify(Runtime, Owner, GameText::InventoryIdentifyLine1);
		return;
	}

	EquipmentLogic::Identify(Runtime, Item);
	MenuFlow::Notify(
		Runtime, Owner, GameText::InventoryIdentifyLine2 + ItemName(Runtime, Item) + GameText::InventoryIdentifyLine3);
	SaveGameLogic::SpendGold(Runtime, Cost);

	if (SaveGameLogic::IsEquipped(Runtime, Item))
	{
		HeroStatsLogic::Recalculate(Runtime, SaveGameLogic::CurrentHero(Runtime));
	}

	SaveGameLogic::SaveHeroes(Runtime);
}

void Inventory::Purchase(Engine& Runtime, GameValue Owner, GameValue Item, bool Gamble)
{
	GameValue Cost =
		IntMath::Multiply(EquipmentLogic::BuyPrice(Runtime, Item), Gamble ? Rewards::GamblePriceMultiplier : 1);

	if (!CanAfford(Runtime, Owner, Cost))
	{
		return;
	}

	if (!SaveGameLogic::AddToBag(Runtime, Item))
	{
		MenuFlow::Notify(Runtime, Owner, GameText::InventoryPurchaseLine1);
		return;
	}

	MenuFlow::Notify(Runtime, Owner, GameText::InventoryPurchaseLine2 + ItemName(Runtime, Item));
	SaveGameLogic::SpendGold(Runtime, Cost);

	if (Gamble)
	{
		SaveGameLogic::SaveHeroes(Runtime);
	}
}

void Inventory::SwapEquipment(Engine& Runtime, GameValue Item)
{
	// Both cells are referenced by other widgets. Swap their contents without replacing either object.
	GameValue Incoming = Runtime.New(Kind::Equipment);
	EquipmentLogic::CopyEquipmentInstance(Runtime, Incoming, Item);
	GameValue Slot = EquipmentLogic::EquipmentSlot(Runtime, Item);
	GameValue Equipped = SaveGameLogic::EquippedItem(Runtime, Slot);
	EquipmentLogic::CopyFrom(Runtime, Item, Equipped);
	EquipmentLogic::CopyFrom(Runtime, Equipped, Incoming);
	HeroStatsLogic::Recalculate(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

void Inventory::Upgrade(Engine& Runtime, GameValue Owner, GameValue Item)
{
	GameValue Costs = Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeSteps);
	GameValue Rank = EquipmentLogic::Rank(Runtime, Item);

	if (Rank >= Runtime.Length(Costs) - 1)
	{
		MenuFlow::Notify(Runtime, Owner, GameText::InventoryUpgradeLine1);
		return;
	}

	GameValue Cost = EquipmentLogic::UpgradeCost(Runtime, Item);

	if (!CanAfford(Runtime, Owner, Cost))
	{
		return;
	}

	SaveGameLogic::SpendGold(Runtime, Cost);
	GameValue Roll = GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints);
	bool Success = Roll < EquipmentLogic::UpgradeChance(Runtime, Item);
	MenuFlow::Notify(Runtime,
		Owner,
		GameText::InventoryUpgradeLine2 + ItemName(Runtime, Item) +
			(Success ? GameText::InventoryUpgradeLine3 : GameText::InventoryUpgradeLine4));
	(Success ? EquipmentLogic::Upgrade : EquipmentLogic::Downgrade)(Runtime, Item);
	SaveGameLogic::SaveHeroes(Runtime);
}

bool Inventory::CanAfford(Engine& Runtime, GameValue Owner, GameValue Cost)
{
	if (SaveGameLogic::Gold(Runtime) >= Cost)
	{
		return true;
	}

	MenuFlow::Notify(Runtime, Owner, GameText::InventoryCanAffordLine1);
	return false;
}

Wide Inventory::ItemName(Engine& Runtime, GameValue Item)
{
	return Runtime.ToString(EquipmentLogic::ItemName(Runtime, Item));
}
