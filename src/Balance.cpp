#include "Behavior.h"
#include "Desktop.h"
#include "Symbols.h"
#include <sstream>

static constexpr std::array<int, 9> BaseFields = {FieldId::HeroStatsBaseHealth,
	FieldId::HeroStatsMaxResource,
	FieldId::HeroStatsBaseAttack,
	FieldId::HeroStatsBaseDefense,
	FieldId::HeroStatsBaseCriticalChance,
	FieldId::HeroStatsBaseEvasion,
	FieldId::HeroStatsFireResistance,
	FieldId::HeroStatsIceResistance,
	FieldId::HeroStatsLightningResistance};
static constexpr std::array<int, 9> TotalFields = {FieldId::HeroStatsMaxHealth,
	FieldId::HeroStatsMaxResource,
	FieldId::HeroStatsAttackPower,
	FieldId::HeroStatsDefensePower,
	FieldId::HeroStatsCriticalChance,
	FieldId::HeroStatsEvasion,
	FieldId::HeroStatsFireResistance,
	FieldId::HeroStatsIceResistance,
	FieldId::HeroStatsLightningResistance};

void Engine::ApplyHeroBase(GameValue Stats)
{
	const int Profession = int(Field(Stats, FieldId::HeroStatsClassIndex));

	if (!TablesLoaded || Profession < 0 || Profession >= int(Adjusted.Heroes.size()))
	{
		return;
	}

	const HeroRule& Rule = Adjusted.Heroes[Profession];

	for (size_t Index = 0; Index < BaseFields.size(); ++Index)
	{
		const int Override = Rule.Overrides[Index];

		if (Override < 0)
		{
			continue;
		}

		GameValue& Base = Field(Stats, BaseFields[Index]);
		// Resistance fields already include worn equipment. Other fields are consumed before bonuses.
		Base = (Index < 6 ? 0 : Base) + GameValue(Override) * (Index < 4 ? 10000 : 100);
	}
}

int Engine::Effect(const SkillParameter& Parameter) const
{
	return TablesLoaded ? Adjusted.Skills[Parameter.Skill].Fixed[Parameter.Column] : Parameter.Default;
}

GameValue Engine::EquipmentRollOrigin(GameValue Definition)
{
	if (TablesLoaded)
	{
		return OriginalRollBases.at(Definition);
	}

	return Field(At(Static(Kind::GameData, Shared::GameDataEquipmentDefinitions), Definition),
		FieldId::EquipmentDefinitionBaseMagnitude);
}

static bool ValidHero(const HeroRule& Rule)
{
	for (int Attribute : Rule.Attributes)
	{
		if (Attribute < 1 || Attribute > 999)
		{
			return false;
		}
	}

	for (int Index = 0; Index < 9; ++Index)
	{
		const int Override = Rule.Overrides[Index];

		if (Override < -1 || Override > (Index < 4 ? 32767 : 100) || (Index < 2 && !Override))
		{
			return false;
		}
	}

	return Rule.Recovery >= -1 && Rule.Recovery <= 32767;
}

static bool ValidEquipment(const EquipmentRule& Rule)
{
	return Rule.Base >= 0 && Rule.Base <= 32767 && Rule.Level >= 1 && Rule.Level <= 99 && Rule.Price >= 0 &&
		Rule.Price <= 10000000;
}

static bool ValidSkill(const SkillRule& Rule, int Definition)
{
	for (const SkillParameter& Parameter : SkillEffects::Entries)
	{
		if (Parameter.Skill == Definition &&
			(Rule.Fixed[Parameter.Column] < Parameter.Minimum || Rule.Fixed[Parameter.Column] > Parameter.Maximum))
		{
			return false;
		}
	}

	if (Rule.Level < 1 || Rule.Level > 99 || Rule.Cost < 0 || Rule.Cost > 9999 || Rule.Growth < 0 || Rule.Growth > 999)
	{
		return false;
	}

	for (int Channel = 0; Channel < Rule.Channels; ++Channel)
	{
		for (int Level = 1; Level < 24; ++Level)
		{
			const int Effect = Rule.Curves[Channel][Level];

			if (Effect < 0 || Effect > 32767 || (Definition == 26 && !Channel && (Effect < 1 || Effect > 30)))
			{
				return false;
			}
		}
	}

	return true;
}

