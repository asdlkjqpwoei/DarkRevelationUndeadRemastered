#include "Behavior.h"
#include "Desktop.h"
#include "TrainerIds.h"
#include "Symbols.h"

static void VerifyScroll(Engine& Session,
	GameValue Combat,
	GameValue Context,
	Bitmap& Canvas,
	Presentation& Video,
	GameValue Tile,
	int Percent,
	bool Vertical = false)
{
	const GameValue Layer = Session.New(Kind::BackgroundLayer);
	Session.Field(Layer, FieldId::BackgroundLayerWidth) = Vertical ? 100 : Percent;
	Session.Field(Layer, FieldId::BackgroundLayerHeight) = Vertical ? Percent : 100;
	Session.Field(Layer, FieldId::BackgroundLayerEntryCountFromFile) = 1;
	Session.Field(Layer, FieldId::BackgroundLayerImages) = Session.ArrayOf(Kind::ArrayOfObject, {Tile});
	Session.Field(Layer, FieldId::BackgroundLayerEntryX) = Session.ArrayOf(Kind::ArrayOfInt, {0});
	Session.Field(Layer, FieldId::BackgroundLayerEntryY) = Session.ArrayOf(Kind::ArrayOfInt, {0});
	Session.Field(Layer, FieldId::BackgroundLayerHorizontalFlags) =
		Session.ArrayOf(Kind::ArrayOfByte, {Vertical ? 0 : 1});
	Session.Field(Layer, FieldId::BackgroundLayerVerticalFlags) =
		Session.ArrayOf(Kind::ArrayOfByte, {Vertical ? 1 : 0});
	Session.Field(Layer, FieldId::BackgroundLayerImageIndices) = Session.ArrayOf(Kind::ArrayOfByte, {0});
	const GameValue Strip = Session.New(Kind::BackgroundStrip);
	BackgroundStripLogic::InitializeBackgroundStripState(Session, Strip, 0, Layer);
	const GameValue Gate = Session.New(Kind::ExitGate);
	ExitGateLogic::InitializeExitGateState(Session, Gate, Combat, 0, 120, 175, 36, 24, 1);
	const GameValue Pillars = Session.Field(Gate, FieldId::ExitGateBattleSprites);

	for (int Side = 0; Side < 2; ++Side)
	{
		Behavior::WidgetGroupAddChild(Session, Strip, Session.At(Pillars, Side));
	}

	Video.Reset();
	std::vector<uint32_t> First;

	for (int Step = 0; Step < 3; ++Step)
	{
		const int Distance = Step == 1 ? -16 : 0;
		WidgetLogic::MoveTo(Session, Strip, Vertical ? 0 : Distance, Vertical ? Distance : 0);
		Video.Begin(Canvas, ViewMode::Pixel);
		const GameValue Graphics = Session.Field(Context, FieldId::DrawingContextGraphics);
		Session.FillRectangle(Graphics, 0, 0, 240, 320);
		BackgroundStripLogic::DrawContent(Session, Strip, Context);
		BackgroundStripLogic::DrawChildren(Session, Strip, Context);
		Video.End(Canvas);
		Video.Compose(0.5);
		const Bitmap& FrameBitmap = Video.FrameImage();

		if (!Step)
		{
			First = FrameBitmap.Pixels;
			continue;
		}

		if (!Video.HasMotion())
		{
			throw std::runtime_error("Strip did not move");
		}
		// The test tile repeats every 32 output pixels. Its edge is visible on both sides of the viewport.
		for (int Row = 0; Row < FrameBitmap.Height; ++Row)
		{
			for (int Col = 0; Col < FrameBitmap.Width; ++Col)
			{
				const int Shift = 16 * Percent / 100;
				const int X = (Col + (Vertical ? 0 : Shift)) % FrameBitmap.Width;
				const int Y = (Row + (Vertical ? Shift : 0)) % FrameBitmap.Height;
				const size_t Pixel = size_t(Row) * FrameBitmap.Width + Col;

				if (FrameBitmap.Pixels[Pixel] != First[size_t(Y) * FrameBitmap.Width + X])
				{
					throw std::runtime_error(
						"Camera seam or gate offset at " + std::to_string(Col) + "," + std::to_string(Row));
				}
			}
		}
	}

	Video.Reset();
}

static void VerifyCombat(Engine& Session, GameValue Combat, GameValue Hero)
{
	const GameValue Enemy = Session.New(Kind::EnemyActor);
	EnemyActorLogic::SpawnEnemy(Session, Enemy, Combat, 0, 0, 0, 0);
	CombatantLogic::SetHealth(Session, Enemy, 25000000);
	const GameValue Hit = Session.New(Kind::HitTest);
	HitTestLogic::DefineHitVolume(Session, Hit, Enemy, 0, 0, 0, 24, 8, 24, 100000, 0, 0, 0, 0, 0, 4, 0, 4, 0);
	const GameValue Health = Behavior::CombatantHealth(Session, Hero);
	const GameValue Damage = Behavior::CombatantReceiveHit(Session, Hero, Enemy, Hit);

	if (Health <= 0 || Damage != 0 || Behavior::CombatantHealth(Session, Hero) != Health ||
		Session.Field(Hero, FieldId::CombatantDialogueState) != 4 ||
		Session.Field(Combat, FieldId::CombatHitsTaken) != 1)
	{
		throw std::runtime_error("Invulnerability suppressed reaction or lost health");
	}

	CombatantLogic::SetHealth(Session, Hero, 0);

	if (Behavior::CombatantHealth(Session, Hero) != 0)
	{
		throw std::runtime_error("Scripted death was suppressed");
	}

	CombatantLogic::RestoreHealth(Session, Hero);
	const GameValue Strike = HeroActorLogic::BuildPhysicalHit(Session, Hero, 0, 0, 0, 24, 8, 24, 10000, 0, 0, 0, 0);
	CombatantLogic::ReceiveHit(Session, Enemy, Hero, Strike);

	if (Behavior::CombatantHealth(Session, Enemy) != 0)
	{
		throw std::runtime_error("Lethal hit left a living enemy");
	}
}

