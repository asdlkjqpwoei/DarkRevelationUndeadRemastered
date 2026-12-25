#include "Behavior.h"
#include "Engine.h"
#include "Symbols.h"

static void ReadCatalog(Engine& GameSession, TrainerPage& Page)
{
	const GameValue Definitions = GameSession.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	const GameValue Names = GameSession.Static(Kind::GameData, Shared::GameDataItemNames);
	const GameValue Descriptors = GameSession.Static(Kind::GameData, Shared::GameDataItemDescriptors);
	const GameValue Scales = GameSession.Static(Kind::ItemAttribute, Shared::ItemAttributeAttributeTypes);

	if (!Definitions || !Names || !Descriptors || !Scales)
	{
		return;
	}

	Page.DefinitionCount = std::min(int(GameSession.Length(Definitions)), int(Page.Definitions.size()));

	for (int Index = 0; Index < Page.DefinitionCount; ++Index)
	{
		const GameValue Definition = GameSession.At(Definitions, Index);

		if (!Definition)
		{
			continue;
		}

		const GameValue NameIndex = GameSession.Field(Definition, FieldId::EquipmentDefinitionItemIndex);

		if (NameIndex < 0 || NameIndex >= GameSession.Length(Names) || !GameSession.At(Names, NameIndex))
		{
			continue;
		}

		const GameValue Entry = GameSession.At(Names, NameIndex);
		const Wide Name = GameSession.ToString(GameSession.Field(Entry, FieldId::ItemGradeDefinitionName));
		const int Level = int(GameSession.Field(Definition, FieldId::EquipmentDefinitionRequiredLevel));
		const int Profession = int(GameSession.Field(Entry, FieldId::ItemGradeDefinitionEquipmentSlot));
		const wchar_t* ClassName = Profession == 0 ? GameText::ReadCatalogLine1
			: Profession == 1                      ? GameText::ReadCatalogLine2
			: Profession == 2                      ? GameText::ReadCatalogLine3
												   : GameText::ReadCatalogLine4;
		Page.Definitions[Index].Weapon = GameSession.Field(Entry, FieldId::ItemGradeDefinitionGradeIndex) == 0;
		Page.Definitions[Index].Step =
			int(GameSession.Field(Definition, FieldId::EquipmentDefinitionIdentificationType));
		swprintf_s(Page.Definitions[Index].Name, GameText::ReadCatalogLine5, Index, Name.c_str(), ClassName, Level);
	}

	Page.DescriptorCount = std::min(int(GameSession.Length(Descriptors)), int(Page.Descriptors.size()));

	for (int Index = 0; Index < Page.DescriptorCount; ++Index)
	{
		const GameValue Descriptor = GameSession.At(Descriptors, Index);

		if (!Descriptor)
		{
			continue;
		}

		TrainerChoice& Choice = Page.Descriptors[Index];
		const Wide Name = GameSession.ToString(GameSession.Field(Descriptor, FieldId::ItemDescriptorName));
		Wide Detail = GameSession.ToString(GameSession.Field(Descriptor, FieldId::ItemDescriptorDescription));
		const size_t At = Detail.find(L"|v");

		if (Index < GameSession.Length(Scales))
		{
			Choice.Scale = int(GameSession.At(Scales, Index));
			Choice.Minimum = int(GameSession.Field(Descriptor, FieldId::ItemDescriptorMinimum));
			Choice.Maximum = int(GameSession.Field(Descriptor, FieldId::ItemDescriptorMaximum));

			if (At != Wide::npos)
			{
				Detail.replace(At, 2, GameText::MapKeyFallback);
			}
		}
		else if (At != Wide::npos)
		{
			continue;
		}

		swprintf_s(Choice.Name, GameText::SkillChoiceFormat, Index, Name.c_str(), Detail.c_str());
	}
}

static GameValue FindEquipment(Engine& Session, int Location)
{
	if (Location < 0 || Location >= 69)
	{
		return 0;
	}

	if (Location < 5)
	{
		return SaveGameLogic::EquippedItem(Session, Location);
	}

	const int Index = Location - 5;
	const GameValue Pages = Session.Static(Kind::SaveGame, Shared::SaveGameBagPages);
	const GameValue Slot = SaveGameLogic::CurrentSlot(Session);
	const GameValue Page = Session.At(Session.At(Pages, Slot), Index / 16);

	if (!BagPageLogic::IsUnlocked(Session, Page))
	{
		return 0;
	}

	return SaveGameLogic::BagItem(Session, Index / 16, Index % 16);
}

