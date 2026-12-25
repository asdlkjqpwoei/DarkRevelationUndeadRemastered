#pragma once
#include <array>
#include <cstdint>

enum class TrainerAction : int
{
	Refresh,
	Options,
	Points,
	AdjustGold,
	SetGold,
	Level,
	Give,
	Edit,
	AbilityPoints,
	SetRoll,
	SetDetails,
	SetHeroBase,
	ResetHeroBase,
	SetEquipment,
	ResetEquipment,
	SetSkill,
	ResetSkill,
	ResetAllSkills,
	ResetAllEquipment,
	SetBonus,
	ResetBonus
};

struct TrainerOptions
{
	int Invulnerable = 0;
	int Lethal = 0;
	int FreeSkills = 0;
	int AttackBonus = 0;
	int MovementBonus = 0;
	int CastBonus = 0;
};

struct Affix
{
	int Index = -1;
	int Amount = 0;
	bool operator==(const Affix&) const = default;
};

struct HeroRule
{
	std::array<int, 4> Attributes{};
	// A negative entry preserves the original attribute scaling formula.
	std::array<int, 9> Overrides{-1, -1, -1, -1, -1, -1, -1, -1, -1};
	int Recovery = -1;
	bool operator==(const HeroRule&) const = default;
};

struct EquipmentRule
{
	int Base = 0;
	int Level = 1;
	int Price = 0;
	bool operator==(const EquipmentRule&) const = default;
};

struct SkillRule
{
	int Level = 1;
	int Cost = 0;
	int Growth = 0;
	int Prerequisite = -1;
	int PrerequisiteLevel = 0;
	int Channels = 0;
	std::array<int, 2> Fixed{};
	std::array<std::array<int, 24>, 2> Curves{};
	bool operator==(const SkillRule&) const = default;
};

struct BalanceTables
{
	std::array<HeroRule, 3> Heroes;
	std::array<EquipmentRule, 540> Equipment;
	std::array<SkillRule, 30> Skills;
	std::array<Affix, 9> SetEffects{};
};

struct SkillEntry
{
	wchar_t Name[48]{};
	wchar_t Description[192]{};
	int Rank = 0;
	int Effective = 0;
	int Definition = -1;
	SkillRule Rule;
};

struct ItemDetails
{
	int QualityOverride = 0;
	bool Identified = false;
	std::array<int, 4> Appraisal{};
};

struct TrainerCommand
{
	TrainerAction Action = TrainerAction::Refresh;
	TrainerOptions Options;
	int Amount = 0;
	int Roll = 0;
	int Rank = 0;
	int CurveLevel = 0;
	Affix SetEffect;
	ItemDetails Details;
	std::array<int, 2> Effects{};
	HeroRule HeroBase;
	EquipmentRule Equipment;
	SkillRule Skill;
	int Definition = -1;
	std::array<Affix, 3> Attributes;
};

struct TrainerChoice
{
	wchar_t Name[108]{};
	EquipmentRule Equipment;
	EquipmentRule Original;
	int Step = 0;
	bool Weapon = false;
	int Scale = 0;
	int Minimum = 0;
	int Maximum = 0;
};

struct TrainerItem
{
	wchar_t Name[96]{};
	int Definition = -1;
	int Location = -1;
	int Quality = 0;
	ItemDetails Details;
	wchar_t SetName[48]{};
	Affix SetEffect;
	int Roll = 0;
	int Base = 0;
	std::array<Affix, 3> Attributes;
};

struct TrainerPage
{
	TrainerOptions Options;
	wchar_t Hero[96]{};
	wchar_t Status[128]{};
	int Level = 0;
	int Points = 0;
	int AbilityPoints = 0;
	int Profession = 0;
	double Recovery = 0;
	HeroRule HeroBase;
	std::array<int, 4> Allocated{}, Worn{}, Passive{};
	std::array<int, 9> Bases{}, Totals{};
	std::array<SkillEntry, 10> Skills;
	int Gold = 0;
	int ItemCount = 0;
	int DefinitionCount = 0;
	int DescriptorCount = 0;
	std::array<TrainerItem, 80> Items;
	std::array<TrainerChoice, 1024> Definitions;
	std::array<TrainerChoice, 128> Descriptors;
};