static void VerifyControls(Engine& Session, GameValue Combat, GameValue Original)
{
	const GameValue Hero = HeroActorLogic::CreateCurrentHero(Session, Combat);
	const GameValue Room = Session.Field(Combat, FieldId::CombatArena);
	Behavior::WidgetGroupAddChild(Session, Room, Hero);
	Session.Field(Combat, FieldId::CombatHero) = Hero;
	WidgetLogic::MoveTo(Session, Hero, 100, 100);
	Behavior::AnimatedSpriteStartAction(Session, Hero, 0);
	CombatLogic::HandleInput(Session, Combat, 2, 8);
	CombatLogic::HandleInput(Session, Combat, 2, 2);

	if (Behavior::WidgetScreenX(Session, Hero) != 115 || Behavior::WidgetScreenY(Session, Hero) != 110)
	{
		throw std::runtime_error("150 percent movement bonus");
	}

	const GameValue Count = WidgetGroupLogic::ChildCount(Session, Room);
	Behavior::AnimatedSpriteStartAction(Session, Hero, 2);
	int Ticks = 0;

	while (Session.Field(Hero, FieldId::AnimatedSpriteAction) == 2 && Ticks < 20)
	{
		BattleSpriteLogic::Tick(Session, Hero);
		++Ticks;
	}

	if (Ticks >= 20 || WidgetGroupLogic::ChildCount(Session, Room) != Count + 1)
	{
		throw std::runtime_error("Attack speed skipped or duplicated the arrow");
	}

	Behavior::AnimatedSpriteStartAction(Session, Hero, 0);
	Session.Field(Hero, FieldId::HeroActorResource) = 0;
	const GameValue Skill = Session.New(Kind::HeroSkill);
	HeroSkillLogic::AssignSkillDefinition(Session, Skill, 17, 0);
	Session.Field(Skill, FieldId::HeroSkillLevel) = 1;

	if (HeroSkillLogic::LookupGrowth(Session, Skill, 0, 50) != HeroSkillLogic::LookupGrowth(Session, Skill, 0, 23))
	{
		throw std::runtime_error("Skill growth outside the original table");
	}

	Behavior::HeroActorUseSkill(Session, Hero, Skill);
	EnergyHeroLogic::Tick(Session, Hero);

	if (!Session.Field(Hero, FieldId::EnergyHeroAttackActive) || Session.Field(Hero, FieldId::HeroActorResource))
	{
		throw std::runtime_error("Failed to cast with no resource");
	}

	Session.Field(Hero, FieldId::HeroActorResource) = 70000;
	EnergyHeroLogic::Tick(Session, Hero);

	if (Session.Field(Hero, FieldId::HeroActorResource) != 70000)
	{
		throw std::runtime_error("Continuous skill still spent resource");
	}

	Session.Field(Hero, FieldId::EnergyHeroAttackActive) = 0;
	Session.Field(Combat, FieldId::CombatHero) = Original;
	const std::unique_ptr<TrainerPage> Page = std::make_unique<TrainerPage>();
	TrainerCommand Setting;
	Setting.Action = TrainerAction::Options;
	Session.ManageHero(*Page, Setting);
	Behavior::AnimatedSpriteStartAction(Session, Hero, 2);
	int Normal = 0;

	while (Session.Field(Hero, FieldId::AnimatedSpriteAction) == 2 && Normal < 60)
	{
		BattleSpriteLogic::Tick(Session, Hero);
		++Normal;
	}

	if (Normal >= 60 || Ticks != (Normal + 3) / 4 || Normal <= Ticks || Session.MoveDistance(6, true) != 6)
	{
		throw std::runtime_error(
			"Unexpected normal/fast attack ticks " + std::to_string(Normal) + "/" + std::to_string(Ticks));
	}

	Setting.Options = {1, 1, 1, 300, 25};
	Session.ManageHero(*Page, Setting);

	if (Session.MoveDistance(6, true) != 7 || Session.MoveDistance(6, true) != 8 || Session.MoveDistance(6, false) != 7)
	{
		throw std::runtime_error("Lost a fractional movement increment");
	}

	const GameValue Walker = HeroActorLogic::CreateCurrentHero(Session, Combat);
	const GameValue Reference = HeroActorLogic::CreateCurrentHero(Session, Combat);
	Behavior::AnimatedSpriteStartAction(Session, Walker, 1);
	Behavior::AnimatedSpriteStartAction(Session, Reference, 1);

	for (int Tick = 0; Tick < 4; ++Tick)
	{
		BattleSpriteLogic::Tick(Session, Walker);
		AnimatedSpriteLogic::Tick(Session, Reference);
	}

	AnimatedSpriteLogic::Tick(Session, Reference);

	for (int FieldIndex :
		{FieldId::AnimatedSpriteFrameIndex, FieldId::AnimatedSpriteElapsedTicks, FieldId::AnimatedSpriteFirstTick})
	{
		if (Session.Field(Walker, FieldIndex) != Session.Field(Reference, FieldIndex))
		{
			throw std::runtime_error("Walking did not follow fractional movement speed");
		}
	}

	for (int Slot : {0, 2})
	{
		SaveGameLogic::SelectSlot(Session, Slot);
		const GameValue Actor = HeroActorLogic::CreateCurrentHero(Session, Combat);
		Behavior::AnimatedSpriteStartAction(Session, Actor, 0);
		Session.Field(Actor, FieldId::HeroActorResource) = 0;
		const GameValue Spell = Session.New(Kind::HeroSkill);
		HeroSkillLogic::AssignSkillDefinition(Session, Spell, Slot * 10, 0);
		Session.Field(Spell, FieldId::HeroSkillLevel) = 1;
		Behavior::HeroActorUseSkill(Session, Actor, Spell);

		if (Session.Field(Actor, FieldId::AnimatedSpriteAction) != (Slot ? 5 : 8) ||
			Session.Field(Actor, FieldId::HeroActorResource) != 0)
		{
			throw std::runtime_error("Skill cost check for class " + std::to_string(Slot));
		}
	}

	SaveGameLogic::SelectSlot(Session, 1);
	HeroActorLogic::SetActiveHero(Session, Original);
}