static void ReadInventory(Engine& Session, TrainerPage& Page)
{
	for (int Location = 0; Location < 69; ++Location)
	{
		const GameValue Item = FindEquipment(Session, Location);

		if (!Item || EquipmentLogic::IsEmpty(Session, Item))
		{
			continue;
		}

		TrainerItem& Record = Page.Items[Page.ItemCount++];
		Record = TrainerItem{};
		Record.Location = Location;
		Record.Definition = int(Session.Field(Item, FieldId::EquipmentDefinitionIndex));
		Record.Roll =
			int(Session.Field(Item, FieldId::EquipmentBaseValue) - Session.EquipmentRollOrigin(Record.Definition));
		Record.Base = Page.Definitions.at(Record.Definition).Equipment.Base;
		Record.Quality = int(Session.Field(Item, FieldId::EquipmentQuality));
		Record.Details.QualityOverride = int(Session.Field(Item, FieldId::EquipmentQualityOverride));
		Record.Details.Identified = Session.Field(Item, FieldId::EquipmentIdentified) != 0;
		const GameValue Hidden = Session.Field(Item, FieldId::EquipmentHiddenAttributes);

		for (int Index = 0; Index < 4; ++Index)
		{
			Record.Details.Appraisal[Index] = int(Session.At(Hidden, Index));
		}

		const GameValue Set = EquipmentLogic::FindSet(Session, Record.Definition);

		if (Set >= 0)
		{
			const GameValue Entry = Session.At(Session.Static(Kind::GameData, Shared::GameDataAttributes), Set);
			const Wide SetName = Session.ToString(Session.Field(Entry, FieldId::ItemAttributeDefinitionName));
			wcsncpy_s(Record.SetName, SetName.c_str(), _TRUNCATE);
			Record.SetEffect.Index = int(Session.Field(Entry, FieldId::ItemAttributeDefinitionAttributeGroup));
			Record.SetEffect.Amount = int(Session.Field(Entry, FieldId::ItemAttributeDefinitionAmount));
		}

		const Wide Name = Session.ToString(EquipmentLogic::ItemName(Session, Item));
		const int Rank = int(EquipmentLogic::Rank(Session, Item));
		const int Index = Location - 5;
		const Wide Position = Location < 5 ? GameText::ReadInventoryLine1 + std::to_wstring(Location + 1)
										   : GameText::ReadInventoryLine2 + std::to_wstring(Index / 16 + 1) +
				GameText::ReadInventoryLine3 + std::to_wstring(Index % 16 + 1) + GameText::ReadInventoryLine4;
		swprintf_s(
			Record.Name, GameText::EquipmentChoiceFormat, Position.c_str(), Name.c_str(), Rank, Record.Definition);
		const GameValue Attributes = Session.Field(Item, FieldId::EquipmentAttributes);

		for (int Row = 0; Row < 3; ++Row)
		{
			const GameValue Attribute = Session.At(Attributes, Row);
			const int KindIndex = int(Session.Field(Attribute, FieldId::ItemAttributeKind));
			const int Amount = int(Session.Field(Attribute, FieldId::ItemAttributeAmount));
			const int Scale =
				KindIndex >= 0 && KindIndex < Page.DescriptorCount ? Page.Descriptors[KindIndex].Scale : 0;
			Record.Attributes[Row] = {KindIndex, Scale ? Amount / Scale : 0};
		}
	}
}