static bool ValidPrerequisites(const BalanceTables& Tables)
{
	for (int Index = 0; Index < int(Tables.Skills.size()); ++Index)
	{
		int Current = Index;

		for (int Depth = 0; Current != -1; ++Depth)
		{
			if (Depth >= 10 || Current < 0 || Current >= int(Tables.Skills.size()) || Current / 10 != Index / 10)
			{
				return false;
			}

			const SkillRule& Rule = Tables.Skills[Current];
			Current = Rule.Prerequisite;

			if (Current == -1 ? Rule.PrerequisiteLevel != 0 : Rule.PrerequisiteLevel < 1 || Rule.PrerequisiteLevel > 15)
			{
				return false;
			}
		}
	}

	return true;
}

static bool WriteTables(const Path& Folder, const BalanceTables& Standard, const BalanceTables& Tables)
{
	const Path Temp = Folder / L"TableEdits.tmp";
	std::ofstream Output(Temp, std::ios::trunc);
	Output << "Version: 1\n";

	for (size_t Index = 0; Index < Tables.Heroes.size(); ++Index)
	{
		const HeroRule& Rule = Tables.Heroes[Index];

		if (Rule == Standard.Heroes[Index])
		{
			continue;
		}

		Output << "Hero" << Index << ": [";

		for (int Attribute : Rule.Attributes)
		{
			Output << Attribute << ", ";
		}

		for (size_t Row = 0; Row < Rule.Overrides.size(); ++Row)
		{
			Output << (Row ? ", " : "") << Rule.Overrides[Row];
		}

		if (Rule.Recovery >= 0)
		{
			Output << ", " << Rule.Recovery;
		}

		Output << "]\n";
	}

	for (size_t Index = 0; Index < Tables.Equipment.size(); ++Index)
	{
		const EquipmentRule& Rule = Tables.Equipment[Index];

		if (Rule == Standard.Equipment[Index])
		{
			continue;
		}

		Output << "Item" << Index << ": [" << Rule.Base << ", " << Rule.Level << ", " << Rule.Price << "]\n";
	}

	for (size_t Index = 0; Index < Tables.SetEffects.size(); ++Index)
	{
		if (Tables.SetEffects[Index] != Standard.SetEffects[Index])
		{
			const Affix& Bonus = Tables.SetEffects[Index];
			Output << "Set" << Index << ": [" << Bonus.Index << ", " << Bonus.Amount << "]\n";
		}
	}

	for (size_t Index = 0; Index < Tables.Skills.size(); ++Index)
	{
		const SkillRule& Rule = Tables.Skills[Index];

		if (Rule == Standard.Skills[Index])
		{
			continue;
		}

		Output << "Skill" << Index << ": [" << Rule.Level << ", " << Rule.Cost << ", " << Rule.Growth;

		for (int Channel = 0; Channel < Rule.Channels; ++Channel)
		{
			for (int Level = 1; Level < 24; ++Level)
			{
				Output << ", " << Rule.Curves[Channel][Level];
			}
		}

		Output << ", " << Rule.Fixed[0] << ", " << Rule.Fixed[1] << ", " << Rule.Prerequisite << ", "
			   << Rule.PrerequisiteLevel << "]\n";
	}

	Output.close();
	return Output &&
		MoveFileExW(
			Temp.c_str(), (Folder / L"TableEdits.yaml").c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
}

static bool ValidSetEffect(Engine& Session, const Affix& Effect)
{
	if (Effect.Index >= 108 && Effect.Index <= 116)
	{
		return Effect.Amount == 0;
	}

	const GameValue Types = Session.Static(Kind::ItemAttribute, Shared::ItemAttributeAttributeTypes);

	if (Effect.Index < 0 || Effect.Index >= Session.Length(Types))
	{
		return false;
	}

	const GameValue Descriptors = Session.Static(Kind::GameData, Shared::GameDataItemDescriptors);
	const GameValue Entry = Session.At(Descriptors, Effect.Index);
	return Effect.Amount >= Session.Field(Entry, FieldId::ItemDescriptorMinimum) &&
		Effect.Amount <= Session.Field(Entry, FieldId::ItemDescriptorMaximum);
}

static bool ParseTables(Engine& Session, std::istream& Input, BalanceTables& Tables)
{
	std::string Line;

	if (!std::getline(Input, Line) || Line != "Version: 1")
	{
		return false;
	}

	std::set<std::string> Seen;

	while (std::getline(Input, Line))
	{
		if (Line.empty() || Line.front() == '#')
		{
			continue;
		}

		const size_t Colon = Line.find(": [");

		if (Colon == std::string::npos || Line.back() != ']' || Line.size() > 512)
		{
			return false;
		}

		const std::string Key = Line.substr(0, Colon);

		if (!Seen.insert(Key).second)
		{
			return false;
		}

		const size_t Digit = Key.find_first_of("0123456789");

		if (Digit == std::string::npos)
		{
			return false;
		}

		std::istringstream Identity(Key.substr(Digit));
		size_t Index = 0;

		if (!(Identity >> Index) || !Identity.eof())
		{
			return false;
		}

		const std::string Category = Key.substr(0, Digit);
		std::string Sequence = Line.substr(Colon + 3, Line.size() - Colon - 4);
		std::replace(Sequence.begin(), Sequence.end(), ',', ' ');
		std::istringstream Row(Sequence);

		if (Category == "Hero" && Index < Tables.Heroes.size())
		{
			HeroRule& Rule = Tables.Heroes[Index];

			for (int& Attribute : Rule.Attributes)
			{
				Row >> Attribute;
			}

			for (int& Override : Rule.Overrides)
			{
				Row >> Override;
			}

			// Older profile rows end after the nine stat overrides.
			if (!Row.eof() && !(Row >> std::ws).eof())
			{
				Row >> Rule.Recovery;
			}

			if (!ValidHero(Rule))
			{
				return false;
			}
		}
		else if (Category == "Item" && Index < Tables.Equipment.size())
		{
			EquipmentRule& Rule = Tables.Equipment[Index];
			Row >> Rule.Base >> Rule.Level >> Rule.Price;

			if (!ValidEquipment(Rule))
			{
				return false;
			}
		}
		else if (Category == "Set" && Index < Tables.SetEffects.size())
		{
			Affix& Effect = Tables.SetEffects[Index];
			Row >> Effect.Index >> Effect.Amount;

			if (!ValidSetEffect(Session, Effect))
			{
				return false;
			}
		}
		else if (Category == "Skill" && Index < Tables.Skills.size())
		{
			SkillRule& Rule = Tables.Skills[Index];
			Row >> Rule.Level >> Rule.Cost >> Rule.Growth;

			for (int Channel = 0; Channel < Rule.Channels; ++Channel)
			{
				for (int Level = 1; Level < 24; ++Level)
				{
					Row >> Rule.Curves[Channel][Level];
				}
			}

			if (!Row.eof())
			{
				Row >> Rule.Fixed[0] >> Rule.Fixed[1];
			}

			if (!Row.eof())
			{
				Row >> Rule.Prerequisite >> Rule.PrerequisiteLevel;
			}

			if (!ValidSkill(Rule, int(Index)))
			{
				return false;
			}
		}
		else
		{
			return false;
		}

		if (!Row || !(Row >> std::ws).eof())
		{
			return false;
		}
	}

	return Input.eof() && ValidPrerequisites(Tables);
}

static GameValue GrowthValues(Engine& Session, int Skill, int Channel)
{
	const GameValue Channels = Session.At(Session.Static(Kind::HeroSkill, Shared::HeroSkillGrowthTable), Skill);
	const GameValue Curve =
		Session.At(Session.Static(Kind::GameData, Shared::GameDataSkillGrowths), Session.At(Channels, Channel));
	return Session.Field(Curve, FieldId::SkillGrowthValues);
}

void Engine::LoadTables()
{
	const GameValue Classes = Static(Kind::GameData, Shared::HeroClasses);
	const GameValue Definitions = Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	const GameValue Skills = Static(Kind::GameData, Shared::GameDataSkillDefinitions);

	if (!TablesLoaded)
	{
		for (int Profession = 0; Profession < int(Standard.Heroes.size()); ++Profession)
		{
			const GameValue Attributes = Field(At(Classes, Profession), FieldId::HeroDefinitionBaseAttributes);

			for (int Index = 0; Index < 4; ++Index)
			{
				Standard.Heroes[Profession].Attributes[Index] = int(At(Attributes, Index));
			}
		}

		for (int Index = 0; Index < int(Standard.Equipment.size()); ++Index)
		{
			const GameValue Definition = At(Definitions, Index);
			Standard.Equipment[Index] = {int(Field(Definition, FieldId::EquipmentDefinitionBaseMagnitude)),
				int(Field(Definition, FieldId::EquipmentDefinitionRequiredLevel)),
				int(Field(Definition, FieldId::EquipmentDefinitionPrice))};
		}

		const GameValue Sets = Static(Kind::GameData, Shared::GameDataAttributes);

		for (int Index = 0; Index < int(Standard.SetEffects.size()); ++Index)
		{
			Standard.SetEffects[Index].Index =
				int(Field(At(Sets, Index), FieldId::ItemAttributeDefinitionAttributeGroup));
		}

		for (int Index = 0; Index < int(Standard.Skills.size()); ++Index)
		{
			const GameValue Skill = At(Skills, Index);
			SkillRule& Rule = Standard.Skills[Index];
			Rule.Level = int(Field(Skill, FieldId::SkillDefinitionRequiredLevel));
			Rule.Prerequisite = int(Field(Skill, FieldId::SkillDefinitionPrerequisite));
			Rule.PrerequisiteLevel = int(Field(Skill, FieldId::SkillDefinitionPrerequisiteLevel));
			Rule.Cost = int(Field(Skill, FieldId::SkillDefinitionBaseValue));
			Rule.Growth = int(Field(Skill, FieldId::SkillDefinitionGrowth));
			Rule.Channels = int(Length(At(Static(Kind::HeroSkill, Shared::HeroSkillGrowthTable), Index)));

			for (int Channel = 0; Channel < Rule.Channels; ++Channel)
			{
				const GameValue Curve = GrowthValues(*this, Index, Channel);

				for (int Level = 1; Level < 24; ++Level)
				{
					Rule.Curves.at(Channel)[Level] = int(At(Curve, Level));
				}
			}
		}

		for (const SkillParameter& Parameter : SkillEffects::Entries)
		{
			Standard.Skills[Parameter.Skill].Fixed[Parameter.Column] = Parameter.Default;
		}

		for (size_t Index = 0; Index < OriginalRollBases.size(); ++Index)
		{
			OriginalRollBases[Index] = Standard.Equipment[Index].Base;
		}

		std::istringstream BuiltIn(Gameplay::Defaults);

		if (!ParseTables(*this, BuiltIn, Standard))
		{
			throw std::runtime_error(Diagnostic::InvalidBalanceYaml);
		}

		TablesLoaded = true;
	}

	BalanceTables Candidate = Standard;
	const Path File = Host.Folder() / L"TableEdits.yaml";
	std::ifstream Input(File);
	TableError = Input
		? !ParseTables(*this, Input, Candidate)
		: GetFileAttributesW(File.c_str()) != INVALID_FILE_ATTRIBUTES || GetLastError() != ERROR_FILE_NOT_FOUND;
	ApplyTables(TableError ? Standard : Candidate);
}

GameValue Engine::RecoveryOverride(int Profession) const
{
	const int Amount = TablesLoaded ? Adjusted.Heroes.at(Profession).Recovery : -1;

	if (Amount < 0)
	{
		return -1;
	}

	const GameValue Units = GameValue(Amount) * CombatUnits::BasisPoints;
	return Profession == 0 ? Units : Units * Timing::WorldStepMs / 1000;
}

void Engine::ApplyTables(const BalanceTables& Tables)
{
	Adjusted = Tables;

	for (int Profession = 0; Profession < int(Tables.Heroes.size()); ++Profession)
	{
		const GameValue Attributes =
			Field(At(Static(Kind::GameData, Shared::HeroClasses), Profession), FieldId::HeroDefinitionBaseAttributes);

		for (int Index = 0; Index < 4; ++Index)
		{
			At(Attributes, Index) = Tables.Heroes[Profession].Attributes[Index];
		}
	}

	for (int Index = 0; Index < int(Tables.Equipment.size()); ++Index)
	{
		const GameValue Definition = At(Static(Kind::GameData, Shared::GameDataEquipmentDefinitions), Index);
		const EquipmentRule& Rule = Tables.Equipment[Index];
		Field(Definition, FieldId::EquipmentDefinitionBaseMagnitude) = Rule.Base;
		Field(Definition, FieldId::EquipmentDefinitionRequiredLevel) = Rule.Level;
		Field(Definition, FieldId::EquipmentDefinitionPrice) = Rule.Price;
	}

	const GameValue Sets = Static(Kind::GameData, Shared::GameDataAttributes);

	for (int Index = 0; Index < int(Tables.SetEffects.size()); ++Index)
	{
		const GameValue Set = At(Sets, Index);
		Field(Set, FieldId::ItemAttributeDefinitionAttributeGroup) = Tables.SetEffects[Index].Index;
		Field(Set, FieldId::ItemAttributeDefinitionAmount) = Tables.SetEffects[Index].Amount;
	}

	for (int Index = 0; Index < int(Tables.Skills.size()); ++Index)
	{
		const GameValue Skill = At(Static(Kind::GameData, Shared::GameDataSkillDefinitions), Index);
		const SkillRule& Rule = Tables.Skills[Index];

		if (SkillEffects::Descriptions[Index])
		{
			Wide Description = SkillEffects::Descriptions[Index];

			for (int Column = 0; Column < 2; ++Column)
			{
				const size_t Position = Description.find(Column ? L"@1" : L"@0");

				if (Position != Wide::npos)
				{
					Description.replace(Position, 2, std::to_wstring(Rule.Fixed[Column]));
				}
			}

			Field(Skill, FieldId::SkillDefinitionDescription) = String(Description);
		}

		Field(Skill, FieldId::SkillDefinitionRequiredLevel) = Rule.Level;
		Field(Skill, FieldId::SkillDefinitionPrerequisite) = Rule.Prerequisite;
		Field(Skill, FieldId::SkillDefinitionPrerequisiteLevel) = Rule.PrerequisiteLevel;
		Field(Skill, FieldId::SkillDefinitionBaseValue) = Rule.Cost;
		Field(Skill, FieldId::SkillDefinitionGrowth) = Rule.Growth;

		for (int Channel = 0; Channel < Rule.Channels; ++Channel)
		{
			const GameValue Curve = GrowthValues(*this, Index, Channel);

			for (int Level = 1; Level < 24; ++Level)
			{
				At(Curve, Level) = Rule.Curves[Channel][Level];
			}
		}
	}
}

Wide Engine::ChangeTables(const TrainerCommand& Command, GameValue Hero)
{
	if (!TablesLoaded || TableError)
	{
		return GameText::EngineChangeTablesLine1;
	}

	BalanceTables Candidate = Adjusted;
	const int Profession = int(Field(Hero, FieldId::HeroStatsClassIndex));
	const int Index = Command.Definition;
	GameValue Learned = 0;

	if (Command.Action == TrainerAction::ResetAllSkills)
	{
		Candidate.Skills = Standard.Skills;
	}
	else if (Command.Action == TrainerAction::ResetAllEquipment)
	{
		Candidate.Equipment = Standard.Equipment;
		Candidate.SetEffects = Standard.SetEffects;
	}
	else if (Command.Action == TrainerAction::SetBonus || Command.Action == TrainerAction::ResetBonus)
	{
		const int Set = int(EquipmentLogic::FindSet(*this, Index));

		if (Set < 0 || Set >= int(Candidate.SetEffects.size()) || Index >= int(Candidate.Equipment.size()) ||
			(Command.Action == TrainerAction::SetBonus && !ValidSetEffect(*this, Command.SetEffect)))
		{
			return GameText::InvalidSetEffect;
		}

		Candidate.SetEffects[Set] =
			Command.Action == TrainerAction::ResetBonus ? Standard.SetEffects[Set] : Command.SetEffect;
	}
	else if (Command.Action == TrainerAction::SetHeroBase || Command.Action == TrainerAction::ResetHeroBase)
	{
		HeroRule& Rule = Candidate.Heroes.at(Profession);
		Rule = Command.Action == TrainerAction::ResetHeroBase ? Standard.Heroes[Profession] : Command.HeroBase;

		if (!ValidHero(Rule))
		{
			return GameText::EngineChangeTablesLine2;
		}
	}
	else if (Command.Action == TrainerAction::SetEquipment || Command.Action == TrainerAction::ResetEquipment)
	{
		if (Index < 0 || Index >= int(Candidate.Equipment.size()))
		{
			return GameText::ChooseEquipment;
		}

		EquipmentRule& Rule = Candidate.Equipment[Index];
		Rule = Command.Action == TrainerAction::ResetEquipment ? Standard.Equipment[Index] : Command.Equipment;

		if (!ValidEquipment(Rule))
		{
			return GameText::InvalidEquipmentRule;
		}
	}
	else
	{
		if (Index < 0 || Index >= 10)
		{
			return GameText::ChooseClassSkill;
		}

		const GameValue Slot = SaveGameLogic::ReadSlotSkill(*this, Index);
		const int Skill = int(Field(Slot, FieldId::HeroSkillSkillIndex));
		SkillRule& Rule = Candidate.Skills.at(Skill);

		if (Command.Action == TrainerAction::ResetSkill)
		{
			Rule = Standard.Skills[Skill];
		}
		else
		{
			if (Command.Rank < 0 || Command.Rank > 15 || Command.CurveLevel < 1 || Command.CurveLevel > 23)
			{
				return GameText::InvalidSkillRank;
			}

			Learned = Slot;
			Rule.Fixed = Command.Skill.Fixed;
			Rule.Level = Command.Skill.Level;
			Rule.Prerequisite = Command.Skill.Prerequisite;
			Rule.PrerequisiteLevel = Command.Skill.PrerequisiteLevel;
			Rule.Cost = Command.Skill.Cost;
			Rule.Growth = Command.Skill.Growth;

			for (int Channel = 0; Channel < Rule.Channels; ++Channel)
			{
				Rule.Curves[Channel][Command.CurveLevel] = Command.Effects[Channel];
			}

			for (const SkillParameter& Parameter : SkillEffects::Entries)
			{
				const int Input = Rule.Fixed[Parameter.Column];

				if (Parameter.Skill == Skill && (Input < Parameter.Minimum || Input > Parameter.Maximum))
				{
					return Wide(Parameter.Label) + GameText::WideLine1 + std::to_wstring(Parameter.Minimum) +
						GameText::NumericRange + std::to_wstring(Parameter.Maximum);
				}
			}

			if (!ValidSkill(Rule, Skill))
			{
				return GameText::WideLine2;
			}
		}
	}

	if (!ValidPrerequisites(Candidate))
	{
		return GameText::InvalidPrerequisite;
	}

	if (!WriteTables(Host.Folder(), Standard, Candidate))
	{
		return GameText::WideLine3;
	}

	ApplyTables(Candidate);

	if (Learned)
	{
		Field(Learned, FieldId::HeroSkillLevel) = Command.Rank;

		if (!Command.Rank)
		{
			const GameValue Slots = At(
				Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts), Static(Kind::SaveGame, Shared::SaveGameSlot));

			for (int Shortcut = 0; Shortcut < Length(Slots); ++Shortcut)
			{
				if (At(Slots, Shortcut) == Field(Learned, FieldId::HeroSkillSkillIndex))
				{
					At(Slots, Shortcut) = -1;
				}
			}
		}
	}

	if (Command.Action == TrainerAction::ResetAllSkills)
	{
		return GameText::ResetSkillsDone;
	}

	if (Command.Action == TrainerAction::ResetAllEquipment)
	{
		return GameText::ResetEquipmentDone;
	}

	if (Command.Action == TrainerAction::SetBonus || Command.Action == TrainerAction::ResetBonus)
	{
		return GameText::UpdatedSet;
	}

	return GameText::WideLine4;
}