static void VerifyStorage(Engine& Session, GameValue Hero)
{
	TrainerCommand Edit;
	Edit.Action = TrainerAction::Edit;
	Edit.Amount = 0;
	const GameValue Weapon = SaveGameLogic::EquippedItem(Session, 0);
	Edit.Definition = int(Session.Field(Weapon, FieldId::EquipmentDefinitionIndex));
	Edit.Attributes[0] = {0, 15};
	Edit.Attributes[1] = {62, 11};
	const std::unique_ptr<TrainerPage> Page = std::make_unique<TrainerPage>();
	Session.ManageHero(*Page, Edit);

	if (Page->Items[0].Attributes[0].Index != -1)
	{
		throw std::runtime_error("Bad second affix resulted in a partial write");
	}

	Edit.Attributes[1] = {62, 10};
	Session.ManageHero(*Page, Edit);
	const GameValue Stats = Session.Field(Hero, FieldId::HeroActorStats);

	if (Page->Items[0].Attributes[0].Amount != 15 || Session.Field(Weapon, FieldId::EquipmentQuality) != 2)
	{
		throw std::runtime_error("Equipped item did not update");
	}

	Edit.Action = TrainerAction::SetDetails;
	Edit.Details = {5, true, {11, 22, 33, 128}};
	Session.ManageHero(*Page, Edit);

	if (Session.Field(Weapon, FieldId::EquipmentQuality) != 2 || EquipmentLogic::AttributeAt(Session, Weapon, 0))
	{
		throw std::runtime_error("Invalid appraisal partially changed the item");
	}

	Edit.Details.Appraisal[3] = 127;
	Session.ManageHero(*Page, Edit);
	const GameValue Copy = Session.New(Kind::Equipment);
	EquipmentLogic::CopyFrom(Session, Copy, Weapon);

	if (Session.Field(Copy, FieldId::EquipmentQuality) != 4 || EquipmentLogic::AttributeAt(Session, Copy, 3) != 127 ||
		Session.At(Session.Field(Stats, FieldId::HeroStatsEquipmentAttributes), 0) != 11)
	{
		throw std::runtime_error("Appraisal or manual quality did not follow the equipment");
	}

	EquipmentLogic::RollEquipmentInstance(Session, Copy, 11);

	if (Session.Field(Copy, FieldId::EquipmentQualityOverride) || EquipmentLogic::AttributeAt(Session, Copy, 3))
	{
		throw std::runtime_error("A new item inherited a previous quality or appraisal");
	}

	TrainerCommand Points;
	Points.Action = TrainerAction::Points;
	Points.Amount = -7;
	Session.ManageHero(*Page, Points);

	if (Session.Field(Stats, FieldId::HeroStatsSkillPoints) != 6)
	{
		throw std::runtime_error("Points became negative");
	}

	TrainerCommand Settings;
	Settings.Action = TrainerAction::Options;
	Settings.Options.AttackBonus = 301;
	Session.ManageHero(*Page, Settings);

	if (Session.Options().AttackBonus != 300)
	{
		throw std::runtime_error("Speed outside range was accepted");
	}

	SaveGameLogic::SaveHeroes(Session);
	SaveGameLogic::LoadHeroes(Session);
	SaveGameLogic::SelectSlot(Session, 1);
	const GameValue Saved = SaveGameLogic::CurrentHero(Session);
	const GameValue Item = SaveGameLogic::BagItem(Session, 0, 0);
	const GameValue First = Session.At(Session.Field(Item, FieldId::EquipmentAttributes), 0);

	const GameValue Reloaded = SaveGameLogic::EquippedItem(Session, 0);

	if (Session.Field(Reloaded, FieldId::EquipmentQualityOverride) != 5 ||
		Session.Field(Reloaded, FieldId::EquipmentQuality) != 4 ||
		EquipmentLogic::AttributeAt(Session, Reloaded, 3) != 127 ||
		Session.Field(Item, FieldId::EquipmentQuality) != 1 || EquipmentLogic::AttributeAt(Session, Item, 1) != 24)
	{
		throw std::runtime_error("Manual quality or appraisal failed to persist");
	}

	if (SaveGameLogic::Gold(Session) != 7654321 || Session.Field(Saved, FieldId::HeroStatsLevel) != 2 ||
		Session.Field(Saved, FieldId::HeroStatsSkillPoints) != 6 ||
		Session.Field(Item, FieldId::EquipmentDefinitionIndex) != 539 ||
		Session.Field(First, FieldId::ItemAttributeKind) != 0 ||
		Session.Field(First, FieldId::ItemAttributeAmount) != 2400)
	{
		throw std::runtime_error("Edited item or hero failed to persist");
	}
}

static void ClickButton(HWND Panel, int Id)
{
	SendDlgItemMessageW(Panel, Id, BM_CLICK, 0, 0);
}

static void SelectEntry(HWND Panel, int Id, int Row)
{
	SendDlgItemMessageW(Panel, Id, CB_SETCURSEL, Row, 0);
	SendMessageW(Panel, WM_COMMAND, MAKEWPARAM(Id, CBN_SELCHANGE), reinterpret_cast<LPARAM>(GetDlgItem(Panel, Id)));
}

static void CheckGold(Engine& Session, HWND Panel, int Button, const wchar_t* Amount, GameValue Expected)
{
	SetDlgItemTextW(Panel, GoldEdit, Amount);
	ClickButton(Panel, Button);
	wchar_t Caption[80]{};
	GetDlgItemTextW(Panel, GoldCaption, Caption, int(std::size(Caption)));

	if (SaveGameLogic::Gold(Session) != Expected || !Wide(Caption).ends_with(std::to_wstring(Expected)))
	{
		throw std::runtime_error("Incorrect gold or balance caption, expected " + std::to_string(Expected));
	}
}

static void VerifyBalance(Engine& Session, HWND Panel, GameValue Scene)
{
	const GameValue Wallet = Session.New(Kind::GoldDisplay);
	const GameValue Price = Session.New(Kind::GoldDisplay);
	const GameValue Shop = Session.New(Kind::PotionShop);
	WidgetGroupLogic::InitializeWidgetGroupState(Session, Scene);
	WidgetGroupLogic::InitializeWidgetGroupState(Session, Shop);
	GoldDisplayLogic::BuildGoldDisplay(Session, Wallet, 1000, 80, 26);
	GoldDisplayLogic::BuildGoldDisplay(Session, Price, 40, 80, 46);
	Session.Field(Shop, FieldId::PotionShopPrice) = Price;
	// Populate the test scene without running the shop's normal scene-entry callbacks.
	Session.AppendElement(Session.Field(Scene, FieldId::WidgetGroupChildren), Shop);
	Behavior::WidgetGroupAddChild(Session, Shop, Wallet);
	Behavior::WidgetGroupAddChild(Session, Shop, Price);
	CheckGold(Session, Panel, IncreaseGold, L"70000", 71000);
	CheckGold(Session, Panel, DecreaseGold, L"1000", 70000);
	CheckGold(Session, Panel, DecreaseGold, L"70001", 70000);
	CheckGold(Session, Panel, SetBalance, L"0", 0);
	CheckGold(Session, Panel, SetBalance, L"2147483648", 0);
	CheckGold(Session, Panel, SetBalance, L"123x", 0);
	CheckGold(Session, Panel, SetBalance, L"2147483647", INT32_MAX);
	CheckGold(Session, Panel, IncreaseGold, L"1", INT32_MAX);
	SaveGameLogic::AddGold(Session, 73);

	if (SaveGameLogic::Gold(Session) != INT32_MAX)
	{
		throw std::runtime_error("Gold overflow after pickup");
	}

	CheckGold(Session, Panel, SetBalance, L"7654321", 7654321);
	const GameValue MoneyDigits =
		Session.Field(Session.Field(Wallet, FieldId::GoldDisplayDigits), FieldId::GaugeSegmentDigits);
	const GameValue PriceDigits =
		Session.Field(Session.Field(Price, FieldId::GoldDisplayDigits), FieldId::GaugeSegmentDigits);

	if (Session.Length(MoneyDigits) != 7 || Session.At(MoneyDigits, 0) != 7 || Session.At(MoneyDigits, 6) != 1 ||
		Session.Length(PriceDigits) != 2 || Session.At(PriceDigits, 0) != 4 || Session.At(PriceDigits, 1) != 0)
	{
		throw std::runtime_error("Shop balance or fixed price not retained");
	}

	const GameValue Coins = Session.Static(Kind::SaveGame, Shared::SaveGameCoins);

	if (Session.At(Coins, 0) != 1000 || Session.At(Coins, 2) != 1000)
	{
		throw std::runtime_error("Gold changed another slot");
	}
}