static Wide ChangeAffixes(Engine& Session, const TrainerPage& Page, const TrainerCommand& Command)
{
	const GameValue Item = FindEquipment(Session, Command.Amount);

	if (!Item || Command.Definition < 0 || Session.Field(Item, FieldId::EquipmentDefinitionIndex) != Command.Definition)
	{
		return GameText::ChangeAffixesLine1;
	}

	if (Command.Action == TrainerAction::SetDetails)
	{
		const ItemDetails& Input = Command.Details;

		if (Input.QualityOverride < 0 || Input.QualityOverride > 5)
		{
			return GameText::InvalidDetails;
		}

		for (int Value : Input.Appraisal)
		{
			if (Value < 0 || Value > INT8_MAX)
			{
				return GameText::InvalidDetails;
			}
		}

		const GameValue Hidden = Session.Field(Item, FieldId::EquipmentHiddenAttributes);

		for (int Index = 0; Index < 4; ++Index)
		{
			Session.At(Hidden, Index) = Input.Appraisal[Index];
		}

		Session.Field(Item, FieldId::EquipmentIdentified) = Input.Identified;
		Session.Field(Item, FieldId::EquipmentQualityOverride) = Input.QualityOverride;
		EquipmentLogic::RefreshQuality(Session, Item);
		return GameText::UpdatedDetails;
	}

	if (Command.Action == TrainerAction::SetRoll)
	{
		const GameValue Origin = Session.EquipmentRollOrigin(Command.Definition);

		if (Command.Roll < 0 || Command.Roll + Origin > INT16_MAX)
		{
			return GameText::ChangeAffixesLine2;
		}

		Session.Field(Item, FieldId::EquipmentBaseValue) = Origin + Command.Roll;
		return GameText::ChangeAffixesLine3;
	}

	const GameValue Attributes = Session.Field(Item, FieldId::EquipmentAttributes);
	std::array<int, 3> Amounts{};

	for (int Row = 0; Row < 3; ++Row)
	{
		const Affix& Input = Command.Attributes[Row];

		if (Input.Index == -1)
		{
			continue;
		}

		if (Input.Index < 0 || Input.Index >= Page.DescriptorCount || !Page.Descriptors[Input.Index].Name[0])
		{
			return GameText::ChangeAffixesLine4;
		}

		const TrainerChoice& Choice = Page.Descriptors[Input.Index];
		const GameValue Previous = Session.At(Attributes, Row);
		const int Original = int(Session.Field(Previous, FieldId::ItemAttributeAmount));

		if (Session.Field(Previous, FieldId::ItemAttributeKind) == Input.Index &&
			(!Choice.Scale || Original / Choice.Scale == Input.Amount))
		{
			// Keep hidden fractional precision when the user edits a different row.
			Amounts[Row] = Original;
			continue;
		}

		if (Choice.Scale && (Input.Amount < Choice.Minimum || Input.Amount > Choice.Maximum))
		{
			return GameText::ChangeAffixesLine5 + std::to_wstring(Row + 1) + GameText::ChangeAffixesLine6 +
				std::to_wstring(Choice.Minimum) + GameText::ChangeAffixesLine7 + std::to_wstring(Choice.Maximum) +
				GameText::ChangeAffixesLine8;
		}

		Amounts[Row] = Input.Amount * Choice.Scale;
	}

	for (int Row = 0; Row < 3; ++Row)
	{
		const GameValue Attribute = Session.At(Attributes, Row);
		Session.Field(Attribute, FieldId::ItemAttributeKind) = Command.Attributes[Row].Index;
		Session.Field(Attribute, FieldId::ItemAttributeAmount) = Amounts[Row];
	}

	EquipmentLogic::RefreshQuality(Session, Item);

	return GameText::ChangeAffixesLine9;
}

// The backpack and shops cache their digit sprites. A potion price uses the same widget as the balance.
static void RefreshBalances(Engine& Session, GameValue Parent, GameValue Balance, GameValue Price = 0)
{
	if (!Session.Is(Parent, Kind::WidgetGroup) || !Session.Field(Parent, FieldId::WidgetGroupChildren))
	{
		return;
	}

	if (Session.Is(Parent, Kind::PotionShop))
	{
		Price = Session.Field(Parent, FieldId::PotionShopPrice);
	}

	const GameValue Count = WidgetGroupLogic::ChildCount(Session, Parent);

	for (GameValue Index = 0; Index < Count; ++Index)
	{
		const GameValue Child = WidgetGroupLogic::ChildAt(Session, Parent, Index);

		if (Child != Price && Session.Is(Child, Kind::GoldDisplay))
		{
			GoldDisplayLogic::SetAmount(Session, Child, Balance);
		}
		else if (Session.Is(Child, Kind::WidgetGroup))
		{
			RefreshBalances(Session, Child, Balance, Price);
		}
	}
}