void Engine::ReadTables(TrainerPage& Page, GameValue Hero)
{
	const int Profession = int(Field(Hero, FieldId::HeroStatsClassIndex));
	Page.Profession = Profession;
	Page.HeroBase = Adjusted.Heroes.at(Profession);
	Page.Recovery = Page.HeroBase.Recovery;

	if (Page.HeroBase.Recovery < 0)
	{
		if (Profession == 0)
		{
			Page.Recovery = double(CombatRules::KnightRagePerHit) / CombatUnits::BasisPoints;
		}
		else
		{
			const double PerTick = Profession == 1
				? double(CombatRules::HunterEnergyRecovery) / (CombatRules::HunterRecoveryInterval + 1)
				: double(ManaHeroLogic::RecoveryPerTick(*this, Hero));
			Page.Recovery = PerTick * 1000 / (CombatUnits::BasisPoints * Timing::WorldStepMs);
		}
	}

	for (int Index = 0; Index < 4; ++Index)
	{
		Page.Allocated[Index] = int(At(Field(Hero, FieldId::HeroStatsAllocatedAttributes), Index));
		Page.Worn[Index] = int(At(Field(Hero, FieldId::HeroStatsEquipmentAttributes), Index));
		Page.Passive[Index] = int(At(Field(Hero, FieldId::HeroStatsSkillAttributes), Index));
	}

	for (int Index = 0; Index < 9; ++Index)
	{
		const int Scale = Index < 4 ? 10000 : 100;
		Page.Bases[Index] =
			Index < 6 ? int(Field(Hero, BaseFields[Index]) / Scale) : std::max(0, Page.HeroBase.Overrides[Index]);
		Page.Totals[Index] = int(Field(Hero, TotalFields[Index]) / Scale);
	}

	for (int Index = 0; Index < 4; ++Index)
	{
		const GameValue Shortcut = SaveGameLogic::ReadSkill(*this, Index);

		if (Field(Shortcut, FieldId::HeroSkillSkillIndex) == 8)
		{
			const int Bonus = int(HeroSkillLogic::ValueAtLevel(*this, Shortcut, 0));

			for (int Row = 6; Row < 9; ++Row)
			{
				Page.Totals[Row] += Bonus;
			}

			break;
		}
	}

	for (int Index = 0; Index < Page.DefinitionCount; ++Index)
	{
		Page.Definitions[Index].Equipment = Adjusted.Equipment.at(Index);
		Page.Definitions[Index].Original = Standard.Equipment.at(Index);
	}

	for (int Index = 0; Index < int(Page.Skills.size()); ++Index)
	{
		SkillEntry& Entry = Page.Skills[Index];
		const GameValue Slot = SaveGameLogic::ReadSlotSkill(*this, Index);
		const int Skill = int(Field(Slot, FieldId::HeroSkillSkillIndex));
		const GameValue Definition = At(Static(Kind::GameData, Shared::GameDataSkillDefinitions), Skill);
		Entry.Definition = Skill;
		Entry.Rank = int(Field(Slot, FieldId::HeroSkillLevel));
		Entry.Effective = int(HeroSkillLogic::EffectiveLevel(*this, Slot));
		Entry.Rule = Adjusted.Skills.at(Skill);
		wcsncpy_s(Entry.Name, ToString(Field(Definition, FieldId::SkillDefinitionName)).c_str(), _TRUNCATE);
		Wide Description = ToString(Field(Definition, FieldId::SkillDefinitionDescription));

		for (int Channel = 0; Channel < Entry.Rule.Channels; ++Channel)
		{
			const size_t Position = Description.find(Channel ? L"|1" : L"|0");

			if (Position != Wide::npos)
			{
				Description.replace(
					Position, 2, Channel ? GameText::EngineReadTablesLine1 : GameText::EngineReadTablesLine2);
			}
		}

		wcsncpy_s(Entry.Description, Description.c_str(), _TRUNCATE);
	}
}