static void VerifyPanel(Engine& Session, HWND Panel)
{
	const GameValue Stats = SaveGameLogic::CurrentHero(Session);

	if (SendDlgItemMessageW(Panel, CatalogList, CB_GETCOUNT, 0, 0) != 540 ||
		SendDlgItemMessageW(Panel, AttributeFirst, CB_GETCOUNT, 0, 0) != 118 ||
		SendDlgItemMessageW(Panel, InventoryList, CB_GETCOUNT, 0, 0) != 5)
	{
		throw std::runtime_error("Missing equipment or affix options");
	}

	CheckDlgButton(Panel, ShieldBox, BST_CHECKED);
	CheckDlgButton(Panel, LethalBox, BST_CHECKED);
	CheckDlgButton(Panel, SkillBox, BST_CHECKED);
	SetDlgItemInt(Panel, AttackEdit, 300, FALSE);
	SetDlgItemInt(Panel, MovementEdit, 150, FALSE);
	ClickButton(Panel, ApplySettings);
	const TrainerOptions& Options = Session.Options();

	if (!Options.Invulnerable || !Options.Lethal || !Options.FreeSkills || Options.AttackBonus != 300 ||
		Options.MovementBonus != 150)
	{
		throw std::runtime_error("Combat options did not apply");
	}

	SetDlgItemInt(Panel, PointEdit, 7, FALSE);
	ClickButton(Panel, IncreasePoints);
	SetDlgItemInt(Panel, PointEdit, 2, FALSE);
	ClickButton(Panel, DecreasePoints);
	ClickButton(Panel, RaiseLevel);

	if (Session.Field(Stats, FieldId::HeroStatsSkillPoints) != 6 || Session.Field(Stats, FieldId::HeroStatsLevel) != 2)
	{
		throw std::runtime_error("Skill points and level");
	}

	ClickButton(Panel, CatalogTab);
	SetDlgItemTextW(Panel, SearchEdit, L"539");
	ClickButton(Panel, GiveItem);

	if (SendDlgItemMessageW(Panel, InventoryList, CB_GETCURSEL, 0, 0) != 5)
	{
		throw std::runtime_error("New item was not selected");
	}

	ClickButton(Panel, ItemTab);
	SelectEntry(Panel, QualityList, 2);
	SetDlgItemInt(Panel, AppraisalDexterity, 24, FALSE);
	ClickButton(Panel, ApplyDetails);
	const GameValue Sets = Session.Static(Kind::GameData, Shared::GameDataAttributes);
	const GameValue Set = Session.At(Sets, 8);
	wchar_t Label[96]{};
	GetDlgItemTextW(Panel, SetNameLabel, Label, int(std::size(Label)));

	if (!Wide(Label).starts_with(Session.ToString(Session.Field(Set, FieldId::ItemAttributeDefinitionName))) ||
		!IsWindowEnabled(GetDlgItem(Panel, ApplySetEffect)) || EquipmentLogic::FindSet(Session, 539) != 8)
	{
		throw std::runtime_error("Missing set membership on the highest tier");
	}

	SelectEntry(Panel, SetEffectList, 3);
	ClickButton(Panel, ApplySetEffect);
	Session.LoadTables();
	const GameValue Pieces = Session.Array(Kind::ArrayOfObject, 5);

	for (int Slot = 0; Slot < 5; ++Slot)
	{
		const GameValue Equipment = Session.New(Kind::Equipment);
		const GameValue Template = Session.At(Session.Field(Set, FieldId::ItemAttributeDefinitionSetBonuses), Slot);
		EquipmentLogic::RollEquipmentInstance(Session, Equipment, Template < 0 ? -1 : Template + 360);
		Session.At(Pieces, Slot) = Equipment;
	}

	const GameValue AttributesTable = Session.New(Kind::AttributeTable);
	AttributeTableLogic::SelectAttribute(Session, AttributesTable, EquipmentLogic::FindSetBonus(Session, Pieces));

	if (ItemAttributeLogic::CriticalChanceBonus(Session, AttributeTableLogic::GetAttribute(Session, AttributesTable)) !=
		1500)
	{
		throw std::runtime_error("Set effect did not reach the active equipment bonus");
	}

	SelectEntry(Panel, SetEffectList, 9);
	SetDlgItemInt(Panel, SetMagnitude, 31, FALSE);
	ClickButton(Panel, ApplySetEffect);

	if (Session.Field(Set, FieldId::ItemAttributeDefinitionAttributeGroup) != 111)
	{
		throw std::runtime_error("Invalid set value changed the previous bonus");
	}

	SelectEntry(Panel, SetEffectList, 9);
	SetDlgItemInt(Panel, SetMagnitude, 27, FALSE);
	ClickButton(Panel, ApplySetEffect);
	Session.LoadTables();
	AttributeTableLogic::SelectAttribute(Session, AttributesTable, EquipmentLogic::FindSetBonus(Session, Pieces));
	const GameValue NumericBonus = AttributeTableLogic::GetAttribute(Session, AttributesTable);

	if (ItemAttributeLogic::IceBonus(Session, NumericBonus) != 2700 ||
		Session.ToString(ItemAttributeLogic::FormatDescription(Session, NumericBonus, 1)).find(L"27%") == Wide::npos)
	{
		throw std::runtime_error("Edited set magnitude did not reach gameplay and description");
	}

	ClickButton(Panel, RestoreSetEffect);

	if (Session.Field(Set, FieldId::ItemAttributeDefinitionAttributeGroup) != 116)
	{
		throw std::runtime_error("Resetting one set did not restore its original effect");
	}

	SelectEntry(Panel, SetEffectList, 4);
	ClickButton(Panel, ApplySetEffect);
	SelectEntry(Panel, AttributeFirst, 1);
	SetDlgItemInt(Panel, AmountFirst, 24, FALSE);
	SelectEntry(Panel, AttributeSecond, 64);
	ClickButton(Panel, ApplyAttributes);
	const GameValue Item = SaveGameLogic::BagItem(Session, 0, 0);
	const GameValue Attributes = Session.Field(Item, FieldId::EquipmentAttributes);

	if (Session.Field(Item, FieldId::EquipmentDefinitionIndex) != 539 ||
		Session.Field(Item, FieldId::EquipmentQuality) != 1 || EquipmentLogic::AttributeAt(Session, Item, 1) != 24 ||
		Session.Field(Session.At(Attributes, 0), FieldId::ItemAttributeAmount) != 2400 ||
		Session.Field(Session.At(Attributes, 1), FieldId::ItemAttributeKind) != 63)
	{
		throw std::runtime_error("Equipment changes did not apply");
	}
}