static Wide ChangeGold(Engine& Session, const TrainerCommand& Command, GameValue Scene)
{
	const GameValue Current = SaveGameLogic::Gold(Session);
	const GameValue Balance = Command.Action == TrainerAction::SetGold ? Command.Amount : Current + Command.Amount;

	if (Balance < 0 || Balance > INT32_MAX)
	{
		return Balance < 0 ? GameText::ChangeGoldLine1 : GameText::ChangeGoldLine2;
	}

	if (Balance > Current)
	{
		SaveGameLogic::AddGold(Session, Balance - Current);
	}
	else if (Balance < Current)
	{
		SaveGameLogic::SpendGold(Session, Current - Balance);
	}

	RefreshBalances(Session, Scene, Balance);
	return GameText::ChangeGoldLine3 + std::to_wstring(Balance) + GameText::SentenceEnd;
}

static Wide ApplyEdit(
	Engine& Session, const TrainerPage& Page, const TrainerCommand& Command, GameValue Hero, GameValue Actor)
{
	GameValue& Points = Session.Field(Hero, FieldId::HeroStatsSkillPoints);
	const GameValue Level = Session.Field(Hero, FieldId::HeroStatsLevel);

	switch (Command.Action)
	{
		case TrainerAction::AbilityPoints:
		{
			GameValue& Remaining = Session.Field(Hero, FieldId::HeroStatsAttributePoints);

			if (!Command.Amount || Remaining + Command.Amount < 0 ||
				Remaining + Command.Amount >
					INT16_MAX - Gameplay::AttributePointsPerLevel * (CombatRules::HeroLevelCap - Level))
			{
				return GameText::ApplyEditLine1;
			}

			Remaining += Command.Amount;
			return GameText::ApplyEditLine2;
		}
		case TrainerAction::Points:
		{
			if (!Command.Amount || Points + Command.Amount < 0 ||
				Points + Command.Amount >
					INT16_MAX - Gameplay::SkillPointsPerLevel * (CombatRules::HeroLevelCap - Level))
			{
				return GameText::ApplyEditLine3;
			}

			Points += Command.Amount;
			return GameText::ApplyEditLine4;
		}
		case TrainerAction::Level:
		{
			if (Level >= CombatRules::HeroLevelCap || Points >= 32767)
			{
				return GameText::ApplyEditLine5;
			}

			if (Actor && Behavior::CombatantHealth(Session, Actor) <= 0)
			{
				return GameText::ApplyEditLine6;
			}

			Session.Field(Hero, FieldId::HeroStatsExperience) = 0;

			if (Actor)
			{
				Behavior::HeroActorAddLevelUpEffect(Session, Actor);
			}
			else
			{
				HeroStatsLogic::LevelUp(Session, Hero);
				HeroStatsLogic::Recalculate(Session, Hero);
			}

			return GameText::ApplyEditLine7;
		}
		case TrainerAction::Give:
		{
			const int Index = Command.Definition;

			if (Index < 0 || Index >= Page.DefinitionCount || !Page.Definitions[Index].Name[0])
			{
				return GameText::ApplyEditLine8;
			}

			const GameValue Equipment = Session.New(Kind::Equipment);
			EquipmentLogic::RollEquipmentInstance(Session, Equipment, Index);

			if (!SaveGameLogic::AddToBag(Session, Equipment))
			{
				return GameText::ApplyEditLine9;
			}

			return GameText::ApplyEditLine10 + Wide(Page.Definitions[Index].Name);
		}
		case TrainerAction::SetDetails:
		{
			return ChangeAffixes(Session, Page, Command);
		}
		case TrainerAction::SetRoll:
		{
			return ChangeAffixes(Session, Page, Command);
		}
		case TrainerAction::Edit:
		{
			return ChangeAffixes(Session, Page, Command);
		}
		default:
		{
			return GameText::ApplyEditLine11;
		}
	}
}

static void RefreshHeroWidgets(Engine& Session, GameValue Parent, GameValue Hero)
{
	if (Session.Is(Parent, Kind::ItemSummary))
	{
		ItemSummaryLogic::SetItem(Session, Parent, ItemCellLogic::Item(Session, Parent));
		return;
	}

	if (!Session.Is(Parent, Kind::WidgetGroup) || !Session.Field(Parent, FieldId::WidgetGroupChildren))
	{
		return;
	}

	if (Session.Is(Parent, Kind::SkillCostLabel))
	{
		const GameValue Skill = Session.Field(Parent, FieldId::SkillLabelHeroSkill);

		if (Skill)
		{
			SkillCostLabelLogic::SetSkill(Session, Parent, Skill);
		}

		return;
	}

	if (Session.Is(Parent, Kind::HeroStatus))
	{
		HeroLevelBarLogic::SetHero(Session, Session.Field(Parent, FieldId::HeroStatusHeroLevelBar), Hero);
		UpgradeStatsLogic::SetHero(Session, Session.Field(Parent, FieldId::HeroStatusUpgradeStats), Hero);
		HeroRecordPanelLogic::BuildHeroRecordPanel(
			Session, Session.Field(Parent, FieldId::HeroStatusHeroRecordPanel), Hero);
		return;
	}

	const GameValue Count = WidgetGroupLogic::ChildCount(Session, Parent);

	for (GameValue Index = 0; Index < Count; ++Index)
	{
		RefreshHeroWidgets(Session, WidgetGroupLogic::ChildAt(Session, Parent, Index), Hero);
	}
}

void Engine::ManageHero(TrainerPage& Page, const TrainerCommand& Command)
{
	Page.ItemCount = 0;
	Page.DefinitionCount = 0;
	Page.DescriptorCount = 0;
	Page.Level = 0;
	Page.Points = 0;
	Page.Gold = 0;
	Wide Status;

	if (Command.Action == TrainerAction::Options)
	{
		const TrainerOptions& Input = Command.Options;

		if ((Input.Invulnerable & ~1) || (Input.FreeSkills & ~1) || (Input.Lethal & ~1) || Input.AttackBonus < 0 ||
			Input.AttackBonus > 300 || Input.MovementBonus < 0 || Input.MovementBonus > 300 || Input.CastBonus < 0 ||
			Input.CastBonus > 300)
		{
			Status = GameText::EngineManageHeroLine1;
		}
		else
		{
			Assistance = Input;
			CastRemainder = AttackRemainder = MovementRemainder = HorizontalRemainder = VerticalRemainder = 0;
			Status = GameText::EngineManageHeroLine2;
		}
	}

	Page.Options = Assistance;
	const GameValue Scene = Runner ? Field(Runner, FieldId::GameLoopScene) : 0;
	const bool Battle = Is(Scene, Kind::BattleScene);

	if (!Battle && !Is(Scene, Kind::TownScene) && !Is(Scene, Kind::WorldScene))
	{
		wcscpy_s(Page.Hero, GameText::EngineManageHeroLine3);
		wcscpy_s(Page.Status, Status.empty() ? GameText::EngineManageHeroLine4 : Status.c_str());
		return;
	}

	const GameValue Combat = Battle ? Field(Scene, FieldId::BattleSceneCombat) : 0;
	const GameValue Actor = Combat ? Field(Combat, FieldId::CombatHero) : 0;
	const GameValue Hero = SaveGameLogic::CurrentHero(*this);

	if (!Hero || (Battle && (!Actor || Field(Actor, FieldId::HeroActorStats) != Hero)))
	{
		wcscpy_s(Page.Hero, GameText::EngineManageHeroLine5);
		wcscpy_s(Page.Status, Status.empty() ? GameText::EngineManageHeroLine6 : Status.c_str());
		return;
	}

	if (Command.Action >= TrainerAction::SetHeroBase)
	{
		if (Command.Action == TrainerAction::SetBonus || Command.Action == TrainerAction::ResetBonus)
		{
			const GameValue Item = FindEquipment(*this, Command.Amount);

			if (!Item || Field(Item, FieldId::EquipmentDefinitionIndex) != Command.Definition)
			{
				Status = GameText::ChangeAffixesLine1;
			}
		}

		if (Status.empty())
		{
			Status = ChangeTables(Command, Hero);
		}
	}

	ReadCatalog(*this, Page);

	if (Status.empty())
	{
		Status = Command.Action == TrainerAction::AdjustGold || Command.Action == TrainerAction::SetGold
			? ChangeGold(*this, Command, Scene)
			: ApplyEdit(*this, Page, Command, Hero, Actor);
	}

	if (Command.Action == TrainerAction::Level || Command.Action == TrainerAction::Edit ||
		Command.Action == TrainerAction::AbilityPoints || Command.Action >= TrainerAction::SetRoll)
	{
		HeroStatsLogic::Recalculate(*this, Hero);

		if (Actor)
		{
			GameValue& Life = Field(Actor, FieldId::CombatantHealth);
			GameValue& Resource = Field(Actor, FieldId::HeroActorResource);
			Life = std::min(Life, Field(Hero, FieldId::HeroStatsMaxHealth));
			Resource = std::min(Resource, Field(Hero, FieldId::HeroStatsMaxResource));
		}

		RefreshHeroWidgets(*this, Scene, Hero);
	}

	if (TableError && Command.Action == TrainerAction::Refresh)
	{
		Status = GameText::EngineManageHeroLine7;
	}

	ReadTables(Page, Hero);
	Page.AbilityPoints = int(Field(Hero, FieldId::HeroStatsAttributePoints));
	Page.Gold = int(SaveGameLogic::Gold(*this));
	Page.Points = int(Field(Hero, FieldId::HeroStatsSkillPoints));
	Page.Level = int(Field(Hero, FieldId::HeroStatsLevel));
	const int Profession = int(Field(Hero, FieldId::HeroStatsClassIndex));
	const wchar_t* Name = Profession == 0 ? GameText::ReadCatalogLine1
		: Profession == 1                 ? GameText::ReadCatalogLine2
										  : GameText::ReadCatalogLine3;
	swprintf_s(Page.Hero, GameText::EngineManageHeroLine8, Name, Page.Level, Page.Points, Page.AbilityPoints);
	wcsncpy_s(Page.Status, Status.c_str(), _TRUNCATE);
	ReadInventory(*this, Page);
}