static void VerifyExplosion(Engine& Session, HWND Panel, GameValue Combat, GameValue Hero, int Chance)
{
	SetDlgItemInt(Panel, ParameterEditFirst, Chance, FALSE);
	ClickButton(Panel, ApplySkill);

	if (Session.Effect(SkillEffects::ExplosionChance) != Chance)
	{
		throw std::runtime_error("Wrong explosion chance");
	}

	const GameValue Before = Session.Field(Combat, FieldId::CombatHitsTaken);
	const GameValue Arrow = Session.New(Kind::ArrowAttack);
	ArrowAttackLogic::LaunchHunterArrow(Session, Arrow, Hero, 100, 100, 28, 0, 23);
	Behavior::WidgetGroupAddChild(Session, Session.Field(Combat, FieldId::CombatArena), Arrow);
	Session.Field(Arrow, FieldId::ArrowAttackFirstHit) = 1;
	const GameValue Enemy = HeroActorLogic::CreateCurrentHero(Session, Combat);
	CombatantLogic::SetHealth(Session, Enemy, 25000000);
	ArrowAttackLogic::OnHit(Session, Arrow, Enemy, 10000);
	Session.Field(Combat, FieldId::CombatHitsTaken) = Before;

	if (bool(Session.Field(Arrow, FieldId::ArrowAttackFirstHit)) != (Chance == 0))
	{
		throw std::runtime_error("Fire arrow proc did not use the selected value");
	}
}

static void VerifyRecovery(Engine& Session, HWND Panel, GameValue Combat, GameValue Hero)
{
	ClickButton(Panel, HeroTab);
	wchar_t Label[32]{};
	GetDlgItemTextW(Panel, RecoveryCaption, Label, int(std::size(Label)));

	if (Wide(Label) != GameText::EnergyRecovery || GetWindowTextLengthW(GetDlgItem(Panel, RecoveryEdit)))
	{
		throw std::runtime_error("Hunter recovery label or default");
	}

	SetDlgItemInt(Panel, RecoveryEdit, 0, FALSE);
	ClickButton(Panel, SetHeroValues);
	SetDlgItemInt(Panel, RecoveryEdit, 32768, FALSE);
	ClickButton(Panel, SetHeroValues);
	Session.LoadTables();

	if (Session.RecoveryOverride(1) != 0)
	{
		throw std::runtime_error("Zero recovery or invalid override");
	}

	SetDlgItemTextW(Panel, RecoveryEdit, L"");
	ClickButton(Panel, SetHeroValues);
	std::unique_ptr<TrainerPage> Page = std::make_unique<TrainerPage>();

	for (int Slot : {0, 1, 2})
	{
		SaveGameLogic::SelectSlot(Session, Slot);
		const GameValue Actor = HeroActorLogic::CreateCurrentHero(Session, Combat);
		Session.Field(Combat, FieldId::CombatHero) = Actor;
		Behavior::AnimatedSpriteStartAction(Session, Actor, 0);
		Session.ManageHero(*Page, TrainerCommand{});

		if (Page->Profession != Slot || Page->HeroBase.Recovery != -1 || Page->Recovery <= 0)
		{
			throw std::runtime_error("Automatic resource formula");
		}

		TrainerCommand Edit;
		Edit.Action = TrainerAction::SetHeroBase;
		Edit.HeroBase = Page->HeroBase;
		Edit.HeroBase.Recovery = 7 + Slot;
		Session.ManageHero(*Page, Edit);
		Session.LoadTables();
		const GameValue Amount = (7 + Slot) * CombatUnits::BasisPoints;
		Session.Field(Actor, FieldId::HeroActorResource) = 0;

		for (int Tick = 0; Tick < 10; ++Tick)
		{
			Behavior::WidgetTick(Session, Actor);
		}

		if (Slot == 0)
		{
			if (HeroActorLogic::GetResource(Session, Actor) != 0)
			{
				throw std::runtime_error("Knight received passive rage");
			}

			for (int Action : {2, 5, 6, 7})
			{
				Session.Field(Actor, FieldId::HeroActorResource) = 0;
				Session.Field(Actor, FieldId::AnimatedSpriteAction) = Action;
				RageHeroLogic::OnDamage(Session, Actor, Hero, 1);

				if (HeroActorLogic::GetResource(Session, Actor) != Amount)
				{
					throw std::runtime_error("Incorrect rage per attack");
				}
			}

			const GameValue Enemy = Session.New(Kind::EnemyActor);
			EnemyActorLogic::SpawnEnemy(Session, Enemy, Combat, 0, 0, 0, 0);
			const GameValue Hit = Session.New(Kind::HitTest);
			HitTestLogic::DefineHitVolume(Session, Hit, Enemy, 0, 0, 0, 24, 8, 24, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Session.Field(Actor, FieldId::HeroActorResource) = 0;
			const GameValue Taken = Session.Field(Combat, FieldId::CombatHitsTaken);
			RageHeroLogic::ReceiveHit(Session, Actor, Enemy, Hit);
			Session.Field(Combat, FieldId::CombatHitsTaken) = Taken;

			if (HeroActorLogic::GetResource(Session, Actor) != CombatRules::KnightRageWhenHit)
			{
				throw std::runtime_error("Attack override affected incoming rage");
			}
		}
		else if (HeroActorLogic::GetResource(Session, Actor) != Amount * Timing::WorldStepMs * 10 / 1000)
		{
			throw std::runtime_error("Incorrect timed recovery for class " + std::to_string(Slot));
		}

		if (Slot == 1)
		{
			const GameValue Before = HeroActorLogic::GetResource(Session, Actor);
			Session.Field(Actor, FieldId::EnergyHeroAttackActive) = 1;
			Behavior::WidgetTick(Session, Actor);

			if (HeroActorLogic::GetResource(Session, Actor) > Before)
			{
				throw std::runtime_error("Hunter recovered during sustained skill");
			}
		}
	}

	for (int Slot : {2, 1, 0})
	{
		if (Session.RecoveryOverride(Slot) < 0)
		{
			throw std::runtime_error("Another class overwrote saved recovery");
		}

		SaveGameLogic::SelectSlot(Session, Slot);
		Session.Field(Combat, FieldId::CombatHero) = HeroActorLogic::CreateCurrentHero(Session, Combat);
		TrainerCommand Reset;
		Reset.Action = TrainerAction::ResetHeroBase;
		Session.ManageHero(*Page, Reset);
		Session.LoadTables();

		if (Session.RecoveryOverride(Slot) != -1)
		{
			throw std::runtime_error("Reset left a recovery override behind");
		}
	}

	SaveGameLogic::SelectSlot(Session, 1);
	Session.Field(Combat, FieldId::CombatHero) = Hero;
	HeroActorLogic::SetActiveHero(Session, Hero);
}

static void VerifyTables(Engine& Session, HWND Panel, GameValue Combat, GameValue Hero)
{
	const GameValue Stats = SaveGameLogic::CurrentHero(Session);
	const GameValue Ability = Session.Field(Stats, FieldId::HeroStatsAttributePoints);
	ClickButton(Panel, CombatTab);
	SetDlgItemInt(Panel, AbilityEdit, 8, FALSE);
	ClickButton(Panel, IncreaseAbility);
	SetDlgItemInt(Panel, AbilityEdit, 3, FALSE);
	ClickButton(Panel, DecreaseAbility);
	SetDlgItemInt(Panel, CastEdit, 225, FALSE);
	ClickButton(Panel, ApplySettings);

	if (Session.Field(Stats, FieldId::HeroStatsAttributePoints) != Ability + 5 || Session.Options().CastBonus != 225 ||
		Session.Options().AttackBonus != 300)
	{
		throw std::runtime_error("Ability points or independent cast speed");
	}
	// Compare one real cast step against three unaccelerated animation ticks at +225%.
	const GameValue FastCaster = HeroActorLogic::CreateCurrentHero(Session, Combat);
	const GameValue ReferenceCaster = HeroActorLogic::CreateCurrentHero(Session, Combat);
	Behavior::AnimatedSpriteStartAction(Session, FastCaster, 5);
	Behavior::AnimatedSpriteStartAction(Session, ReferenceCaster, 5);
	BattleSpriteLogic::Tick(Session, FastCaster);

	for (int Step = 0; Step < 3; ++Step)
	{
		AnimatedSpriteLogic::Tick(Session, ReferenceCaster);
	}

	for (int FieldIndex :
		{FieldId::AnimatedSpriteFrameIndex, FieldId::AnimatedSpriteElapsedTicks, FieldId::AnimatedSpriteFirstTick})
	{
		if (Session.Field(FastCaster, FieldIndex) != Session.Field(ReferenceCaster, FieldIndex))
		{
			throw std::runtime_error("Skill speed diverged from frame-by-frame callbacks");
		}
	}

	ClickButton(Panel, HeroTab);
	SetDlgItemInt(Panel, PowerBase, 41, FALSE);
	SetDlgItemInt(Panel, HeroHealthBaseEdit, 777, FALSE);
	SetDlgItemInt(Panel, HeroResourceBaseEdit, 251, FALSE);
	SetDlgItemInt(Panel, HeroCriticalBaseEdit, 78, FALSE);
	SetDlgItemInt(Panel, HeroFireBaseEdit, 75, FALSE);
	SetDlgItemInt(Panel, HeroIceBaseEdit, 66, FALSE);
	SetDlgItemInt(Panel, HeroShockBaseEdit, 43, FALSE);
	ClickButton(Panel, SetHeroValues);

	if (HeroStatsLogic::AllocatedAttribute(Session, Stats, 0) != 41 ||
		HeroActorLogic::MaximumValue(Session, Hero) != 7770000 ||
		HeroActorLogic::ResourceCapacity(Session, Hero) != 2510000 ||
		Behavior::HeroActorCriticalChance(Session, Hero) != 7800 ||
		Behavior::HeroActorFireResistance(Session, Hero) != 7500 ||
		Behavior::HeroActorIceResistance(Session, Hero) != 6600 ||
		Behavior::HeroActorLightningResistance(Session, Hero) != 4300)
	{
		throw std::runtime_error("Character panel values did not reach battle");
	}

	ClickButton(Panel, SkillsTab);
	const GameValue Spell = SaveGameLogic::ReadSlotSkill(Session, 0);
	SetDlgItemInt(Panel, LearnedEdit, 1, FALSE);
	SetDlgItemInt(Panel, EffectA, 321, FALSE);
	SetDlgItemInt(Panel, SkillCost, 14, FALSE);
	SetDlgItemInt(Panel, SkillGrowthEdit, 3, FALSE);
	VerifyExplosion(Session, Panel, Combat, Hero, 0);
	VerifyExplosion(Session, Panel, Combat, Hero, 100);
	SetDlgItemInt(Panel, ParameterEditFirst, 101, FALSE);
	ClickButton(Panel, ApplySkill);

	if (Session.Effect(SkillEffects::ExplosionChance) != 100 ||
		HeroSkillLogic::ValueAtLevel(Session, Spell, 0) != 321 ||
		HeroSkillLogic::ScaledSkillValue(Session, Spell) != 170000 ||
		Session.ToString(HeroSkillLogic::Description(Session, Spell)).find(L"100%") == Wide::npos)
	{
		throw std::runtime_error("Skill effects, costs and validation");
	}

	SelectEntry(Panel, SkillsList, 1);
	const GameValue Second = SaveGameLogic::ReadSlotSkill(Session, 1);
	SelectEntry(Panel, PrerequisiteList, 2);
	SetDlgItemInt(Panel, PrerequisiteRank, 3, FALSE);
	ClickButton(Panel, ApplySkill);

	if (HeroSkillLogic::Prerequisite(Session, Second) != 10 || HeroSkillLogic::PrerequisiteLevel(Session, Second) != 5)
	{
		throw std::runtime_error("Cyclic skill requirements were accepted");
	}

	SelectEntry(Panel, PrerequisiteList, 3);
	SetDlgItemInt(Panel, PrerequisiteRank, 7, FALSE);
	SetDlgItemInt(Panel, ParameterEditFirst, 65, FALSE);
	SetDlgItemInt(Panel, ParameterEditSecond, 45, FALSE);
	ClickButton(Panel, ApplySkill);

	Session.LoadTables();

	if (HeroSkillLogic::Prerequisite(Session, Second) != 13 ||
		HeroSkillLogic::PrerequisiteLevel(Session, Second) != 7 || Session.Effect(SkillEffects::FreezeChance) != 65 ||
		Session.Effect(SkillEffects::FreezeTime) != 45 || Session.Effect(SkillEffects::ExplosionChance) != 100)
	{
		throw std::runtime_error("Elemental parameters leaked between skills");
	}

	ClickButton(Panel, RestoreSkill);

	if (HeroSkillLogic::Prerequisite(Session, Second) != 10 ||
		HeroSkillLogic::PrerequisiteLevel(Session, Second) != 5 || Session.Effect(SkillEffects::ExplosionChance) != 100)
	{
		throw std::runtime_error("Single skill reset affected a second entry");
	}

	SelectEntry(Panel, SkillsList, 0);
	ClickButton(Panel, CatalogTab);
	SetDlgItemTextW(Panel, SearchEdit, L"011");
	ClickButton(Panel, GiveItem);
	const GameValue Bow = SaveGameLogic::BagItem(Session, 0, 1);
	const GameValue Roll = Session.Field(Bow, FieldId::EquipmentBaseValue) - 39;
	SetDlgItemInt(Panel, TemplateBase, 100, FALSE);
	SetDlgItemInt(Panel, TemplateLevel, 1, FALSE);
	ClickButton(Panel, ApplyTemplate);

	if (EquipmentLogic::ValueAtUpgrade(Session, Bow, 0) != 100 + Roll ||
		EquipmentLogic::RequiredLevel(Session, Bow) != 1)
	{
		throw std::runtime_error("Bow template changed an existing random roll");
	}

	ClickButton(Panel, ItemTab);
	SetDlgItemInt(Panel, RollEdit, 0, FALSE);
	ClickButton(Panel, ApplyRoll);
	Session.LoadTables();
	const GameValue NewBow = Session.New(Kind::Equipment);
	EquipmentLogic::RollEquipmentInstance(Session, NewBow, 11);

	if (EquipmentLogic::ValueAtUpgrade(Session, Bow, 0) != 100 ||
		EquipmentLogic::ValueAtUpgrade(Session, NewBow, 0) !=
			100 + Session.Field(NewBow, FieldId::EquipmentBaseValue) - 39 ||
		Session.Effect(SkillEffects::ExplosionChance) != 100)
	{
		throw std::runtime_error("Custom table reload or new bow");
	}

	ClickButton(Panel, CatalogTab);
	ClickButton(Panel, RestoreTemplate);
	const GameValue Set = Session.At(Session.Static(Kind::GameData, Shared::GameDataAttributes), 8);

	if (EquipmentLogic::ValueAtUpgrade(Session, Bow, 0) != 39 ||
		Session.Field(Set, FieldId::ItemAttributeDefinitionAttributeGroup) != 112)
	{
		throw std::runtime_error("Single equipment reset affected a set");
	}

	SetDlgItemInt(Panel, TemplateBase, 101, FALSE);
	ClickButton(Panel, ApplyTemplate);
	ClickButton(Panel, RestoreAllEquipment);
	ClickButton(Panel, SkillsTab);
	ClickButton(Panel, RestoreAllSkills);

	if (HeroSkillLogic::GetLevel(Session, Spell) != 1 ||
		Session.Field(Set, FieldId::ItemAttributeDefinitionAttributeGroup) != 116)
	{
		throw std::runtime_error("Global reset changed learned ranks or left set overrides behind");
	}

	ClickButton(Panel, HeroTab);
	ClickButton(Panel, RestoreHero);
	Session.LoadTables();

	if (Session.Effect(SkillEffects::ExplosionChance) != 10 || EquipmentLogic::ValueAtUpgrade(Session, Bow, 0) != 39 ||
		HeroStatsLogic::AllocatedAttribute(Session, Stats, 0) != 20)
	{
		throw std::runtime_error("Table entry reset");
	}
}

static void VerifyQuestGold(Engine& Session)
{
	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Session);
	const GameValue Scene = Session.New(Kind::TownScene);
	const GameValue Wallet = Session.Static(Kind::SaveGame, Shared::SaveGameCoins);
	const GameValue Slot = SaveGameLogic::CurrentSlot(Session);
	const GameValue Original = SaveGameLogic::Gold(Session);

	for (int Mode = 0; Mode < 3; ++Mode)
	{
		SaveGameLogic::SetDifficulty(Session, Mode);

		for (int Quest : {56, 26})
		{
			const GameValue Amount =
				Quest == 26 ? QuestRewards::Chapter26Gold : QuestRewards::Chapter56GoldFactor * (Mode + 1);

			for (int Before : {300, INT32_MAX - 13, INT32_MAX})
			{
				Session.At(Wallet, Slot) = Before;
				const GameValue Expected = std::min<GameValue>(INT32_MAX - Before, Amount);
				const GameValue Dialogue = Session.New(Kind::QuestDialogue);
				WidgetGroupLogic::InitializeWidgetGroupState(Session, Scene);
				PanelLogic::BuildPanel(Session, Dialogue);
				Session.Field(Dialogue, FieldId::WidgetParent) = Scene;
				QuestDialogueLogic::ApplyQuestReward(Session, Dialogue, Quest);

				if (SaveGameLogic::Gold(Session) != Before + Expected)
				{
					throw std::runtime_error("Incorrect quest deposit");
				}

				if (!Expected)
				{
					if (WidgetGroupLogic::ChildCount(Session, Scene))
					{
						throw std::runtime_error("Unexpected zero-gold message");
					}

					continue;
				}

				const GameValue Banner = WidgetGroupLogic::TopChild(Session, Scene);
				const GameValue Lines = Session.Field(Banner, FieldId::NotificationMessages);
				const Wide Text = GameText::RewardReceived + std::to_wstring(Expected) + GameText::RewardGoldUnit;

				if (Session.ToString(Session.At(Lines, 1)) != Text)
				{
					throw std::runtime_error("Quest deposit and reward banner disagree");
				}
			}
		}
	}

	Session.At(Wallet, Slot) = Original;
	SaveGameLogic::SetDifficulty(Session, Difficulty);
}