void Engine::AdvanceHeroAnimation(GameValue Actor)
{
	const GameValue Action = Field(Actor, FieldId::AnimatedSpriteAction);
	const bool Combo = Action >= 5 && Action <= 7 && Is(Actor, Kind::RageHero);
	int Steps = 1;

	if (Action == 1)
	{
		const int Bonus = int(Behavior::HeroActorHorizontalBonus(*this, Actor));
		const int Base = Rendering::WalkingReferenceSpeed + Bonus;
		const int Speed = int(BattleSpriteLogic::GetMoveSpeed(*this, Actor)) + Bonus;
		MovementRemainder += Speed * (100 + Assistance.MovementBonus);
		Steps = MovementRemainder / (100 * Base);
		MovementRemainder %= 100 * Base;
	}
	else if (Action == 2 || Combo)
	{
		AttackRemainder += Assistance.AttackBonus;
		Steps += AttackRemainder / 100;
		AttackRemainder %= 100;
	}
	else if ((Is(Actor, Kind::RageHero) && Action >= 8 && Action <= 15) ||
		(Is(Actor, Kind::EnergyHero) && Action >= 5 && Action <= 6) ||
		(Is(Actor, Kind::ManaHero) && Action >= 5 && Action <= 11))
	{
		CastRemainder += Assistance.CastBonus;
		Steps += CastRemainder / 100;
		CastRemainder %= 100;
	}

	for (int Index = 0; Index < Steps; ++Index)
	{
		const bool Last = Steps > 1 && AnimatedSpriteLogic::IsLastFrame(*this, Actor) != 0;
		AnimatedSpriteLogic::Tick(*this, Actor);
		// Preserve the input window for chained strikes and dispatch each frame callback exactly once.
		if (Index + 1 < Steps &&
			(Field(Actor, FieldId::AnimatedSpriteAction) != Action ||
				(!Last && Combo && Action != 7 && AnimatedSpriteLogic::IsLastFrame(*this, Actor))))
		{
			break;
		}
	}
}

GameValue Engine::MoveDistance(GameValue Distance, bool Horizontal)
{
	int& Fraction = Horizontal ? HorizontalRemainder : VerticalRemainder;
	const GameValue Extra = Distance * Assistance.MovementBonus + Fraction;
	Fraction = int(Extra % 100);
	return Distance + Extra / 100;
}