void Engine::ExerciseTrainer(GameValue Combat, GameValue Hero)
{
	const GameValue SurfaceImage = CreateBitmap(240, 320);
	const GameValue GraphicsId = BitmapContext(SurfaceImage);
	const GameValue Context = New(Kind::DrawingContext);
	DrawingContextLogic::BindGraphics(*this, Context, GraphicsId);
	const GameValue Tile = CreateBitmap(16, 320);
	Bitmap& Source = *Resolve(Tile).Picture;

	for (size_t Index = 0; Index < Source.Pixels.size(); ++Index)
	{
		Source.Pixels[Index] = 0xff154050 + uint32_t(Index % 16);
	}

	Bitmap& CanvasImage = *Resolve(SurfaceImage).Picture;
	VerifyScroll(*this, Combat, Context, CanvasImage, Host.Video, Tile, 100);
	VerifyScroll(*this, Combat, Context, CanvasImage, Host.Video, Tile, 50);
	const GameValue VerticalTile = CreateBitmap(240, 16);
	Bitmap& VerticalSource = *Resolve(VerticalTile).Picture;

	for (size_t Index = 0; Index < VerticalSource.Pixels.size(); ++Index)
	{
		VerticalSource.Pixels[Index] = 0xff154050 + uint32_t(Index / 240);
	}

	VerifyScroll(*this, Combat, Context, CanvasImage, Host.Video, VerticalTile, 100, true);
	VerifyScroll(*this, Combat, Context, CanvasImage, Host.Video, VerticalTile, 50, true);
	Host.Log(L"PASS two-axis camera, edge wrap, gate alignment and parallax");
	const GameValue Fade = New(Kind::ScreenFade);
	ScreenFadeLogic::PrepareScreenFade(*this, Fade, 0);
	Host.Transition = false;
	ScreenFadeLogic::Tick(*this, Fade);

	if (!Host.Transition || Field(Fade, FieldId::ScreenFadeCurrentStep) != 1)
	{
		throw std::runtime_error("Transition refresh request");
	}

	Host.Transition = false;
	const GameValue Previous = Field(Runner, FieldId::GameLoopScene);
	const GameValue Scene = New(Kind::BattleScene);
	Field(Scene, FieldId::BattleSceneCombat) = Combat;
	Field(Runner, FieldId::GameLoopScene) = Scene;
	Host.OpenWindow(false);
	const Wide MapKey = L"\ue009";
	Host.Route(408, true);

	if (ExpandHints(MapKey, Host.ControllerHints) != L"LB" || ExpandHints(L"\ue00b", true) != L"LT+X")
	{
		throw std::runtime_error("Pad hints");
	}

	Host.Queue(300, Confirm, true);
	Host.Route(408, true);

	if (ExpandHints(MapKey, Host.ControllerHints) != L"N" || ExpandHints(L"\ue004", false) != L"J")
	{
		throw std::runtime_error("Mouse hints or held pad");
	}

	Host.Queue(300, Confirm, false);
	Host.Route(408, false);
	Host.Pulses.clear();
	Host.Log(L"PASS hot-swapped map, attack and skill labels");
	Host.Route('2', true);
	Host.Route('2', false);

	if (!Host.Paused || !Host.Panel.Open())
	{
		throw std::runtime_error("2 key did not open a paused trainer");
	}

	const HWND Panel = GetDlgItem(Host.Window, TrainerDialog);

	if (!Panel || GetParent(Panel) != Host.Window || GetAncestor(Panel, GA_ROOT) != Host.Window ||
		!(GetWindowLongPtrW(Panel, GWL_STYLE) & WS_CHILD))
	{
		throw std::runtime_error("The trainer is not embedded in the game window");
	}

	RECT Placement{};
	GetWindowRect(Host.Window, &Placement);
	SetWindowPos(Host.Window, nullptr, 0, 0, 340, 410, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	SendMessageW(Panel, WM_VSCROLL, SB_PAGEDOWN, 0);
	SendMessageW(Panel, WM_HSCROLL, SB_PAGERIGHT, 0);

	if (GetScrollPos(Panel, SB_VERT) <= 0 || GetScrollPos(Panel, SB_HORZ) <= 0)
	{
		throw std::runtime_error("Missing scroll range on a small game window");
	}

	SetWindowPos(Host.Window, nullptr, 0, 0, 1450, 940, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	RECT Bounds{}, Client{};
	GetClientRect(Host.Window, &Client);
	GetWindowRect(Panel, &Bounds);
	MapWindowPoints(nullptr, Host.Window, reinterpret_cast<POINT*>(&Bounds), 2);

	if (Bounds.left < Host.Area.right && Bounds.right - Bounds.left + 496 <= Client.right)
	{
		throw std::runtime_error("The side panel overlaps the wide game canvas");
	}

	SetWindowPos(Host.Window,
		nullptr,
		0,
		0,
		Placement.right - Placement.left,
		Placement.bottom - Placement.top,
		SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	VerifyBalance(*this, Panel, Scene);
	Host.Log(L"PASS gold increase, decrease, set, signed limit, shop digits, price and slot isolation");
	VerifyPanel(*this, Panel);
	RECT HeadingBox{}, ReturnBox{}, Overlap{};
	GetWindowRect(GetDlgItem(Panel, HeroCaption), &HeadingBox);
	GetWindowRect(GetDlgItem(Panel, IDCANCEL), &ReturnBox);

	if (IntersectRect(&Overlap, &HeadingBox, &ReturnBox))
	{
		throw std::runtime_error("Updated hero caption covers the return button");
	}

	VerifyRecovery(*this, Panel, Combat, Hero);
	Host.Log(L"PASS attack-only rage, energy and mana rates, class isolation, zero, blank, reload and reset");
	VerifyTables(*this, Panel, Combat, Hero);
	Host.Log(
		L"PASS skill prerequisites, cycles, quality, appraisal, shared set effects, scoped resets and button bounds");
	Host.Log(
		L"PASS base stats and bonuses, 0/100% explosion hits, growth, cost, template #011 and individual roll, reload and reset");
	ClickButton(Panel, CombatTab);
	MSG DigitKey{GetDlgItem(Panel, GoldEdit), WM_KEYDOWN, '2', 0};
	Host.ProcessMessage(DigitKey);

	if (!Host.Panel.Open())
	{
		throw std::runtime_error("Numeric 2 toggled the editor within a number");
	}

	MSG Key{GetDlgItem(Panel, GoldEdit), WM_KEYDOWN, VK_ESCAPE, 0};
	Host.ProcessMessage(Key);

	if (Host.Paused || Host.Panel.Open() || IsWindow(Panel))
	{
		throw std::runtime_error("2 key from amount field did not resume gameplay");
	}

	Host.TogglePause();
	Host.Route('2', true);
	Host.Route('2', false);
	const HWND Reopened = GetDlgItem(Host.Window, TrainerDialog);

	if (!Reopened || !Host.Paused)
	{
		throw std::runtime_error("Could not reopen embedded panel");
	}

	Key.wParam = '2';
	Key.hwnd = GetDlgItem(Reopened, InventoryList);
	Host.ProcessMessage(Key);

	if (!Host.Paused || Host.Panel.Open())
	{
		throw std::runtime_error("2 key from a combo changed an existing pause");
	}

	Host.TogglePause();
	Host.Log(
		L"PASS same-window 2 key, pause restoration, 540 definitions, 117 descriptors, +7 -2 points, level, gift, affixes");

	VerifyCombat(*this, Combat, Hero);
	Host.Log(L"PASS received blow, knockback reaction, direct death and lethal attack");
	VerifyControls(*this, Combat, Hero);
	Host.Log(L"PASS directional movement, 4x attack with one arrow, all classes at zero cost, sustained drain");
	VerifyStorage(*this, Hero);
	VerifyQuestGold(*this);
	Host.Log(L"PASS actual quest payments, fixed reward and capped wallet");
	Host.Log(L"PASS range and slot checks, equipped bonus, bag and save round trip");
	Field(Runner, FieldId::GameLoopScene) = Previous;
}
