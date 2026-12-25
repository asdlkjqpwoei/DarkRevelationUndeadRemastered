#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

static void RollAttributes(Engine& Runtime, GameValue Item, GameValue Available, GameValue Chance)
{
	const GameValue Attributes = Runtime.Field(Item, FieldId::EquipmentAttributes);

	for (GameValue Slot = 0; Slot < Runtime.Length(Attributes); ++Slot)
	{
		const GameValue Count = Runtime.Length(Available);

		if (!Count || GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints) >= Chance)
		{
			continue;
		}

		const GameValue Rolled = Runtime.At(Available, GameRandomLogic::NextBelow(Runtime, Count));
		Runtime.Check(Rolled, Kind::ItemAttribute);
		const GameValue Destination = Runtime.At(Attributes, Slot);
		ItemAttributeLogic::CopyFrom(Runtime, Destination, Rolled);
		const GameValue ChosenKind = ItemAttributeLogic::GetKind(Runtime, Destination);
		// Remove every candidate in the same attribute family before rolling the next slot.
		for (GameValue Index = 0; Index < Runtime.Length(Available);)
		{
			const GameValue Candidate = Runtime.At(Available, Index);
			Runtime.Check(Candidate, Kind::ItemAttribute);

			if (ItemAttributeLogic::IsKind(Runtime, Candidate, ChosenKind))
			{
				Runtime.RemoveElementAt(Available, Index);
			}
			else
			{
				++Index;
			}
		}
	}
}

GameValue EquipmentLogic::AccuracyBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::AccuracyBonus);
}

GameValue EquipmentLogic::ArmorBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::EquipmentSlot(Runtime, Self) <= 0)
	{
		return 0;
	}

	return IntMath::Multiply(
		EquipmentLogic::ValueAtUpgrade(Runtime, Self, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel)),
		CombatUnits::BasisPoints);
}

GameValue EquipmentLogic::AttackAtUpgrade(
	Engine& Runtime, GameValue Item, GameValue ExtraBasisPoints, GameValue UpgradeRank)
{
	Frame Scope(Runtime, Item, __FUNCTION__);

	if (EquipmentLogic::EquipmentSlot(Runtime, Item) != 0)
	{
		return 0;
	}

	const GameValue Magnitude = EquipmentLogic::ValueAtUpgrade(Runtime, Item, UpgradeRank);
	const GameValue Bonus = SumAttributes(Runtime, Item, ItemAttributeLogic::WeaponDamageBonus);
	return GameRandomLogic::ScaleLong(Runtime,
		CombatUnits::BasisPoints + Bonus + ExtraBasisPoints,
		CombatUnits::BasisPoints,
		Magnitude * CombatUnits::BasisPoints);
}

GameValue EquipmentLogic::AttackValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EquipmentLogic::AttackAtUpgrade(Runtime, Self, 0, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel));
}

GameValue EquipmentLogic::AttributeAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentIdentified) == 0)
	{
		return 0;
	}

	return Runtime.At(Runtime.Field(Self, FieldId::EquipmentHiddenAttributes), Index);
}

GameValue EquipmentLogic::BasePrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentDefinitionIndex) < 0)
	{
		return 0;
	}

	const GameValue EquipmentDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	return Runtime.Field(Runtime.At(EquipmentDefinitions, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)),
		FieldId::EquipmentDefinitionPrice);
}

GameValue EquipmentLogic::BuildItemForDifficulty(Engine& Runtime, GameValue ItemIndex, GameValue Difficulty)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue Equipment = Runtime.New(Kind::Equipment);
	EquipmentLogic::RollEquipmentInstance(
		Runtime, Equipment, IntMath::Add(ItemIndex, IntMath::Multiply(Difficulty, EquipmentPools::TemplatesPerGrade)));
	const GameValue RequiredLevel = EquipmentLogic::RequiredLevel(Runtime, Equipment);
	const GameValue DefinitionFlags = Runtime.Static(Kind::Equipment, Shared::EquipmentDefinitionFlags);
	const GameValue CollectAttributes = EquipmentLogic::CollectAttributes(
		Runtime, RequiredLevel, Runtime.At(DefinitionFlags, EquipmentLogic::EquipmentSlot(Runtime, Equipment)));

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue AffixIndex = GameRandomLogic::NextBelow(Runtime, Runtime.Length(CollectAttributes));
		const GameValue Element = Runtime.At(CollectAttributes, AffixIndex);
		Runtime.Check(Element, Kind::ItemAttribute);
		ItemAttributeLogic::CopyFrom(
			Runtime, Runtime.At(Runtime.Field(Equipment, FieldId::EquipmentAttributes), Index), Element);
		const GameValue Kind2 = ItemAttributeLogic::GetKind(
			Runtime, Runtime.At(Runtime.Field(Equipment, FieldId::EquipmentAttributes), Index));

		for (GameValue Index2 = 0; Index2 < Runtime.Length(CollectAttributes); Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue Element2 = Runtime.At(CollectAttributes, Index2);
			Runtime.Check(Element2, Kind::ItemAttribute);

			if (ItemAttributeLogic::IsKind(Runtime, Element2, Kind2) != 0)
			{
				Runtime.RemoveElementAt(CollectAttributes, Index2);
				Index2 = IntMath::Add(Index2, -1);
			}
		}
	}

	return Equipment;
}

GameValue EquipmentLogic::BuildShopStock(
	Engine& Runtime, GameValue MinimumLevel, GameValue MaximumLevel, GameValue Slot, GameValue Category)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue Stock = Runtime.New(Kind::Vector);
	// The last 45 definitions in each category do not appear in ordinary shop stock.
	constexpr GameValue CategorySize = EquipmentPools::TemplatesPerGrade;
	constexpr GameValue ShopEntries = Rewards::NormalShopEntries;
	const GameValue First = IntMath::Multiply(Category, CategorySize);
	const GameValue End = IntMath::Add(First, ShopEntries);

	for (GameValue Index = First; Index < End; Index = IntMath::Add(Index, 1))
	{
		const GameValue Items = Runtime.Static(Kind::GameData, Shared::GameDataItemNames);
		const GameValue Definitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
		const GameValue Definition = Runtime.At(Definitions, Index);
		const GameValue ItemIndex = Runtime.Field(Definition, FieldId::EquipmentDefinitionItemIndex);

		if (Runtime.Field(Runtime.At(Items, ItemIndex), FieldId::ItemGradeDefinitionEquipmentSlot) != Slot)
		{
			continue;
		}

		const GameValue Level = Runtime.Field(Definition, FieldId::EquipmentDefinitionRequiredLevel);

		if (Level < MinimumLevel || Level > MaximumLevel)
		{
			continue;
		}

		const GameValue Item = Runtime.New(Kind::Equipment);
		EquipmentLogic::RollEquipmentInstance(Runtime, Item, Index);
		Runtime.AppendElement(Stock, Item);
	}

	return Stock;
}

GameValue EquipmentLogic::BuildStartingWeapon(Engine& Runtime, GameValue Profession)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue Equipment = Runtime.New(Kind::Equipment);
	EquipmentLogic::RollEquipmentInstance(Runtime, Equipment, IntMath::Multiply(Profession, 9));
	const GameValue RequiredLevel = EquipmentLogic::RequiredLevel(Runtime, Equipment);
	const GameValue DefinitionFlags = Runtime.Static(Kind::Equipment, Shared::EquipmentDefinitionFlags);
	const GameValue CollectAttributes = EquipmentLogic::CollectAttributes(
		Runtime, RequiredLevel, Runtime.At(DefinitionFlags, EquipmentLogic::EquipmentSlot(Runtime, Equipment)));

	for (GameValue Index = 0; Index < 2; Index = IntMath::Add(Index, 1))
	{
		const GameValue AffixIndex = GameRandomLogic::NextBelow(Runtime, Runtime.Length(CollectAttributes));
		const GameValue Element = Runtime.At(CollectAttributes, AffixIndex);
		Runtime.Check(Element, Kind::ItemAttribute);
		ItemAttributeLogic::CopyFrom(
			Runtime, Runtime.At(Runtime.Field(Equipment, FieldId::EquipmentAttributes), Index), Element);
		const GameValue Kind2 = ItemAttributeLogic::GetKind(
			Runtime, Runtime.At(Runtime.Field(Equipment, FieldId::EquipmentAttributes), Index));

		for (GameValue Index2 = 0; Index2 < Runtime.Length(CollectAttributes); Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue Element2 = Runtime.At(CollectAttributes, Index2);
			Runtime.Check(Element2, Kind::ItemAttribute);

			if (ItemAttributeLogic::IsKind(Runtime, Element2, Kind2) != 0)
			{
				Runtime.RemoveElementAt(CollectAttributes, Index2);
				Index2 = IntMath::Add(Index2, -1);
			}
		}
	}

	return Equipment;
}

GameValue EquipmentLogic::BuyPrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EquipmentLogic::BasePrice(Runtime, Self);
}

void EquipmentLogic::Clear(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EquipmentDefinitionIndex) = -1;
	Runtime.Field(Self, FieldId::EquipmentQualityOverride) = 0;
}

GameValue EquipmentLogic::CollectAttributes(Engine& Runtime, GameValue ItemLevel, GameValue EquipmentFlags)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue Elements = Runtime.New(Kind::Vector);

	for (GameValue Index = 0; Index < 63; Index = IntMath::Add(Index, 1))
	{
		if (ItemLevel >=
			Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataItemDescriptors), Index),
				FieldId::ItemDescriptorMinimumLevel))
		{
			const GameValue Bits =
				IntMath::And(
					Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataItemDescriptors), Index),
						FieldId::ItemDescriptorAttributeGroup),
					EquipmentFlags) != 0;

			if (Bits != 0)
			{
				Runtime.AppendElement(Elements, ItemAttributeLogic::CreateItemAttribute(Runtime, Index));
			}
		}
	}

	return Elements;
}

GameValue EquipmentLogic::CollectClassEquipment(Engine& Runtime, GameValue ItemLevel, GameValue Difficulty)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue Elements = Runtime.New(Kind::Vector);
	const GameValue TierOffset = IntMath::Multiply(Difficulty, EquipmentPools::TemplatesPerGrade);
	GameValue Index = TierOffset;
	const GameValue AdjustedScaledValue = IntMath::Add(TierOffset, 135);

	while (Index < AdjustedScaledValue)
	{
		const GameValue Modifiers = Runtime.Static(Kind::GameData, Shared::GameDataModifiers);

		if (ItemLevel >=
			Runtime.Field(
				Runtime.At(Modifiers,
					Runtime.Field(
						Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions), Index),
						FieldId::EquipmentDefinitionEquipmentGroup)),
				FieldId::ItemModifierMinimumValue))
		{
			const GameValue Modifiers2 = Runtime.Static(Kind::GameData, Shared::GameDataModifiers);

			if (ItemLevel <=
				Runtime.Field(
					Runtime.At(Modifiers2,
						Runtime.Field(
							Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions), Index),
							FieldId::EquipmentDefinitionEquipmentGroup)),
					FieldId::ItemModifierMaximumValue))
			{
				const GameValue Equipment = Runtime.New(Kind::Equipment);
				EquipmentLogic::RollEquipmentInstance(Runtime, Equipment, Index);
				Runtime.AppendElement(Elements, Equipment);
			}
		}

		Index = IntMath::Add(Index, 1);
	}

	return Elements;
}

GameValue EquipmentLogic::CollectEquipment(Engine& Runtime, GameValue SlotIndex)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue Elements = Runtime.New(Kind::Vector);

	for (GameValue EquipmentDefinitionIndex = 0;
		EquipmentDefinitionIndex < Runtime.Length(Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions));
		EquipmentDefinitionIndex = IntMath::Add(EquipmentDefinitionIndex, 1))
	{
		const GameValue ItemNames = Runtime.Static(Kind::GameData, Shared::GameDataItemNames);

		if (Runtime.Field(
				Runtime.At(ItemNames,
					Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions),
									  EquipmentDefinitionIndex),
						FieldId::EquipmentDefinitionItemIndex)),
				FieldId::ItemGradeDefinitionGradeIndex) == SlotIndex)
		{
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::RollEquipmentInstance(Runtime, Equipment, EquipmentDefinitionIndex);
			Runtime.AppendElement(Elements, Equipment);
		}
	}

	return Elements;
}

void EquipmentLogic::CopyEquipmentInstance(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EquipmentLogic::CopyFrom(Runtime, Self, Equipment);
}

void EquipmentLogic::CopyFrom(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EquipmentDefinitionIndex) =
		Runtime.Field(Equipment, FieldId::EquipmentDefinitionIndex);
	Runtime.Field(Self, FieldId::EquipmentBaseValue) = Runtime.Field(Equipment, FieldId::EquipmentBaseValue);
	Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) = Runtime.Field(Equipment, FieldId::EquipmentUpgradeLevel);
	Runtime.Field(Self, FieldId::EquipmentQualityOverride) =
		Runtime.Field(Equipment, FieldId::EquipmentQualityOverride);

	if (Runtime.Field(Self, FieldId::EquipmentAttributes) == 0)
	{
		Runtime.Field(Self, FieldId::EquipmentAttributes) = Runtime.Array(Kind::ArrayOfObject, 3);
	}

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue Attributes = Runtime.Field(Self, FieldId::EquipmentAttributes);
		const GameValue ItemAttribute = Runtime.New(Kind::ItemAttribute);
		ItemAttributeLogic::CopyAttribute(
			Runtime, ItemAttribute, Runtime.At(Runtime.Field(Equipment, FieldId::EquipmentAttributes), Index));
		Runtime.At(Attributes, Index) = ItemAttribute;
	}

	Runtime.Field(Self, FieldId::EquipmentIdentified) = Runtime.Field(Equipment, FieldId::EquipmentIdentified);

	if (Runtime.Field(Self, FieldId::EquipmentHiddenAttributes) == 0)
	{
		Runtime.Field(Self, FieldId::EquipmentHiddenAttributes) = Runtime.Array(Kind::ArrayOfByte, 4);
	}

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue HiddenAttributes = Runtime.Field(Self, FieldId::EquipmentHiddenAttributes);
		Runtime.At(HiddenAttributes, Index2) =
			int8_t(Runtime.At(Runtime.Field(Equipment, FieldId::EquipmentHiddenAttributes), Index2));
	}

	EquipmentLogic::RefreshQuality(Runtime, Self);
}

GameValue EquipmentLogic::CriticalChanceBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::CriticalChanceBonus);
}

GameValue EquipmentLogic::CriticalDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::CriticalDamageBonus);
}

GameValue EquipmentLogic::CurrentStat(Engine& Runtime, GameValue Self, GameValue BonusPercent)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EquipmentLogic::StatAtUpgrade(
		Runtime, Self, BonusPercent, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel));
}

GameValue EquipmentLogic::DefenseAtUpgrade(
	Engine& Runtime, GameValue Item, GameValue ExtraBasisPoints, GameValue UpgradeRank)
{
	Frame Scope(Runtime, Item, __FUNCTION__);

	if (EquipmentLogic::EquipmentSlot(Runtime, Item) <= 0)
	{
		return 0;
	}

	const GameValue Magnitude = EquipmentLogic::ValueAtUpgrade(Runtime, Item, UpgradeRank);
	const GameValue Bonus = SumAttributes(Runtime, Item, ItemAttributeLogic::DefenseBonus);
	return GameRandomLogic::ScaleLong(Runtime,
		CombatUnits::BasisPoints + Bonus + ExtraBasisPoints,
		CombatUnits::BasisPoints,
		Magnitude * CombatUnits::BasisPoints);
}

GameValue EquipmentLogic::DefenseValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EquipmentLogic::DefenseAtUpgrade(Runtime, Self, 0, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel));
}

GameValue EquipmentLogic::DefinitionIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EquipmentDefinitionIndex);
}

GameValue EquipmentLogic::DemonDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::DemonDamageBonus);
}

GameValue EquipmentLogic::DemonReduction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::DemonReduction);
}

void EquipmentLogic::Downgrade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) < Rewards::DowngradeThreshold)
	{
		return;
	}

	const GameValue LostRanks =
		GameRandomLogic::NextInRange(Runtime, Rewards::MinimumLostRanks, Rewards::MaximumLostRanks);
	Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) =
		int8_t(IntMath::Subtract(Runtime.Field(Self, FieldId::EquipmentUpgradeLevel), LostRanks));
}

void EquipmentLogic::DrawEnhancementCost(Engine& Runtime, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.Intern(GameText::EquipmentDrawContent3Line1),
		X,
		Y,
		20,
		Palette::Copper,
		Palette::Parchment);
}

void EquipmentLogic::DrawEquipmentBaseStats(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue PanelWidth)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue HeroRecord = SaveGameLogic::ReadHeroRecord(Runtime);

	if (HeroRecordLogic::GetUnlockedFlagAt(
			Runtime, HeroRecord, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)) == 0)
	{
		return;
	}

	const GameValue Quotient =
		Runtime.Divide(Runtime.Field(Self, FieldId::EquipmentDefinitionIndex), EquipmentPools::TemplatesPerGrade);
	const GameValue ItemDifference =
		Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemDifference);
	const GameValue ScaledQuotient = IntMath::Multiply(Quotient, 79);
	const GameValue AdjustedX = IntMath::Subtract(
		IntMath::Subtract(IntMath::Add(X, PanelWidth), LayoutRules::EquipmentDrawBaseStatsXInsetStep2),
		LayoutRules::EquipmentDrawBaseStatsXInset);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		ItemDifference,
		ScaledQuotient,
		0,
		LayoutRules::EquipmentDrawBaseStatsDrawRegionWidth,
		LayoutRules::EquipmentDrawBaseStatsDrawRegionHeight,
		0,
		AdjustedX,
		IntMath::Add(Y, LayoutRules::EquipmentDrawBaseStatsYOffset),
		0);
	const GameValue ItemIcons = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemIcons);
	const GameValue IconSourceX = IntMath::ShiftLeft(EquipmentLogic::IconIndex(Runtime, Self), 4);
	const GameValue AdjustedX2 = IntMath::Add(X, LayoutRules::EquipmentDrawBaseStatsXOffset);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		ItemIcons,
		IconSourceX,
		0,
		LayoutRules::EquipmentDrawBaseStatsDrawRegionWidthStep2,
		LayoutRules::EquipmentDrawBaseStatsDrawRegionHeightStep2,
		0,
		AdjustedX2,
		IntMath::Add(Y, LayoutRules::EquipmentDrawBaseStatsYOffsetStep2),
		0);
	const GameValue ItemName = EquipmentLogic::ItemName(Runtime, Self);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		ItemName,
		IntMath::Add(X, LayoutRules::EquipmentDrawBaseStatsXOffsetStep2),
		Y,
		20,
		Palette::Copper,
		Palette::Parchment);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::EquipmentDrawContent2Line1));
	const GameValue HeroClasses = Runtime.Static(Kind::GameData, Shared::HeroClasses);
	const GameValue Builder2 = Runtime.AppendText(Builder,
		Runtime.Field(Runtime.At(HeroClasses, EquipmentLogic::RequiredClass(Runtime, Self)), FieldId::HeroClassName));
	const GameValue Builder3 = Runtime.AppendText(Builder2, Runtime.Intern(GameText::EquipmentDrawContent2Line2));
	const GameValue Text =
		Runtime.FinishText(Runtime.AppendNumber(Builder3, EquipmentLogic::RequiredLevel(Runtime, Self)));
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text,
		X,
		IntMath::Add(Y, LayoutRules::EquipmentDrawBaseStatsYOffset),
		20,
		Palette::Copper,
		Palette::Parchment);
	const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder4 = Runtime.AppendText(TextBuilder2, EquipmentLogic::SlotName(Runtime, Self));
	const GameValue Builder5 = Runtime.AppendText(Builder4, Runtime.Intern(GameText::Colon));
	const GameValue EquipmentDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(Builder5,
		Runtime.Field(Runtime.At(EquipmentDefinitions, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)),
			FieldId::EquipmentDefinitionBaseMagnitude)));
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text2,
		X,
		IntMath::Add(Y, LayoutRules::EquipmentDrawBaseStatsYOffsetStep3),
		0,
		Palette::Copper,
		Palette::Parchment);
}

void EquipmentLogic::DrawEquipmentComparison(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	if (Enabled != 0)
	{
		DrawingContextLogic::DrawStyledText(Runtime,
			Context,
			Runtime.Intern(GameText::EquipmentDrawContent8Line1),
			X,
			Y,
			20,
			Palette::Copper,
			Palette::Parchment);
		return;
	}

	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.Intern(GameText::EquipmentDrawContent8Line2),
		X,
		Y,
		20,
		Palette::Copper,
		Palette::Parchment);
}

void EquipmentLogic::DrawEquipmentGrade(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue PanelWidth)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue Index =
		Runtime.Divide(Runtime.Field(Self, FieldId::EquipmentDefinitionIndex), EquipmentPools::TemplatesPerGrade);
	const GameValue ItemDifference =
		Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemDifference);
	const GameValue ScaledIndex = IntMath::Multiply(Index, LayoutRules::EquipmentDrawGradeSlotSpacing);
	const GameValue AdjustedX =
		IntMath::Subtract(IntMath::Subtract(IntMath::Add(X, PanelWidth), LayoutRules::EquipmentDrawGradeXInsetStep2),
			LayoutRules::EquipmentDrawGradeXInset);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		ItemDifference,
		ScaledIndex,
		0,
		LayoutRules::EquipmentDrawGradeDrawRegionWidth,
		LayoutRules::EquipmentDrawGradeDrawRegionHeight,
		0,
		AdjustedX,
		IntMath::Add(Y, LayoutRules::EquipmentDrawGradeYOffset),
		0);
	EquipmentLogic::DrawIcon(Runtime, Self, Context, X, Y);
	const GameValue AdjustedX2 = IntMath::Add(X, LayoutRules::EquipmentDrawGradeXOffset);
	EquipmentLogic::DrawName(
		Runtime, Self, Context, AdjustedX2, IntMath::Add(Y, LayoutRules::EquipmentDrawGradeYOffsetStep2));
	EquipmentLogic::DrawEquipmentRequirements(
		Runtime, Self, Context, X, IntMath::Add(Y, LayoutRules::EquipmentDrawGradeYOffset));
	EquipmentLogic::DrawEquipmentProperties(
		Runtime, Self, Context, X, IntMath::Add(Y, LayoutRules::EquipmentDrawGradeYOffsetStep3));
	const GameValue AdjustedY = IntMath::Add(Y, LayoutRules::EquipmentDrawGradeYOffsetStep4);
	const GameValue TemplateWithinTier =
		Runtime.Remainder(Runtime.Field(Self, FieldId::EquipmentDefinitionIndex), EquipmentPools::TemplatesPerGrade);

	if (TemplateWithinTier < 135)
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
		DrawingContextLogic::DrawString(
			Runtime, Context, Runtime.Intern(GameText::EquipmentDrawContent6Line1), X, AdjustedY, 0);

		for (GameValue AttributeIndex = 0;
			AttributeIndex < Runtime.Length(Runtime.Field(Self, FieldId::EquipmentAttributes));
			AttributeIndex = IntMath::Add(AttributeIndex, 1))
		{
			if (ItemAttributeLogic::IsEmptyAttribute(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::EquipmentAttributes), AttributeIndex)) != 0)
			{
				DrawingContextLogic::SetColor(Runtime, Context, Palette::Disabled);
				const GameValue Text = Runtime.Intern(GameText::EquipmentDrawContent6Line2);
				const GameValue AdjustedX3 = IntMath::Add(X, LayoutRules::EquipmentDrawGradeXOffsetStep2);
				DrawingContextLogic::DrawString(Runtime,
					Context,
					Text,
					IntMath::Add(
						AdjustedX3, IntMath::Multiply(AttributeIndex, LayoutRules::EquipmentDrawGradeSlotSpacingStep2)),
					AdjustedY,
					17);
			}
			else
			{
				const GameValue Attribute =
					Runtime.At(Runtime.Field(Self, FieldId::EquipmentAttributes), AttributeIndex);
				const GameValue AdjustedX3 = IntMath::Add(X, LayoutRules::EquipmentDrawGradeXOffsetStep2);
				ItemAttributeLogic::DrawContent(Runtime,
					Attribute,
					Context,
					IntMath::Add(
						AdjustedX3, IntMath::Multiply(AttributeIndex, LayoutRules::EquipmentDrawGradeSlotSpacingStep2)),
					AdjustedY,
					17);
			}
		}

		return;
	}

	if (TemplateWithinTier <= 152)
	{
		const GameValue Text = Runtime.Intern(GameText::EquipmentDrawContent6Line3);
		const GameValue NameColor = Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors), 4);
		DrawingContextLogic::DrawStyledText(Runtime,
			Context,
			Text,
			X,
			AdjustedY,
			0,
			NameColor,
			Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentOutlineColors), 4));
		return;
	}

	const GameValue ItemDescriptors = Runtime.Static(Kind::GameData, Shared::GameDataItemDescriptors);
	// Set membership and piece number belong to the template even when the first affix is cleared.
	const GameValue ItemDescriptor = Runtime.At(ItemDescriptors, TemplateWithinTier - 135 + 63);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder =
		Runtime.AppendText(TextBuilder, Runtime.Field(ItemDescriptor, FieldId::ItemDescriptorName));
	const GameValue Builder2 = Runtime.AppendText(Builder, Runtime.Intern(GameText::PreviousArrow));
	const GameValue Builder3 =
		Runtime.AppendNumber(Builder2, Runtime.Field(ItemDescriptor, FieldId::ItemDescriptorMinimum));
	const GameValue Builder4 = Runtime.AppendText(Builder3, Runtime.Intern(GameText::FractionDivider));
	const GameValue Builder5 =
		Runtime.AppendNumber(Builder4, Runtime.Field(ItemDescriptor, FieldId::ItemDescriptorMaximum));
	const GameValue Text2 = Runtime.FinishText(Runtime.AppendText(Builder5, Runtime.Intern(GameText::NextArrow)));
	const GameValue NameColor2 = Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors), 4);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text2,
		X,
		AdjustedY,
		0,
		NameColor2,
		Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentOutlineColors), 4));
}

void EquipmentLogic::DrawEquipmentIndex(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue CatalogNumber = IntMath::Add(Runtime.Field(Self, FieldId::EquipmentDefinitionIndex), 1);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	if (CatalogNumber < 100)
	{
		Runtime.AppendNumber(TextBuilder, 0);
	}

	if (CatalogNumber < 10)
	{
		Runtime.AppendNumber(TextBuilder, 0);
	}

	Runtime.AppendNumber(TextBuilder, CatalogNumber);
	Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::Period));
	const GameValue HeroRecord = SaveGameLogic::ReadHeroRecord(Runtime);

	if (HeroRecordLogic::GetUnlockedFlagAt(
			Runtime, HeroRecord, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)) != 0)
	{
		Runtime.AppendText(TextBuilder, EquipmentLogic::ItemName(Runtime, Self));
		DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);
	}
	else
	{
		Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::UnknownItem));
		DrawingContextLogic::SetColor(Runtime, Context, Palette::Disabled);
	}

	DrawingContextLogic::DrawString(Runtime, Context, Runtime.FinishText(TextBuilder), X, Y, 6);
}

void EquipmentLogic::DrawEquipmentProperties(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, EquipmentLogic::SlotName(Runtime, Self));
	const GameValue Builder2 = Runtime.AppendText(Builder, Runtime.Intern(GameText::Colon));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.FinishText(Runtime.AppendNumber(
			Builder2, Runtime.Divide(EquipmentLogic::CurrentStat(Runtime, Self, 0), CombatUnits::BasisPoints, true))),
		X,
		Y,
		0);
}

void EquipmentLogic::DrawEquipmentRequirements(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
	DrawingContextLogic::DrawString(Runtime, Context, Runtime.Intern(GameText::EquipmentDrawContent2Line1), X, Y, 20);
	const GameValue RequiredClass = EquipmentLogic::RequiredClass(Runtime, Self);

	if (RequiredClass == HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime)))
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
	}

	const GameValue HeroClasses = Runtime.Static(Kind::GameData, Shared::HeroClasses);
	const GameValue HeroClassName =
		Runtime.Field(Runtime.At(HeroClasses, EquipmentLogic::RequiredClass(Runtime, Self)), FieldId::HeroClassName);
	DrawingContextLogic::DrawString(
		Runtime, Context, HeroClassName, IntMath::Add(X, LayoutRules::EquipmentDrawRequirementsXOffset), Y, 20);
	DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
	const GameValue Text = Runtime.Intern(GameText::EquipmentDrawContent4Line1);
	DrawingContextLogic::DrawString(
		Runtime, Context, Text, IntMath::Add(X, LayoutRules::EquipmentDrawRequirementsXOffsetStep2), Y, 20);
	const GameValue RequiredLevel = EquipmentLogic::RequiredLevel(Runtime, Self);

	if (RequiredLevel <= HeroStatsLogic::Level(Runtime, SaveGameLogic::CurrentHero(Runtime)))
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
	}

	const GameValue Text2 = Runtime.NumberText(EquipmentLogic::RequiredLevel(Runtime, Self));
	DrawingContextLogic::DrawString(
		Runtime, Context, Text2, IntMath::Add(X, LayoutRules::EquipmentDrawRequirementsXOffsetStep3), Y, 20);
}

void EquipmentLogic::DrawEquipmentSummary(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	EquipmentLogic::DrawIcon(Runtime, Self, Context, X, Y);
	const GameValue AdjustedX = IntMath::Add(X, LayoutRules::EquipmentDrawSummaryXOffset);
	EquipmentLogic::DrawName(
		Runtime, Self, Context, AdjustedX, IntMath::Add(Y, LayoutRules::EquipmentDrawSummaryYOffset));
	EquipmentLogic::DrawEquipmentRequirements(
		Runtime, Self, Context, X, IntMath::Add(Y, LayoutRules::EquipmentDrawSummaryYOffsetStep2));
	EquipmentLogic::DrawEquipmentProperties(
		Runtime, Self, Context, X, IntMath::Add(Y, LayoutRules::EquipmentDrawSummaryYOffsetStep3));
}

void EquipmentLogic::DrawIcon(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, Self) == 0)
	{
		const GameValue ItemBackground =
			Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemBackground);
		Behavior::DrawingContextDrawRegion(Runtime,
			Context,
			ItemBackground,
			IntMath::Multiply(IntMath::Add(Runtime.Field(Self, FieldId::EquipmentQuality), 1), 20),
			0,
			LayoutRules::EquipmentDrawIconDrawRegionWidth,
			LayoutRules::EquipmentDrawIconDrawRegionHeight,
			0,
			X,
			Y,
			0);

		if (EquipmentLogic::IconIndex(Runtime, Self) < 0)
		{
			return;
		}

		const GameValue ItemIcons = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemIcons);
		const GameValue IconSourceX = IntMath::ShiftLeft(EquipmentLogic::IconIndex(Runtime, Self), 4);
		const GameValue AdjustedX = IntMath::Add(X, LayoutRules::EquipmentDrawIconXOffset);
		Behavior::DrawingContextDrawRegion(Runtime,
			Context,
			ItemIcons,
			IconSourceX,
			0,
			LayoutRules::EquipmentDrawIconDrawRegionWidthStep2,
			LayoutRules::EquipmentDrawIconDrawRegionHeightStep2,
			0,
			AdjustedX,
			IntMath::Add(Y, LayoutRules::EquipmentDrawIconYOffset),
			0);
		return;
	}

	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemBackground),
		0,
		0,
		LayoutRules::EquipmentDrawIconDrawRegionWidth,
		LayoutRules::EquipmentDrawIconDrawRegionHeight,
		0,
		X,
		Y,
		0);
}

void EquipmentLogic::DrawName(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, EquipmentLogic::ItemName(Runtime, Self));

	GameValue Text = 0;

	if (Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) > 0)
	{
		const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

		const GameValue Builder2 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::PlusSign));
		Text = Runtime.FinishText(Runtime.AppendNumber(Builder2, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel)));
	}
	else
	{
		Text = Runtime.Intern(L"");
	}

	const GameValue Text2 = Runtime.FinishText(Runtime.AppendText(Builder, Text));
	const GameValue NameColor = EquipmentLogic::NameColor(Runtime, Self);
	DrawingContextLogic::DrawStyledText(
		Runtime, Context, Text2, X, Y, 6, NameColor, EquipmentLogic::OutlineColor(Runtime, Self));
}

GameValue EquipmentLogic::DropRateBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::DropRateBonus);
}

GameValue EquipmentLogic::EquipmentSlot(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentDefinitionIndex) >= 0)
	{
		const GameValue ItemNames = Runtime.Static(Kind::GameData, Shared::GameDataItemNames);
		const GameValue EquipmentDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
		return Runtime.Field(
			Runtime.At(ItemNames,
				Runtime.Field(Runtime.At(EquipmentDefinitions, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)),
					FieldId::EquipmentDefinitionItemIndex)),
			FieldId::ItemGradeDefinitionGradeIndex);
	}

	return -1;
}

GameValue EquipmentLogic::EvasionBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::EvasionBonus);
}

GameValue EquipmentLogic::FindSet(Engine& Runtime, GameValue Definition)
{
	if (Definition < 0)
	{
		return -1;
	}

	const GameValue Template = Definition % EquipmentPools::TemplatesPerGrade;
	const GameValue Sets = Runtime.Static(Kind::GameData, Shared::GameDataAttributes);

	for (GameValue Index = 0; Index < Runtime.Length(Sets); ++Index)
	{
		const GameValue Pieces = Runtime.Field(Runtime.At(Sets, Index), FieldId::ItemAttributeDefinitionSetBonuses);

		for (GameValue Slot = 0; Slot < Runtime.Length(Pieces); ++Slot)
		{
			if (Runtime.At(Pieces, Slot) == Template)
			{
				return Index;
			}
		}
	}

	return -1;
}

GameValue EquipmentLogic::FindSetBonus(Engine& Runtime, GameValue EquipmentList)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	if (!EquipmentList)
	{
		return -1;
	}

	const GameValue Sets = Runtime.Static(Kind::GameData, Shared::GameDataAttributes);

	for (GameValue Index = 0; Index < Runtime.Length(Sets); ++Index)
	{
		const GameValue Pieces = Runtime.Field(Runtime.At(Sets, Index), FieldId::ItemAttributeDefinitionSetBonuses);
		bool Complete = true;

		for (GameValue Slot = 0; Slot < Runtime.Length(Pieces); ++Slot)
		{
			const GameValue Required = Runtime.At(Pieces, Slot);

			if (Required < 0)
			{
				continue;
			}

			const GameValue Item = Runtime.At(EquipmentList, Slot);
			const GameValue Definition = Runtime.Field(Item, FieldId::EquipmentDefinitionIndex);

			if (Definition < 0 || Definition % EquipmentPools::TemplatesPerGrade != Required)
			{
				Complete = false;
				break;
			}
		}

		if (Complete)
		{
			return Index;
		}
	}

	return -1;
}

GameValue EquipmentLogic::FireBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::FireBonus);
}

GameValue EquipmentLogic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::FireResistance);
}

GameValue EquipmentLogic::GenerateItem(Engine& Runtime, GameValue Level, GameValue Quality)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue EquipmentPool = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(EquipmentPool);
	const GameValue QualityOffset = IntMath::Multiply(Quality, EquipmentPools::TemplatesPerGrade);

	// Roll each candidate before choosing one. The rolls advance the shared random sequence.
	for (int TemplateIndex : EquipmentPools::ForLevel(Level))
	{
		const GameValue Candidate = Runtime.New(Kind::Equipment);
		RollEquipmentInstance(Runtime, Candidate, IntMath::Add(QualityOffset, TemplateIndex));
		Runtime.AppendElement(EquipmentPool, Candidate);
	}

	const GameValue CandidateCount = Runtime.Length(EquipmentPool);

	if (!CandidateCount)
	{
		return 0;
	}

	const GameValue Chosen = Runtime.At(EquipmentPool, GameRandomLogic::NextBelow(Runtime, CandidateCount));
	Runtime.Check(Chosen, Kind::Equipment);
	return Chosen;
}

GameValue EquipmentLogic::GetAttributesAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::EquipmentAttributes), Index);
}

GameValue EquipmentLogic::GetUpgradeParameterAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::EquipmentHiddenAttributes), Index);
}

GameValue EquipmentLogic::HealthBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::HealthBonus);
}

GameValue EquipmentLogic::IceBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::IceBonus);
}

GameValue EquipmentLogic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::IceResistance);
}

GameValue EquipmentLogic::IconGroup(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EquipmentLogic::IconIndex(Runtime, Self)))
	{
		case 0:
		{
			return 0;
		}
		case 17:
		{
			return 0;
		}
		case 34:
		{
			return 0;
		}
		case 1:
		{
			return 1;
		}
		case 18:
		{
			return 1;
		}
		case 35:
		{
			return 1;
		}
		case 2:
		{
			return 2;
		}
		case 19:
		{
			return 2;
		}
		case 36:
		{
			return 2;
		}
		case 3:
		{
			return 3;
		}
		case 20:
		{
			return 3;
		}
		case 37:
		{
			return 3;
		}
		case 4:
		{
			return 4;
		}
		case 21:
		{
			return 4;
		}
		case 38:
		{
			return 4;
		}
		default:
		{
			return -1;
		}
	}
}

GameValue EquipmentLogic::IconIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ItemNames = Runtime.Static(Kind::GameData, Shared::GameDataItemNames);
	const GameValue EquipmentDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	return Runtime.Field(
		Runtime.At(ItemNames,
			Runtime.Field(Runtime.At(EquipmentDefinitions, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)),
				FieldId::EquipmentDefinitionItemIndex)),
		FieldId::ItemGradeDefinitionIconIndex);
}

void EquipmentLogic::Identify(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentIdentified) != 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::EquipmentIdentified) = 1;
	const GameValue EquipmentDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	const GameValue MaximumRoll = IntMath::Add(
		Runtime.Field(Runtime.At(EquipmentDefinitions, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)),
			FieldId::EquipmentDefinitionIdentificationType),
		1);
	GameValue NoAttributeRolled = 1;

	for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
	{
		if (GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) < Rewards::IdentifyAffixChance)
		{
			const GameValue HiddenAttributes = Runtime.Field(Self, FieldId::EquipmentHiddenAttributes);
			Runtime.At(HiddenAttributes, Index) = int8_t(GameRandomLogic::NextInRange(Runtime, 0, MaximumRoll));
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::EquipmentHiddenAttributes), Index) != 0)
		{
			NoAttributeRolled = 0;
		}
	}

	if (NoAttributeRolled == 0)
	{
		return;
	}

	const GameValue HiddenAttributes2 = Runtime.Field(Self, FieldId::EquipmentHiddenAttributes);
	const GameValue GuaranteedSlot = GameRandomLogic::NextBelow(Runtime, RandomRanges::EquipmentIdentifyExclusiveMax);
	Runtime.At(HiddenAttributes2, GuaranteedSlot) =
		int8_t(GameRandomLogic::NextInRange(Runtime, RandomRanges::EquipmentIdentifyMinimum, MaximumRoll));
}

GameValue EquipmentLogic::IdentifyCost(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EquipmentLogic::BasePrice(Runtime, Self);
}

void EquipmentLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue Equipment = Runtime.New(Kind::Equipment);
	EquipmentLogic::InitializeEmptySlot(Runtime, Equipment);
	Runtime.Static(Kind::Equipment, Shared::EmptyEquipmentSlot) = Equipment;
	Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeSteps) =
		Runtime.CopyRow(Kind::ArrayOfShort, GameTables::EquipmentUpgradeSteps);
	Runtime.Static(Kind::Equipment, Shared::EquipmentDefinitionFlags) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::EquipmentDefinitionFlags);
	const GameValue StatNames = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(StatNames,
		0,
		{Runtime.Intern(GameText::EquipmentSlotsInitializeLine1),
			Runtime.Intern(GameText::EquipmentSlotsInitializeLine2),
			Runtime.Intern(GameText::EquipmentSlotsInitializeLine3),
			Runtime.Intern(GameText::EquipmentSlotsInitializeLine4),
			Runtime.Intern(GameText::EquipmentSlotsInitializeLine5)});
	Runtime.Static(Kind::Equipment, Shared::EquipmentStatNames) = StatNames;
	const GameValue Names = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(Names,
		0,
		{Runtime.Intern(GameText::EquipmentInitializeLine1),
			Runtime.Intern(GameText::EquipmentInitializeLine2),
			Runtime.Intern(GameText::EquipmentInitializeLine2),
			Runtime.Intern(GameText::EquipmentInitializeLine2),
			Runtime.Intern(GameText::EquipmentInitializeLine2)});
	Runtime.Static(Kind::Equipment, Shared::EquipmentSlotNames) = Names;
	const GameValue GradeNames = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(GradeNames,
		0,
		{Runtime.Intern(GameText::EquipmentInitializeLine3),
			Runtime.Intern(GameText::EquipmentInitializeLine4),
			Runtime.Intern(GameText::EquipmentInitializeLine5),
			Runtime.Intern(GameText::EquipmentInitializeLine6)});
	Runtime.Static(Kind::Equipment, Shared::EquipmentGradeNames) = GradeNames;
	const GameValue NameColors = Runtime.Array(Kind::ArrayOfInt, 6);
	Runtime.WriteRow(NameColors, 0, GameTables::EquipmentNameColors);
	Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors) = NameColors;
	const GameValue OutlineColors = Runtime.Array(Kind::ArrayOfInt, 6);
	Runtime.WriteRow(OutlineColors, 0, GameTables::EquipmentOutlineColors);
	Runtime.Static(Kind::Equipment, Shared::EquipmentOutlineColors) = OutlineColors;
}

void EquipmentLogic::InitializeEmptySlot(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EquipmentLogic::RollEquipmentInstance(Runtime, Self, -1);
}

bool EquipmentLogic::IsEmpty(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EquipmentDefinitionIndex) < 0;
}

bool EquipmentLogic::IsIdentified(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EquipmentIdentified);
}

GameValue EquipmentLogic::ItemName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ItemNames = Runtime.Static(Kind::GameData, Shared::GameDataItemNames);
	const GameValue EquipmentDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	return Runtime.Field(
		Runtime.At(ItemNames,
			Runtime.Field(Runtime.At(EquipmentDefinitions, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)),
				FieldId::EquipmentDefinitionItemIndex)),
		FieldId::ItemGradeDefinitionName);
}

GameValue EquipmentLogic::LifeSteal(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::LifeSteal);
}

GameValue EquipmentLogic::LightningBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::LightningBonus);
}

GameValue EquipmentLogic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::LightningResistance);
}

GameValue EquipmentLogic::NameColor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue NameColors = Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors);
	return Runtime.At(NameColors, Runtime.Field(Self, FieldId::EquipmentQuality));
}

GameValue EquipmentLogic::OutlineColor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue OutlineColors = Runtime.Static(Kind::Equipment, Shared::EquipmentOutlineColors);
	return Runtime.At(OutlineColors, Runtime.Field(Self, FieldId::EquipmentQuality));
}

GameValue EquipmentLogic::Rank(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EquipmentUpgradeLevel);
}

void EquipmentLogic::ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EquipmentQualityOverride) = 0;
	Runtime.Field(Self, FieldId::EquipmentDefinitionIndex) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::EquipmentBaseValue) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) = Runtime.ReadByte(DataInputStream);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue Attributes = Runtime.Field(Self, FieldId::EquipmentAttributes);
		const GameValue ItemAttribute = Runtime.New(Kind::ItemAttribute);
		const GameValue DecodedByte = Runtime.ReadByte(DataInputStream);
		ItemAttributeLogic::AssignAttributeAmount(
			Runtime, ItemAttribute, DecodedByte, Runtime.ReadInt(DataInputStream));
		Runtime.At(Attributes, Index) = ItemAttribute;
	}

	Runtime.Field(Self, FieldId::EquipmentIdentified) = Runtime.ReadBoolean(DataInputStream);

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue HiddenAttributes = Runtime.Field(Self, FieldId::EquipmentHiddenAttributes);
		Runtime.At(HiddenAttributes, Index2) = int8_t(Runtime.ReadByte(DataInputStream));
	}

	EquipmentLogic::RefreshQuality(Runtime, Self);
}

GameValue EquipmentLogic::RecoveryContribution(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::DropRateBonus);
}

void EquipmentLogic::RefreshQuality(Engine& Runtime, GameValue Item)
{
	Frame Scope(Runtime, Item, __FUNCTION__);

	const GameValue Choice = Runtime.Field(Item, FieldId::EquipmentQualityOverride);

	if (Choice >= 1 && Choice <= 5)
	{
		Runtime.Field(Item, FieldId::EquipmentQuality) = Choice - 1;
		return;
	}

	Runtime.Field(Item, FieldId::EquipmentQuality) = 0;
	const GameValue Entry =
		Runtime.Remainder(Runtime.Field(Item, FieldId::EquipmentDefinitionIndex), EquipmentPools::TemplatesPerGrade);

	if (Entry >= 135)
	{
		Runtime.Field(Item, FieldId::EquipmentQuality) = 4;
		return;
	}

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Item, FieldId::EquipmentAttributes)); ++Index)
	{
		const GameValue Attribute = Runtime.At(Runtime.Field(Item, FieldId::EquipmentAttributes), Index);

		if (Attribute != 0 && ItemAttributeLogic::IsEmptyAttribute(Runtime, Attribute) == 0)
		{
			const GameValue Quality = Runtime.Field(Item, FieldId::EquipmentQuality);
			Runtime.Field(Item, FieldId::EquipmentQuality) = int8_t(IntMath::Add(Quality, 1));
		}
	}
}

GameValue EquipmentLogic::RequiredClass(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ItemNames = Runtime.Static(Kind::GameData, Shared::GameDataItemNames);
	const GameValue EquipmentDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	return Runtime.Field(
		Runtime.At(ItemNames,
			Runtime.Field(Runtime.At(EquipmentDefinitions, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)),
				FieldId::EquipmentDefinitionItemIndex)),
		FieldId::ItemGradeDefinitionEquipmentSlot);
}

GameValue EquipmentLogic::RequiredLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue EquipmentDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions);
	return Runtime.Field(Runtime.At(EquipmentDefinitions, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex)),
		FieldId::EquipmentDefinitionRequiredLevel);
}

GameValue EquipmentLogic::RollClassEquipment(
	Engine& Runtime, GameValue ItemLevel, GameValue DropBonus, GameValue Difficulty)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);
	return RollEquipment(Runtime, ItemLevel, DropBonus, Difficulty);
}

GameValue EquipmentLogic::RollEquipment(Engine& Runtime, GameValue ItemLevel, GameValue DropBonus, GameValue Difficulty)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);
	const GameValue Candidates = CollectClassEquipment(Runtime, ItemLevel, Difficulty);
	const GameValue CandidateCount = Runtime.Length(Candidates);

	if (!CandidateCount)
	{
		return 0;
	}

	const GameValue Item = Runtime.At(Candidates, GameRandomLogic::NextBelow(Runtime, CandidateCount));
	Runtime.Check(Item, Kind::Equipment);
	const GameValue BaseChance = GameRandomLogic::Scale(
		Runtime, IntMath::Add(DropBonus, CombatUnits::BasisPoints), CombatUnits::BasisPoints, Rewards::AffixBaseChance);
	const GameValue RollChance =
		IntMath::Add(BaseChance, SaveGameLogic::HasAffixBoost(Runtime) ? Rewards::ExtraAffixChance : 0);
	const GameValue DefinitionFlags = Runtime.Static(Kind::Equipment, Shared::EquipmentDefinitionFlags);
	const GameValue Category = Runtime.At(DefinitionFlags, EquipmentSlot(Runtime, Item));
	const GameValue Available = CollectAttributes(Runtime, ItemLevel, Category);
	RollAttributes(Runtime, Item, Available, RollChance);
	RefreshQuality(Runtime, Item);
	return Item;
}

void EquipmentLogic::RollEquipmentInstance(Engine& Runtime, GameValue Self, GameValue DefinitionId)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EquipmentQualityOverride) = 0;
	Runtime.Field(Self, FieldId::EquipmentQuality) = 0;
	Runtime.Field(Self, FieldId::EquipmentDefinitionIndex) = int16_t(DefinitionId);
	Runtime.Field(Self, FieldId::EquipmentAttributes) = Runtime.Array(Kind::ArrayOfObject, 3);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue Attributes = Runtime.Field(Self, FieldId::EquipmentAttributes);
		const GameValue ItemAttribute = Runtime.New(Kind::ItemAttribute);
		ItemAttributeLogic::ClearAffix(Runtime, ItemAttribute);
		Runtime.At(Attributes, Index) = ItemAttribute;
	}

	const GameValue TemplateWithinTier =
		Runtime.Remainder(Runtime.Field(Self, FieldId::EquipmentDefinitionIndex), EquipmentPools::TemplatesPerGrade);

	if (TemplateWithinTier >= 135)
	{
		const GameValue Attribute = Runtime.At(Runtime.Field(Self, FieldId::EquipmentAttributes), 0);
		ItemAttributeLogic::SetKind(Runtime, Attribute, IntMath::Add(IntMath::Subtract(TemplateWithinTier, 135), 63));
		EquipmentLogic::RefreshQuality(Runtime, Self);
	}

	Runtime.Field(Self, FieldId::EquipmentIdentified) = 0;
	Runtime.Field(Self, FieldId::EquipmentHiddenAttributes) = Runtime.Array(Kind::ArrayOfByte, 4);

	if (Runtime.Field(Self, FieldId::EquipmentDefinitionIndex) < 0)
	{
		return;
	}

	// RMS keeps the original roll, independent of subsequent table edits.
	const GameValue DefinitionIndex = Runtime.Field(Self, FieldId::EquipmentDefinitionIndex);
	const GameValue OriginalBase = Runtime.EquipmentRollOrigin(DefinitionIndex);
	const GameValue Definition =
		Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions), DefinitionIndex);
	const GameValue Spread = Runtime.Field(Definition, FieldId::EquipmentDefinitionIdentificationType);
	Runtime.Field(Self, FieldId::EquipmentBaseValue) =
		int16_t(GameRandomLogic::NextInRange(Runtime, OriginalBase, OriginalBase + Spread));
}

GameValue EquipmentLogic::RollGambleItem(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);
	const GameValue Item = Runtime.New(Kind::Equipment);
	RollEquipmentInstance(Runtime, Item, GameRandomLogic::NextBelow(Runtime, Rewards::GamblePoolSize));
	const GameValue ItemLevel = Rewards::GambleAffixLevel;
	const GameValue RollChance = Rewards::GambleAffixChance;
	const GameValue DefinitionFlags = Runtime.Static(Kind::Equipment, Shared::EquipmentDefinitionFlags);
	const GameValue Category = Runtime.At(DefinitionFlags, EquipmentSlot(Runtime, Item));
	const GameValue Available = CollectAttributes(Runtime, ItemLevel, Category);
	RollAttributes(Runtime, Item, Available, RollChance);
	return Item;
}

GameValue EquipmentLogic::SelectLevelDrop(Engine& Runtime, GameValue ItemLevel, GameValue Difficulty)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	const GameValue Elements = Runtime.New(Kind::Vector);
	const GameValue AdjustedValue = IntMath::Add(IntMath::Multiply(Difficulty, EquipmentPools::TemplatesPerGrade), 153);
	GameValue Index = AdjustedValue;
	const GameValue AdjustedValue2 = IntMath::Add(AdjustedValue, 27);

	while (Index < AdjustedValue2)
	{
		const GameValue Modifiers = Runtime.Static(Kind::GameData, Shared::GameDataModifiers);

		if (ItemLevel >=
			Runtime.Field(
				Runtime.At(Modifiers,
					Runtime.Field(
						Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions), Index),
						FieldId::EquipmentDefinitionEquipmentGroup)),
				FieldId::ItemModifierMinimumValue))
		{
			const GameValue Modifiers2 = Runtime.Static(Kind::GameData, Shared::GameDataModifiers);

			if (ItemLevel <=
				Runtime.Field(
					Runtime.At(Modifiers2,
						Runtime.Field(
							Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions), Index),
							FieldId::EquipmentDefinitionEquipmentGroup)),
					FieldId::ItemModifierMaximumValue))
			{
				const GameValue Equipment = Runtime.New(Kind::Equipment);
				EquipmentLogic::RollEquipmentInstance(Runtime, Equipment, Index);
				Runtime.AppendElement(Elements, Equipment);
			}
		}

		Index = IntMath::Add(Index, 1);
	}

	if (Runtime.Length(Elements) <= 0)
	{
		return 0;
	}

	const GameValue Element = Runtime.At(Elements, GameRandomLogic::NextBelow(Runtime, Runtime.Length(Elements)));
	Runtime.Check(Element, Kind::Equipment);
	return Element;
}

GameValue EquipmentLogic::SellPrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Divide(BasePrice(Runtime, Self), Rewards::ResaleDivisor);
}

GameValue EquipmentLogic::SkillLevelBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::SkillLevelBonus);
}

GameValue EquipmentLogic::SlotName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SlotNames = Runtime.Static(Kind::Equipment, Shared::EquipmentSlotNames);
	return Runtime.At(SlotNames, EquipmentLogic::EquipmentSlot(Runtime, Self));
}

GameValue EquipmentLogic::StatAtUpgrade(Engine& Runtime, GameValue Self, GameValue BonusPercent, GameValue UpgradeLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::EquipmentSlot(Runtime, Self) == 0)
	{
		return EquipmentLogic::AttackAtUpgrade(Runtime, Self, BonusPercent, UpgradeLevel);
	}

	return EquipmentLogic::DefenseAtUpgrade(Runtime, Self, BonusPercent, UpgradeLevel);
}

GameValue EquipmentLogic::StunChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::StunChance);
}

GameValue EquipmentLogic::UndeadDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::UndeadDamageBonus);
}

GameValue EquipmentLogic::UndeadReductionContribution(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SumAttributes(Runtime, Self, ItemAttributeLogic::DemonDamageBonus);
}

void EquipmentLogic::Upgrade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue UpgradeLevel = Runtime.Field(Self, FieldId::EquipmentUpgradeLevel);

	if (UpgradeLevel >=
		IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeSteps)), 1))
	{
		return;
	}

	Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) =
		int8_t(IntMath::Add(Runtime.Field(Self, FieldId::EquipmentUpgradeLevel), 1));
}

GameValue EquipmentLogic::UpgradeChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue UpgradeSteps = Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeSteps);
	return Runtime.At(UpgradeSteps, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel));
}

GameValue EquipmentLogic::UpgradeCost(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EquipmentLogic::BasePrice(Runtime, Self);
}

GameValue EquipmentLogic::ValueAtUpgrade(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DefinitionIndex = Runtime.Field(Self, FieldId::EquipmentDefinitionIndex);
	const GameValue Definition =
		Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEquipmentDefinitions), DefinitionIndex);
	const GameValue Base = Runtime.Field(Definition, FieldId::EquipmentDefinitionBaseMagnitude);
	const GameValue Roll =
		Runtime.Field(Self, FieldId::EquipmentBaseValue) - Runtime.EquipmentRollOrigin(DefinitionIndex);
	const GameValue Step = Runtime.Field(Definition, FieldId::EquipmentDefinitionIdentificationType);
	return Base + Roll + Step * Index;
}

GameValue EquipmentLogic::WeaponBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::EquipmentSlot(Runtime, Self) != 0)
	{
		return 0;
	}

	return IntMath::Multiply(
		EquipmentLogic::ValueAtUpgrade(Runtime, Self, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel)),
		CombatUnits::BasisPoints);
}

void EquipmentLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.WriteShort(DataOutputStream, Runtime.Field(Self, FieldId::EquipmentDefinitionIndex));
	Runtime.WriteShort(DataOutputStream, Runtime.Field(Self, FieldId::EquipmentBaseValue));
	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel));

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		Runtime.WriteByte(DataOutputStream,
			ItemAttributeLogic::GetKind(Runtime, Runtime.At(Runtime.Field(Self, FieldId::EquipmentAttributes), Index)));
		Runtime.WriteInt(DataOutputStream,
			ItemAttributeLogic::GetAmount(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::EquipmentAttributes), Index)));
	}

	Runtime.WriteBoolean(DataOutputStream, Runtime.Field(Self, FieldId::EquipmentIdentified));

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		Runtime.WriteByte(
			DataOutputStream, Runtime.At(Runtime.Field(Self, FieldId::EquipmentHiddenAttributes), Index2));
	}
}

GameValue EquipmentLogic::SumAttributes(Engine& Runtime, GameValue Item, AttributeReader Reader)
{
	GameValue Total = 0;

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Item, FieldId::EquipmentAttributes)); ++Index)
	{
		const GameValue Attribute = Runtime.At(Runtime.Field(Item, FieldId::EquipmentAttributes), Index);
		Total = IntMath::Add(Total, Reader(Runtime, Attribute));
	}

	return Total;
}

void HeroStatsLogic::AddAttributePoints(Engine& Runtime, GameValue Self, GameValue AwardedPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroStatsAttributePoints) =
		IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsAttributePoints), AwardedPoints);
	Runtime.Field(Self, FieldId::HeroStatsTotalAttributePoints) =
		IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsTotalAttributePoints), AwardedPoints);
}

void HeroStatsLogic::AddExperience(Engine& Runtime, GameValue Self, GameValue ExperienceGain)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroStatsLevel) >= CombatRules::HeroLevelCap)
	{
		return;
	}

	const GameValue UpdatedExperience = IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsExperience), ExperienceGain);
	Runtime.Field(Self, FieldId::HeroStatsExperience) = UpdatedExperience;
}

void HeroStatsLogic::AddSkillPoints(Engine& Runtime, GameValue Self, GameValue AwardedPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroStatsSkillPoints) =
		IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsSkillPoints), AwardedPoints);
	Runtime.Field(Self, FieldId::HeroStatsTotalSkillPoints) =
		IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsTotalSkillPoints), AwardedPoints);
}

GameValue HeroStatsLogic::AllocatedAttribute(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HeroClasses = Runtime.Static(Kind::GameData, Shared::HeroClasses);
	const GameValue BaseAttribute =
		Runtime.At(Runtime.Field(Runtime.At(HeroClasses, Runtime.Field(Self, FieldId::HeroStatsClassIndex)),
					   FieldId::HeroDefinitionBaseAttributes),
			Index);
	return IntMath::Add(BaseAttribute, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes), Index));
}

GameValue HeroStatsLogic::AllocatedFirstAttribute(Engine& Runtime, GameValue Hero)
{
	Frame Scope(Runtime, Hero, __FUNCTION__);
	return HeroStatsLogic::AllocatedAttribute(Runtime, Hero, 0);
}

GameValue HeroStatsLogic::AllocatedFourthAttribute(Engine& Runtime, GameValue Hero)
{
	Frame Scope(Runtime, Hero, __FUNCTION__);
	return HeroStatsLogic::AllocatedAttribute(Runtime, Hero, 3);
}

GameValue HeroStatsLogic::AllocatedSecondAttribute(Engine& Runtime, GameValue Hero)
{
	Frame Scope(Runtime, Hero, __FUNCTION__);
	return HeroStatsLogic::AllocatedAttribute(Runtime, Hero, 1);
}

GameValue HeroStatsLogic::AllocatedThirdAttribute(Engine& Runtime, GameValue Hero)
{
	Frame Scope(Runtime, Hero, __FUNCTION__);
	return HeroStatsLogic::AllocatedAttribute(Runtime, Hero, 2);
}

GameValue HeroStatsLogic::BaseSecondAttribute(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HeroClasses = Runtime.Static(Kind::GameData, Shared::HeroClasses);
	return Runtime.At(Runtime.Field(Runtime.At(HeroClasses, Runtime.Field(Self, FieldId::HeroStatsClassIndex)),
						  FieldId::HeroDefinitionBaseAttributes),
		1);
}

GameValue HeroStatsLogic::ClassText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ClassNames = Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassNames);
	return Runtime.At(ClassNames, Runtime.Field(Self, FieldId::HeroStatsClassIndex));
}

GameValue HeroStatsLogic::CombinedAttribute(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AllocatedAttribute = HeroStatsLogic::AllocatedAttribute(Runtime, Self, Index);
	const GameValue AdjustedHeroStatsValue =
		IntMath::Add(AllocatedAttribute, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), Index));
	return IntMath::Add(
		AdjustedHeroStatsValue, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkillAttributes), Index));
}

GameValue HeroStatsLogic::CompareStatColor(Engine& Runtime, GameValue Current, GameValue Proposed)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	if (LongMath::Compare(Current, Proposed) == 0)
	{
		return Palette::White;
	}

	if (LongMath::Compare(Current, Proposed) < 0)
	{
		return Palette::StatIncrease;
	}

	return Palette::WarningRed;
}

GameValue HeroStatsLogic::ExperienceThreshold(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SaveGameLogic::GetSlotValueAt(Runtime, Runtime.Field(Self, FieldId::HeroStatsLevel));
}

GameValue HeroStatsLogic::FirstAttribute(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AllocatedFirstAttribute = HeroStatsLogic::AllocatedFirstAttribute(Runtime, Self);
	return IntMath::Add(
		AllocatedFirstAttribute, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), 0));
}

GameValue HeroStatsLogic::FourthAttribute(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AllocatedFourthAttribute = HeroStatsLogic::AllocatedFourthAttribute(Runtime, Self);
	return IntMath::Add(
		AllocatedFourthAttribute, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), 3));
}

GameValue HeroStatsLogic::GetAccuracyBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsAccuracyBonus);
}

GameValue HeroStatsLogic::GetAllocatedAttributeAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes), Index);
}

GameValue HeroStatsLogic::GetAttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsAttackPower);
}

GameValue HeroStatsLogic::GetAttributePoints(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsAttributePoints);
}

GameValue HeroStatsLogic::GetAttributeTable(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsAttributeTable);
}

GameValue HeroStatsLogic::GetBaseResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsBaseResistance);
}

GameValue HeroStatsLogic::GetCriticalChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsCriticalChance);
}

GameValue HeroStatsLogic::GetCriticalMultiplier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsCriticalMultiplier);
}

GameValue HeroStatsLogic::GetDefensePower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsDefensePower);
}

GameValue HeroStatsLogic::GetDemonDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsDemonDamageBonus);
}

GameValue HeroStatsLogic::GetDemonReduction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsDemonReduction);
}

GameValue HeroStatsLogic::GetDropRateBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsDropRateBonus);
}

GameValue HeroStatsLogic::GetElementBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsElementBonus);
}

GameValue HeroStatsLogic::GetEquipmentAttributeAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), Index);
}

GameValue HeroStatsLogic::GetEvasion(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsEvasion);
}

GameValue HeroStatsLogic::GetExperience(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsExperience);
}

GameValue HeroStatsLogic::GetFireBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsFireBonus);
}

GameValue HeroStatsLogic::GetFireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsFireResistance);
}

GameValue HeroStatsLogic::GetIceBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsIceBonus);
}

GameValue HeroStatsLogic::GetIceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsIceResistance);
}

GameValue HeroStatsLogic::GetLifeSteal(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsLifeSteal);
}

GameValue HeroStatsLogic::GetLightningBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsLightningBonus);
}

GameValue HeroStatsLogic::GetLightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsLightningResistance);
}

GameValue HeroStatsLogic::GetMaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsMaxHealth);
}

GameValue HeroStatsLogic::GetMaxResource(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsMaxResource);
}

GameValue HeroStatsLogic::GetSkillAttributeAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkillAttributes), Index);
}

GameValue HeroStatsLogic::GetSkillLevelBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsSkillLevelBonus);
}

GameValue HeroStatsLogic::GetSkillPoints(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsSkillPoints);
}

GameValue HeroStatsLogic::GetStunChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsStunChance);
}

GameValue HeroStatsLogic::GetUndeadDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsUndeadDamageBonus);
}

GameValue HeroStatsLogic::GetUndeadReduction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsUndeadReduction);
}

bool HeroStatsLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroStatsLogic::AllocatedAttribute(Runtime, Self, EventType) >= Gameplay::PrimaryAttributeLimit)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::HeroStatsAttributePoints) <= 0)
	{
		return false;
	}

	Runtime.Field(Self, FieldId::HeroStatsAttributePoints) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::HeroStatsAttributePoints), 1);
	const GameValue AllocatedAttributes = Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes);
	Runtime.At(AllocatedAttributes, EventType) = IntMath::Add(Runtime.At(AllocatedAttributes, EventType), 1);
	return true;
}

GameValue HeroStatsLogic::HeroClass(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsClassIndex);
}

void HeroStatsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	const GameValue StartingValues = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.FillRows(StartingValues, 0, Kind::ArrayOfByte, GameTables::HeroStatsStartingValues);
	Runtime.Static(Kind::HeroStats, Shared::HeroStatsStartingValues) = StartingValues;
	const GameValue ClassNames = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(ClassNames,
		0,
		{Runtime.Intern(GameText::HeroStatsInitializeLine1),
			Runtime.Intern(GameText::HeroStatsInitializeLine2),
			Runtime.Intern(GameText::HeroStatsInitializeLine3)});
	Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassNames) = ClassNames;
	const GameValue ClassAttributes = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.FillRows(ClassAttributes, 0, Kind::ArrayOfByte, GameTables::HeroStatsClassAttributes);
	Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassAttributes) = ClassAttributes;
}

void HeroStatsLogic::InitializeClassStats(Engine& Runtime, GameValue Self, GameValue Profession)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes) = Runtime.Array(Kind::ArrayOfInt, 4);
	Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes) = Runtime.Array(Kind::ArrayOfInt, 4);
	Runtime.Field(Self, FieldId::HeroStatsSkillAttributes) = Runtime.Array(Kind::ArrayOfInt, 4);
	Runtime.Field(Self, FieldId::HeroStatsClassIndex) = Profession;
	HeroStatsLogic::SetLevel(Runtime, Self, 1);
	Runtime.Field(Self, FieldId::HeroStatsSkillPoints) = 0;
	Runtime.Field(Self, FieldId::HeroStatsAttributePoints) = 0;
	Runtime.Field(Self, FieldId::HeroStatsTotalAttributePoints) = 0;
	Runtime.Field(Self, FieldId::HeroStatsTotalSkillPoints) = 0;
	const GameValue AttributeTable = Runtime.New(Kind::AttributeTable);
	AttributeTableLogic::BuildAttributeTable(Runtime, AttributeTable);
	Runtime.Field(Self, FieldId::HeroStatsAttributeTable) = AttributeTable;
	HeroStatsLogic::Recalculate(Runtime, Self);
}

GameValue HeroStatsLogic::Level(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsLevel);
}

void HeroStatsLogic::LevelUp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroStatsLevel) >= CombatRules::HeroLevelCap)
	{
		return;
	}

	Runtime.Field(Self, FieldId::HeroStatsLevel) = IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsLevel), 1);
	Runtime.Field(Self, FieldId::HeroStatsAttributePoints) =
		IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsAttributePoints), Gameplay::AttributePointsPerLevel);
	Runtime.Field(Self, FieldId::HeroStatsSkillPoints) =
		IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsSkillPoints), Gameplay::SkillPointsPerLevel);
}

void HeroStatsLogic::ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroStatsClassIndex) = Runtime.ReadByte(DataInputStream);
	HeroStatsLogic::SetLevel(Runtime, Self, Runtime.ReadByte(DataInputStream));
	Runtime.Field(Self, FieldId::HeroStatsExperience) = Runtime.ReadInt(DataInputStream);
	Runtime.Field(Self, FieldId::HeroStatsAttributePoints) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::HeroStatsSkillPoints) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::HeroStatsTotalAttributePoints) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::HeroStatsTotalSkillPoints) = Runtime.ReadByte(DataInputStream);

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes));
		Index = IntMath::Add(Index, 1))
	{
		const GameValue AllocatedAttributes = Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes);
		Runtime.At(AllocatedAttributes, Index) = Runtime.ReadUnsignedByte(DataInputStream);
	}

	const GameValue AttributeTable = Runtime.New(Kind::AttributeTable);
	AttributeTableLogic::BuildAttributeTable(Runtime, AttributeTable);
	Runtime.Field(Self, FieldId::HeroStatsAttributeTable) = AttributeTable;
	HeroStatsLogic::Recalculate(Runtime, Self);
}

void HeroStatsLogic::Recalculate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SetBonuses = Runtime.Field(Self, FieldId::HeroStatsAttributeTable);
	AttributeTableLogic::SelectAttribute(Runtime, SetBonuses, SaveGameLogic::CurrentSetBonus(Runtime));

	HeroStatsLogic::RecalculateEquipmentStats(Runtime, Self);
}

void HeroStatsLogic::RecalculateEquipmentStats(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	struct StatSources
	{
		int Destination;
		AttributeReader FromSet;
		AttributeReader FromItem;
	};

	static constexpr StatSources Sources[] = {{FieldId::HeroStatsWeaponBonus, nullptr, EquipmentLogic::WeaponBonus},
		{FieldId::HeroStatsArmorBonus, nullptr, EquipmentLogic::ArmorBonus},
		{FieldId::HeroStatsElementBonus, nullptr, EquipmentLogic::AttackValue},
		{FieldId::HeroStatsDefenseBonus, nullptr, EquipmentLogic::DefenseValue},
		{FieldId::HeroStatsFireBonus, ItemAttributeLogic::FireBonus, EquipmentLogic::FireBonus},
		{FieldId::HeroStatsIceBonus, ItemAttributeLogic::IceBonus, EquipmentLogic::IceBonus},
		{FieldId::HeroStatsLightningBonus, ItemAttributeLogic::LightningBonus, EquipmentLogic::LightningBonus},
		{FieldId::HeroStatsDemonDamageBonus, ItemAttributeLogic::DemonDamageBonus, EquipmentLogic::DemonDamageBonus},
		{FieldId::HeroStatsUndeadDamageBonus, ItemAttributeLogic::UndeadDamageBonus, EquipmentLogic::UndeadDamageBonus},
		{FieldId::HeroStatsUndeadReduction,
			ItemAttributeLogic::UndeadReduction,
			EquipmentLogic::UndeadReductionContribution},
		{FieldId::HeroStatsDemonReduction, ItemAttributeLogic::DemonReduction, EquipmentLogic::DemonReduction},
		{FieldId::HeroStatsCriticalDamageBonus,
			ItemAttributeLogic::CriticalDamageBonus,
			EquipmentLogic::CriticalDamageBonus},
		{FieldId::HeroStatsCriticalChanceBonus,
			ItemAttributeLogic::CriticalChanceBonus,
			EquipmentLogic::CriticalChanceBonus},
		{FieldId::HeroStatsLifeSteal, ItemAttributeLogic::LifeSteal, EquipmentLogic::LifeSteal},
		{FieldId::HeroStatsStunChance, ItemAttributeLogic::StunChance, EquipmentLogic::StunChance},
		{FieldId::HeroStatsHealthBonus, ItemAttributeLogic::HealthBonus, EquipmentLogic::HealthBonus},
		{FieldId::HeroStatsFireResistance, ItemAttributeLogic::FireResistance, EquipmentLogic::FireResistance},
		{FieldId::HeroStatsIceResistance, ItemAttributeLogic::IceResistance, EquipmentLogic::IceResistance},
		{FieldId::HeroStatsLightningResistance,
			ItemAttributeLogic::LightningResistance,
			EquipmentLogic::LightningResistance},
		{FieldId::HeroStatsSkillLevelBonus, ItemAttributeLogic::SkillLevelBonus, EquipmentLogic::SkillLevelBonus},
		{FieldId::HeroStatsEvasionBonus, ItemAttributeLogic::EvasionBonus, EquipmentLogic::EvasionBonus},
		{FieldId::HeroStatsAccuracyBonus, ItemAttributeLogic::AccuracyBonus, EquipmentLogic::AccuracyBonus},
		{FieldId::HeroStatsDropRateBonus, ItemAttributeLogic::DropRateBonus, EquipmentLogic::DropRateBonus},
		{FieldId::HeroStatsResourceRecoveryBonus,
			ItemAttributeLogic::ResourceRecoveryBonus,
			EquipmentLogic::RecoveryContribution}};
	const GameValue SetBonus =
		AttributeTableLogic::GetAttribute(Runtime, Runtime.Field(Self, FieldId::HeroStatsAttributeTable));
	const GameValue Attributes = Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes);

	for (int Index = 0; Index < 4; ++Index)
	{
		Runtime.At(Attributes, Index) = 0;
	}

	for (const StatSources& Stat : Sources)
	{
		Runtime.Field(Self, Stat.Destination) = !Stat.FromSet ? 0 : Stat.FromSet(Runtime, SetBonus);
	}

	for (int Slot = 0; Slot < 5; ++Slot)
	{
		const GameValue EquippedItem = SaveGameLogic::EquippedItem(Runtime, Slot);

		for (int Index = 0; Index < 4; ++Index)
		{
			GameValue& Points = Runtime.At(Attributes, Index);
			Points = IntMath::Add(Points, EquipmentLogic::AttributeAt(Runtime, EquippedItem, Index));
		}

		for (const StatSources& Stat : Sources)
		{
			GameValue& Accumulated = Runtime.Field(Self, Stat.Destination);
			Accumulated = IntMath::Add(Accumulated, Stat.FromItem(Runtime, EquippedItem));
		}
	}
	// Attribute scaling and passive skill ranks both depend on this equipment snapshot.
	HeroStatsLogic::RecalculateSkills(Runtime, Self);
	Runtime.ApplyHeroBase(Self);
	const GameValue VitalityFactor = CombatUnits::BasisPoints + Runtime.Field(Self, FieldId::HeroStatsHealthBonus);
	Runtime.Field(Self, FieldId::HeroStatsMaxHealth) = GameRandomLogic::ScaleLong(
		Runtime, VitalityFactor, CombatUnits::BasisPoints, Runtime.Field(Self, FieldId::HeroStatsBaseHealth));
	GameValue& AttackPower = Runtime.Field(Self, FieldId::HeroStatsAttackPower);
	GameValue& DefensePower = Runtime.Field(Self, FieldId::HeroStatsDefensePower);
	GameValue& Evasion = Runtime.Field(Self, FieldId::HeroStatsEvasion);
	GameValue& CriticalChance = Runtime.Field(Self, FieldId::HeroStatsCriticalChance);
	GameValue& CriticalMultiplier = Runtime.Field(Self, FieldId::HeroStatsCriticalMultiplier);
	const GameValue SetAttack = ItemAttributeLogic::WeaponDamageBonus(Runtime, SetBonus);
	const GameValue SetDefense = ItemAttributeLogic::DefenseBonus(Runtime, SetBonus);
	AttackPower = Runtime.Field(Self, FieldId::HeroStatsBaseAttack) +
		Runtime.Field(Self, FieldId::HeroStatsElementBonus) +
		GameRandomLogic::ScaleLong(
			Runtime, SetAttack, CombatUnits::BasisPoints, Runtime.Field(Self, FieldId::HeroStatsWeaponBonus));
	DefensePower = Runtime.Field(Self, FieldId::HeroStatsBaseDefense) +
		Runtime.Field(Self, FieldId::HeroStatsDefenseBonus) +
		GameRandomLogic::ScaleLong(
			Runtime, SetDefense, CombatUnits::BasisPoints, Runtime.Field(Self, FieldId::HeroStatsArmorBonus));
	Evasion = Runtime.Field(Self, FieldId::HeroStatsBaseEvasion) + Runtime.Field(Self, FieldId::HeroStatsEvasionBonus);
	CriticalChance = Runtime.Field(Self, FieldId::HeroStatsBaseCriticalChance) +
		Runtime.Field(Self, FieldId::HeroStatsCriticalChanceBonus);
	CriticalMultiplier = Gameplay::CriticalMultiplier + Runtime.Field(Self, FieldId::HeroStatsCriticalDamageBonus);
	const GameValue Profession = Runtime.Field(Self, FieldId::HeroStatsClassIndex);

	if (Profession == 0)
	{
		const GameValue WeaponTraining = SaveGameLogic::ReadSlotSkill(Runtime, 3);
		const GameValue ArmorTraining = SaveGameLogic::ReadSlotSkill(Runtime, 4);

		if (HeroSkillLogic::GetLevel(Runtime, WeaponTraining) > 0)
		{
			const GameValue Percent = HeroSkillLogic::ValueAtLevel(Runtime, WeaponTraining, 0);
			AttackPower +=
				GameRandomLogic::Scale(Runtime, Percent, 100, Runtime.Field(Self, FieldId::HeroStatsWeaponBonus));
			CriticalChance += HeroSkillLogic::ValueAtLevel(Runtime, WeaponTraining, 1) * 100;
		}

		if (HeroSkillLogic::GetLevel(Runtime, ArmorTraining) > 0)
		{
			const GameValue Percent = HeroSkillLogic::ValueAtLevel(Runtime, ArmorTraining, 0);
			DefensePower +=
				GameRandomLogic::Scale(Runtime, Percent, 100, Runtime.Field(Self, FieldId::HeroStatsArmorBonus));
			Evasion += HeroSkillLogic::ValueAtLevel(Runtime, ArmorTraining, 1) * 100;
		}
	}
	else if (Profession == 1)
	{
		const GameValue Aim = SaveGameLogic::ReadSlotSkill(Runtime, 4);
		const GameValue DeadlyAim = SaveGameLogic::ReadSlotSkill(Runtime, 5);

		if (HeroSkillLogic::GetLevel(Runtime, Aim) > 0)
		{
			CriticalChance += HeroSkillLogic::ValueAtLevel(Runtime, Aim, 0) * 100;
		}

		if (HeroSkillLogic::GetLevel(Runtime, DeadlyAim) > 0)
		{
			CriticalMultiplier += HeroSkillLogic::ValueAtLevel(Runtime, DeadlyAim, 0) * 100;
		}
	}

	Runtime.Field(Self, FieldId::HeroStatsBaseResistance) = CombatantLogic::CalculateReduction(Runtime, DefensePower);
}

void HeroStatsLogic::RecalculateSkills(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	const GameValue Bonuses = Runtime.Field(Self, FieldId::HeroStatsSkillAttributes);

	for (int Attribute = 0; Attribute < 4; ++Attribute)
	{
		Runtime.At(Bonuses, Attribute) = 0;
	}

	for (int Slot = 0; Slot < 4; ++Slot)
	{
		const GameValue Assigned = SaveGameLogic::ReadSkill(Runtime, Slot);

		if (HeroSkillLogic::GetSkillIndex(Runtime, Assigned) == 8)
		{
			const GameValue AuraBonus = HeroSkillLogic::ValueAtLevel(Runtime, Assigned, 1);
			Runtime.At(Bonuses, 0) = AuraBonus;
			Runtime.At(Bonuses, 3) = AuraBonus;
			break;
		}
	}

	const GameValue Profession = Runtime.Field(Self, FieldId::HeroStatsClassIndex);
	const GameValue Definition = Runtime.At(Runtime.Static(Kind::GameData, Shared::HeroClasses), Profession);
	constexpr std::array<int, 6> OutputFields = {FieldId::HeroStatsBaseAttack,
		FieldId::HeroStatsBaseDefense,
		FieldId::HeroStatsBaseCriticalChance,
		FieldId::HeroStatsBaseEvasion,
		FieldId::HeroStatsBaseHealth,
		FieldId::HeroStatsMaxResource};
	std::array<GameValue, 6> Derived{};
	Derived[4] = Runtime.Field(Definition, FieldId::HeroDefinitionSkillFactor) * CombatUnits::BasisPoints;
	Derived[5] = Runtime.Field(Definition, FieldId::HeroDefinitionSkillGrowth) * CombatUnits::BasisPoints;

	for (int Attribute = 0; Attribute < 4; ++Attribute)
	{
		const GameValue Points = HeroStatsLogic::CombinedAttribute(Runtime, Self, Attribute);
		const std::array<int, 6>& Factors = Gameplay::Scaling.at(Profession * 4 + Attribute);

		for (size_t Stat = 0; Stat < Derived.size(); ++Stat)
		{
			Derived[Stat] += Points * Factors[Stat];
		}
	}

	for (size_t Stat = 0; Stat < Derived.size(); ++Stat)
	{
		Runtime.Field(Self, OutputFields[Stat]) = Derived[Stat];
	}
}

GameValue HeroStatsLogic::SecondAttribute(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BaseSecondAttribute = HeroStatsLogic::BaseSecondAttribute(Runtime, Self);
	return IntMath::Add(BaseSecondAttribute, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), 1));
}

void HeroStatsLogic::SetExperience(Engine& Runtime, GameValue Self, GameValue NewExperience)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroStatsExperience) = NewExperience;
}

void HeroStatsLogic::SetLevel(Engine& Runtime, GameValue Self, GameValue NewLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroStatsLevel) = std::min<GameValue>(CombatRules::HeroLevelCap, NewLevel);
}

void HeroStatsLogic::SetSkillPoints(Engine& Runtime, GameValue Self, GameValue NewSkillPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroStatsSkillPoints) = NewSkillPoints;
}

GameValue HeroStatsLogic::Snapshot(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HeroStats = Runtime.New(Kind::HeroStats);
	HeroStatsLogic::InitializeClassStats(Runtime, HeroStats, Runtime.Field(Self, FieldId::HeroStatsClassIndex));
	Runtime.Field(HeroStats, FieldId::HeroStatsLevel) = Runtime.Field(Self, FieldId::HeroStatsLevel);
	Runtime.Field(HeroStats, FieldId::HeroStatsExperience) = Runtime.Field(Self, FieldId::HeroStatsExperience);
	const GameValue AllocatedAttributes = Runtime.Field(HeroStats, FieldId::HeroStatsAllocatedAttributes);
	Runtime.At(AllocatedAttributes, 0) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes), 0);
	const GameValue AllocatedAttributes2 = Runtime.Field(HeroStats, FieldId::HeroStatsAllocatedAttributes);
	Runtime.At(AllocatedAttributes2, 1) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes), 1);
	const GameValue AllocatedAttributes3 = Runtime.Field(HeroStats, FieldId::HeroStatsAllocatedAttributes);
	Runtime.At(AllocatedAttributes3, 2) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes), 2);
	const GameValue AllocatedAttributes4 = Runtime.Field(HeroStats, FieldId::HeroStatsAllocatedAttributes);
	Runtime.At(AllocatedAttributes4, 3) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes), 3);
	const GameValue EquipmentAttributes = Runtime.Field(HeroStats, FieldId::HeroStatsEquipmentAttributes);
	Runtime.At(EquipmentAttributes, 0) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), 0);
	const GameValue EquipmentAttributes2 = Runtime.Field(HeroStats, FieldId::HeroStatsEquipmentAttributes);
	Runtime.At(EquipmentAttributes2, 1) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), 1);
	const GameValue EquipmentAttributes3 = Runtime.Field(HeroStats, FieldId::HeroStatsEquipmentAttributes);
	Runtime.At(EquipmentAttributes3, 2) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), 2);
	const GameValue EquipmentAttributes4 = Runtime.Field(HeroStats, FieldId::HeroStatsEquipmentAttributes);
	Runtime.At(EquipmentAttributes4, 3) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), 3);
	const GameValue SkillAttributes = Runtime.Field(HeroStats, FieldId::HeroStatsSkillAttributes);
	Runtime.At(SkillAttributes, 0) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkillAttributes), 0);
	const GameValue SkillAttributes2 = Runtime.Field(HeroStats, FieldId::HeroStatsSkillAttributes);
	Runtime.At(SkillAttributes2, 1) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkillAttributes), 1);
	const GameValue SkillAttributes3 = Runtime.Field(HeroStats, FieldId::HeroStatsSkillAttributes);
	Runtime.At(SkillAttributes3, 2) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkillAttributes), 2);
	const GameValue SkillAttributes4 = Runtime.Field(HeroStats, FieldId::HeroStatsSkillAttributes);
	Runtime.At(SkillAttributes4, 3) = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkillAttributes), 3);
	Runtime.Field(HeroStats, FieldId::HeroStatsBaseHealth) = Runtime.Field(Self, FieldId::HeroStatsBaseHealth);
	Runtime.Field(HeroStats, FieldId::HeroStatsMaxResource) = Runtime.Field(Self, FieldId::HeroStatsMaxResource);
	Runtime.Field(HeroStats, FieldId::HeroStatsBaseAttack) = Runtime.Field(Self, FieldId::HeroStatsBaseAttack);
	Runtime.Field(HeroStats, FieldId::HeroStatsBaseDefense) = Runtime.Field(Self, FieldId::HeroStatsBaseDefense);
	Runtime.Field(HeroStats, FieldId::HeroStatsBaseEvasion) = Runtime.Field(Self, FieldId::HeroStatsBaseEvasion);
	Runtime.Field(HeroStats, FieldId::HeroStatsBaseCriticalChance) =
		Runtime.Field(Self, FieldId::HeroStatsBaseCriticalChance);
	Runtime.Field(HeroStats, FieldId::HeroStatsHealthBonus) = Runtime.Field(Self, FieldId::HeroStatsHealthBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsWeaponBonus) = Runtime.Field(Self, FieldId::HeroStatsWeaponBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsArmorBonus) = Runtime.Field(Self, FieldId::HeroStatsArmorBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsElementBonus) = Runtime.Field(Self, FieldId::HeroStatsElementBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsDefenseBonus) = Runtime.Field(Self, FieldId::HeroStatsDefenseBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsFireBonus) = Runtime.Field(Self, FieldId::HeroStatsFireBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsIceBonus) = Runtime.Field(Self, FieldId::HeroStatsIceBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsLightningBonus) = Runtime.Field(Self, FieldId::HeroStatsLightningBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsFireResistance) = Runtime.Field(Self, FieldId::HeroStatsFireResistance);
	Runtime.Field(HeroStats, FieldId::HeroStatsIceResistance) = Runtime.Field(Self, FieldId::HeroStatsIceResistance);
	Runtime.Field(HeroStats, FieldId::HeroStatsLightningResistance) =
		Runtime.Field(Self, FieldId::HeroStatsLightningResistance);
	Runtime.Field(HeroStats, FieldId::HeroStatsDemonDamageBonus) =
		Runtime.Field(Self, FieldId::HeroStatsDemonDamageBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsUndeadDamageBonus) =
		Runtime.Field(Self, FieldId::HeroStatsUndeadDamageBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsUndeadReduction) =
		Runtime.Field(Self, FieldId::HeroStatsUndeadReduction);
	Runtime.Field(HeroStats, FieldId::HeroStatsDemonReduction) = Runtime.Field(Self, FieldId::HeroStatsDemonReduction);
	Runtime.Field(HeroStats, FieldId::HeroStatsCriticalChanceBonus) =
		Runtime.Field(Self, FieldId::HeroStatsCriticalChanceBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsLifeSteal) = Runtime.Field(Self, FieldId::HeroStatsLifeSteal);
	Runtime.Field(HeroStats, FieldId::HeroStatsSkillLevelBonus) =
		Runtime.Field(Self, FieldId::HeroStatsSkillLevelBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsStunChance) = Runtime.Field(Self, FieldId::HeroStatsStunChance);
	Runtime.Field(HeroStats, FieldId::HeroStatsEvasionBonus) = Runtime.Field(Self, FieldId::HeroStatsEvasionBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsAccuracyBonus) = Runtime.Field(Self, FieldId::HeroStatsAccuracyBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsDropRateBonus) = Runtime.Field(Self, FieldId::HeroStatsDropRateBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsResourceRecoveryBonus) =
		Runtime.Field(Self, FieldId::HeroStatsResourceRecoveryBonus);
	Runtime.Field(HeroStats, FieldId::HeroStatsBaseResistance) = Runtime.Field(Self, FieldId::HeroStatsBaseResistance);

	HeroStatsLogic::RecalculateEquipmentStats(Runtime, HeroStats);
	return HeroStats;
}

GameValue HeroStatsLogic::ThirdAttribute(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AllocatedThirdAttribute = HeroStatsLogic::AllocatedThirdAttribute(Runtime, Self);
	return IntMath::Add(
		AllocatedThirdAttribute, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsEquipmentAttributes), 2));
}

void HeroStatsLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::HeroStatsClassIndex));
	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::HeroStatsLevel));
	Runtime.WriteInt(DataOutputStream, Runtime.Field(Self, FieldId::HeroStatsExperience));
	Runtime.WriteShort(DataOutputStream, Runtime.Field(Self, FieldId::HeroStatsAttributePoints));
	Runtime.WriteShort(DataOutputStream, Runtime.Field(Self, FieldId::HeroStatsSkillPoints));
	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::HeroStatsTotalAttributePoints));
	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::HeroStatsTotalSkillPoints));

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes));
		Index = IntMath::Add(Index, 1))
	{
		Runtime.WriteByte(
			DataOutputStream, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAllocatedAttributes), Index));
	}
}

void SaveGameLogic::AddGold(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Coins = Runtime.Static(Kind::SaveGame, Shared::SaveGameCoins);
	const GameValue Slot = Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot);
	// A pickup or a sale at the signed 32-bit save limit must not wrap the balance negative.
	GameValue& Balance = Runtime.At(Coins, Slot);
	Balance = std::min<GameValue>(Balance + Index, INT32_MAX);
}

bool SaveGameLogic::AddToBag(Engine& Runtime, GameValue Equipment)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	for (GameValue RecordIndex = 0; RecordIndex < 64; RecordIndex = IntMath::Add(RecordIndex, 1))
	{
		const GameValue ScaledRecordIndex = Runtime.Divide(RecordIndex, 16);
		const GameValue BagPages = Runtime.Static(Kind::SaveGame, Shared::SaveGameBagPages);

		if (BagPageLogic::IsUnlocked(Runtime,
				Runtime.At(Runtime.At(BagPages, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)),
					ScaledRecordIndex)) == 0)
		{
			return false;
		}

		const GameValue Backpacks = Runtime.Static(Kind::SaveGame, Shared::SaveGameBackpacks);

		if (EquipmentLogic::IsEmpty(Runtime,
				Runtime.At(Runtime.At(Backpacks, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), RecordIndex)) !=
			0)
		{
			const GameValue Records = Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords);
			const GameValue Record = Runtime.At(Records, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
			HeroRecordLogic::SetFlag(Runtime, Record, EquipmentLogic::DefinitionIndex(Runtime, Equipment));
			const GameValue Backpacks2 = Runtime.Static(Kind::SaveGame, Shared::SaveGameBackpacks);
			EquipmentLogic::CopyFrom(Runtime,
				Runtime.At(Runtime.At(Backpacks2, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), RecordIndex),
				Equipment);
			return true;
		}
	}

	return false;
}

GameValue SaveGameLogic::BagItem(Engine& Runtime, GameValue PageIndex, GameValue SlotIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue BagSlot = IntMath::Add(IntMath::ShiftLeft(PageIndex, 4), SlotIndex);
	const GameValue Backpacks = Runtime.Static(Kind::SaveGame, Shared::SaveGameBackpacks);
	return Runtime.At(Runtime.At(Backpacks, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), BagSlot);
}

GameValue SaveGameLogic::BagPageAt(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue BagPages = Runtime.Static(Kind::SaveGame, Shared::SaveGameBagPages);
	return Runtime.At(Runtime.At(BagPages, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), Index);
}

void SaveGameLogic::CompleteTutorial(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue TutorialComplete = Runtime.Static(Kind::SaveGame, Shared::SaveGameTutorialComplete);
	Runtime.At(TutorialComplete, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)) = int8_t(1);
}

GameValue SaveGameLogic::CurrentHero(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Heroes = Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes);
	return Runtime.At(Heroes, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

GameValue SaveGameLogic::CurrentSetBonus(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Equipped = Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped);
	return EquipmentLogic::FindSetBonus(
		Runtime, Runtime.At(Equipped, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)));
}

GameValue SaveGameLogic::CurrentSlot(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot);
}

GameValue SaveGameLogic::EquippedItem(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Equipped = Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped);
	return Runtime.At(Runtime.At(Equipped, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), Index);
}

GameValue SaveGameLogic::ExperienceForLevel(Engine& Runtime, GameValue HeroLevel)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	if (HeroLevel <= 0)
	{
		return 0;
	}

	return std::max<GameValue>(1, IntMath::ShiftRight(IntMath::Multiply(HeroLevel, HeroLevel), 1));
}

GameValue SaveGameLogic::FindSkillShortcut(Engine& Runtime, GameValue HeroSkill)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	GameValue RecordIndex = 0;

	while (true)
	{
		const GameValue SkillShortcuts = Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts);

		if (RecordIndex <
			Runtime.Length(Runtime.At(SkillShortcuts, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot))))
		{
			const GameValue SkillShortcuts2 = Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts);
			const GameValue SlotEntry = Runtime.At(
				Runtime.At(SkillShortcuts2, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), RecordIndex);

			if (SlotEntry == HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill))
			{
				return RecordIndex;
			}
			else
			{
				RecordIndex = IntMath::Add(RecordIndex, 1);
			}
		}
		else
		{
			break;
		}
	}

	return -1;
}

GameValue SaveGameLogic::GetDifficulty(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Static(Kind::SaveGame, Shared::SaveGameDifficulty);
}

GameValue SaveGameLogic::GetSlotValueAt(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSlotValues), Index);
}

GameValue SaveGameLogic::Gold(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Coins = Runtime.Static(Kind::SaveGame, Shared::SaveGameCoins);
	return Runtime.At(Coins, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

bool SaveGameLogic::HasAffixBoost(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Static(Kind::SaveGame, Shared::SaveGameAffixBoost);
}

bool SaveGameLogic::HasCompletedTutorial(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue TutorialComplete = Runtime.Static(Kind::SaveGame, Shared::SaveGameTutorialComplete);
	return Runtime.At(TutorialComplete, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

bool SaveGameLogic::HasHero(Engine& Runtime, GameValue Slot)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameOccupied), Slot);
}

bool SaveGameLogic::HasRewardBoost(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Static(Kind::SaveGame, Shared::SaveGameRewardBoost);
}

GameValue SaveGameLogic::HeroStatsAt(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes), Index);
}

GameValue SaveGameLogic::HighestDifficulty(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue UnlockedDifficulty = Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulty);
	return Runtime.At(UnlockedDifficulty, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

void SaveGameLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.Static(Kind::SaveGame, Shared::SaveGameRewardBoost) = 0;
	Runtime.Static(Kind::SaveGame, Shared::SaveGameAffixBoost) = 0;
	Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedOptionThree) = 0;
	Runtime.Static(Kind::SaveGame, Shared::SaveGameStarterPack) = 0;
	Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedOptionFive) = 0;
	Runtime.Static(Kind::SaveGame, Shared::SaveGameSystemValues) = Runtime.Array(Kind::ArrayOfInt, 9);
	const GameValue SlotValues = Runtime.Array(Kind::ArrayOfInt, 100);
	Runtime.WriteRow(SlotValues, 0, GameTables::SaveGameSlotValues);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameSlotValues) = SlotValues;
}

void SaveGameLogic::InitializeSaveState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SaveGameLogic::InitializeWarehouse(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue WarehouseData = Runtime.New(Kind::WarehouseData);
	WarehouseDataLogic::BuildWarehouseData(Runtime, WarehouseData);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameWarehouse) = WarehouseData;
	Runtime.Static(Kind::SaveGame, Shared::SaveGameStoredItems) = Runtime.Array(Kind::ArrayOfObject, 48);

	for (GameValue SlotIndex = 0; SlotIndex < 48; SlotIndex = IntMath::Add(SlotIndex, 1))
	{
		const GameValue StoredItems = Runtime.Static(Kind::SaveGame, Shared::SaveGameStoredItems);
		const GameValue Equipment = Runtime.New(Kind::Equipment);
		EquipmentLogic::InitializeEmptySlot(Runtime, Equipment);
		Runtime.At(StoredItems, SlotIndex) = Equipment;
	}

	Runtime.Static(Kind::SaveGame, Shared::SaveGameTownProgress) = Runtime.Array(Kind::ArrayOfInt, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameTutorialComplete) = Runtime.Array(Kind::ArrayOfBool, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameOccupied) = Runtime.Array(Kind::ArrayOfBool, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped) = Runtime.Matrix(Kind::ArrayOfObject, {3, 5});
	Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes) = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameCoins) = Runtime.Array(Kind::ArrayOfInt, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameQuests) = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords) = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameBagPages) = Runtime.Matrix(Kind::ArrayOfObject, {3, 4});
	Runtime.Static(Kind::SaveGame, Shared::SaveGameBackpacks) = Runtime.Matrix(Kind::ArrayOfObject, {3, 64});
	Runtime.Static(Kind::SaveGame, Shared::SaveGameSkills) = Runtime.Matrix(Kind::ArrayOfObject, {3, 10});
	Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts) = Runtime.Matrix(Kind::ArrayOfByte, {3, 4});
	Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCounts) = Runtime.Array(Kind::ArrayOfByte, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCapacities) = Runtime.Array(Kind::ArrayOfByte, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulties) = Runtime.Array(Kind::ArrayOfByte, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedSlotCounters) = Runtime.Array(Kind::ArrayOfInt, 3);
	Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulty) = Runtime.Array(Kind::ArrayOfInt, 3);

	for (GameValue RecordIndex = 0; RecordIndex < 3; RecordIndex = IntMath::Add(RecordIndex, 1))
	{
		Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameOccupied), RecordIndex) = int8_t(0);

		for (GameValue RecordIndex2 = 0; RecordIndex2 < 5; RecordIndex2 = IntMath::Add(RecordIndex2, 1))
		{
			const GameValue EquippedEntry =
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped), RecordIndex);
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::RollEquipmentInstance(Runtime,
				Equipment,
				Runtime.At(Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::HeroClasses), RecordIndex),
							   FieldId::HeroDefinitionInitialValues),
					RecordIndex2));
			Runtime.At(EquippedEntry, RecordIndex2) = Equipment;
		}

		Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameCoins), RecordIndex) = Rewards::StartingGold;
		const GameValue Quests = Runtime.Static(Kind::SaveGame, Shared::SaveGameQuests);
		const GameValue ProgressData = Runtime.New(Kind::ProgressData);
		ProgressDataLogic::BuildProgressData(Runtime, ProgressData);
		Runtime.At(Quests, RecordIndex) = ProgressData;
		const GameValue Records = Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords);
		const GameValue HeroRecord = Runtime.New(Kind::HeroRecord);
		HeroRecordLogic::BuildHeroRecord(Runtime, HeroRecord);
		Runtime.At(Records, RecordIndex) = HeroRecord;

		for (GameValue RecordIndex3 = 0; RecordIndex3 < 5; RecordIndex3 = IntMath::Add(RecordIndex3, 1))
		{
			const GameValue Record = Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords), RecordIndex);
			HeroRecordLogic::SetFlag(Runtime,
				Record,
				EquipmentLogic::DefinitionIndex(Runtime,
					Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped), RecordIndex),
						RecordIndex3)));
		}

		for (GameValue RecordIndex4 = 0; RecordIndex4 < 4; RecordIndex4 = IntMath::Add(RecordIndex4, 1))
		{
			const GameValue SlotBagPages =
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameBagPages), RecordIndex);
			const GameValue BagPage = Runtime.New(Kind::BagPage);
			const GameValue StartingValues = Runtime.Static(Kind::HeroStats, Shared::HeroStatsStartingValues);
			const GameValue StarterPackIndex = Runtime.Static(Kind::SaveGame, Shared::SaveGameStarterPack) != 0;
			BagPageLogic::BuildBagPage(
				Runtime, BagPage, Runtime.At(Runtime.At(StartingValues, StarterPackIndex), RecordIndex4));
			Runtime.At(SlotBagPages, RecordIndex4) = BagPage;
		}

		for (GameValue RecordIndex5 = 0; RecordIndex5 < 64; RecordIndex5 = IntMath::Add(RecordIndex5, 1))
		{
			const GameValue Backpack =
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameBackpacks), RecordIndex);
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::InitializeEmptySlot(Runtime, Equipment);
			Runtime.At(Backpack, RecordIndex5) = Equipment;
		}

		for (GameValue RecordIndex6 = 0; RecordIndex6 < 10; RecordIndex6 = IntMath::Add(RecordIndex6, 1))
		{
			const GameValue Skill = Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSkills), RecordIndex);
			const GameValue HeroSkill = Runtime.New(Kind::HeroSkill);
			HeroSkillLogic::AssignSkillDefinition(
				Runtime, HeroSkill, IntMath::Add(IntMath::Multiply(RecordIndex, 10), RecordIndex6), 0);
			Runtime.At(Skill, RecordIndex6) = HeroSkill;
		}

		for (GameValue RecordIndex7 = 0; RecordIndex7 < 4; RecordIndex7 = IntMath::Add(RecordIndex7, 1))
		{
			Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts), RecordIndex),
				RecordIndex7) = int8_t(-1);
		}

		Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCounts), RecordIndex) =
			int8_t(Rewards::StartingPotionCount);
		const GameValue PotionCapacities = Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCapacities);
		const GameValue InitialPotionCapacity = Runtime.Static(Kind::SaveGame, Shared::SaveGameStarterPack) != 0
			? Rewards::StarterPackPotionCapacity
			: Rewards::NormalPotionCapacity;
		Runtime.At(PotionCapacities, RecordIndex) = int8_t(InitialPotionCapacity);
		Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulties), RecordIndex) = int8_t(0);
		Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedSlotCounters), RecordIndex) = 3;
		const GameValue Heroes = Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes);
		const GameValue HeroStats = Runtime.New(Kind::HeroStats);
		HeroStatsLogic::InitializeClassStats(Runtime, HeroStats, RecordIndex);
		Runtime.At(Heroes, RecordIndex) = HeroStats;
	}
}

bool SaveGameLogic::IsEquipped(Engine& Runtime, GameValue Equipment)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	GameValue RecordIndex = 0;

	while (true)
	{
		const GameValue Equipped = Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped);

		if (RecordIndex >= Runtime.Length(Runtime.At(Equipped, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot))))
		{
			break;
		}
		else
		{
			const GameValue Equipped2 = Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped);

			if (Equipment ==
				Runtime.At(Runtime.At(Equipped2, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), RecordIndex))
			{
				return true;
			}
			else
			{
				RecordIndex = IntMath::Add(RecordIndex, 1);
			}
		}
	}

	return false;
}

// The legacy equipment record has no quality byte. Append QTY1 to the hero
// record only when a manual choice exists. Old readers stop after the third slot.
static constexpr int QualityTag = 0x51545931;
static constexpr int SavedLocations = 5 + 64;
static constexpr int QualityCount = 3 * SavedLocations;

static GameValue SavedEquipment(Engine& Runtime, int Index)
{
	const int Location = Index % SavedLocations;
	const GameValue Items =
		Runtime.Static(Kind::SaveGame, Location < 5 ? Shared::SaveGameEquipped : Shared::SaveGameBackpacks);
	return Runtime.At(Runtime.At(Items, Index / SavedLocations), Location < 5 ? Location : Location - 5);
}

static void ReadQualities(Engine& Runtime, GameValue Stream)
{
	if (Runtime.RemainingBytes(Stream) != sizeof(int32_t) + QualityCount || Runtime.ReadInt(Stream) != QualityTag)
	{
		return;
	}

	std::array<int, QualityCount> Choices{};

	for (int& Value : Choices)
	{
		Value = int(Runtime.ReadUnsignedByte(Stream));

		if (Value > 5)
		{
			return;
		}
	}

	for (int Index = 0; Index < QualityCount; ++Index)
	{
		if (Choices[Index])
		{
			const GameValue Item = SavedEquipment(Runtime, Index);
			Runtime.Field(Item, FieldId::EquipmentQualityOverride) = Choices[Index];
			EquipmentLogic::RefreshQuality(Runtime, Item);
		}
	}
}

static void WriteQualities(Engine& Runtime, GameValue Stream)
{
	std::array<int, QualityCount> Choices{};
	bool Customized = false;

	for (int Index = 0; Index < QualityCount; ++Index)
	{
		const GameValue Item = SavedEquipment(Runtime, Index);
		Choices[Index] = int(Runtime.Field(Item, FieldId::EquipmentQualityOverride));
		Customized |= Choices[Index] != 0;
	}

	if (Customized)
	{
		Runtime.WriteInt(Stream, QualityTag);

		for (int Value : Choices)
		{
			Runtime.WriteByte(Stream, Value);
		}
	}
}

bool SaveGameLogic::LoadHeroes(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	GameValue OpenStore = 0;
	GameValue OpenReader = 0;

	try
	{
		const GameValue Store = Runtime.OpenRecordStore(Runtime.Intern(GameResource::HeroStore), 1);
		OpenStore = Store;

		if (Runtime.RecordCount(Store) <= 0)
		{
			OpenReader = 0;

			OpenStore = 0;

			return false;
		}

		const GameValue Record = Runtime.ReadRecord(Store, 1);
		const GameValue ByteArrayInputStream = Runtime.New(Kind::ByteArrayInputStream);
		Runtime.OpenByteInput(ByteArrayInputStream, Record);
		OpenReader = ByteArrayInputStream;
		const GameValue DataInputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(DataInputStream, ByteArrayInputStream);

		for (GameValue RecordIndex = 0; RecordIndex < 3; RecordIndex = IntMath::Add(RecordIndex, 1))
		{
			const GameValue Occupied = Runtime.Static(Kind::SaveGame, Shared::SaveGameOccupied);
			Runtime.At(Occupied, RecordIndex) = int8_t(Runtime.ReadBoolean(DataInputStream));
			const GameValue TownProgress = Runtime.Static(Kind::SaveGame, Shared::SaveGameTownProgress);
			Runtime.At(TownProgress, RecordIndex) = Runtime.ReadInt(DataInputStream);
			const GameValue TutorialComplete = Runtime.Static(Kind::SaveGame, Shared::SaveGameTutorialComplete);
			Runtime.At(TutorialComplete, RecordIndex) = int8_t(Runtime.ReadBoolean(DataInputStream));
			const GameValue Coins = Runtime.Static(Kind::SaveGame, Shared::SaveGameCoins);
			Runtime.At(Coins, RecordIndex) = Runtime.ReadInt(DataInputStream);
			ProgressDataLogic::ReadRecord(Runtime,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameQuests), RecordIndex),
				DataInputStream);
			HeroRecordLogic::ReadRecord(Runtime,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords), RecordIndex),
				DataInputStream);

			for (GameValue RecordIndex2 = 0; RecordIndex2 < 4; RecordIndex2 = IntMath::Add(RecordIndex2, 1))
			{
				BagPageLogic::ReadRecord(Runtime,
					Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameBagPages), RecordIndex),
						RecordIndex2),
					DataInputStream);
			}

			for (GameValue RecordIndex3 = 0; RecordIndex3 < 64; RecordIndex3 = IntMath::Add(RecordIndex3, 1))
			{
				EquipmentLogic::ReadRecord(Runtime,
					Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameBackpacks), RecordIndex),
						RecordIndex3),
					DataInputStream);
			}

			for (GameValue RecordIndex4 = 0; RecordIndex4 < 5; RecordIndex4 = IntMath::Add(RecordIndex4, 1))
			{
				EquipmentLogic::ReadRecord(Runtime,
					Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped), RecordIndex),
						RecordIndex4),
					DataInputStream);
			}

			for (GameValue RecordIndex5 = 0; RecordIndex5 < 10; RecordIndex5 = IntMath::Add(RecordIndex5, 1))
			{
				HeroSkillLogic::ReadRecord(Runtime,
					Runtime.At(
						Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSkills), RecordIndex), RecordIndex5),
					DataInputStream);
			}

			for (GameValue RecordIndex6 = 0; RecordIndex6 < 4; RecordIndex6 = IntMath::Add(RecordIndex6, 1))
			{
				const GameValue SkillShortcut =
					Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts), RecordIndex);
				Runtime.At(SkillShortcut, RecordIndex6) = int8_t(Runtime.ReadByte(DataInputStream));
			}

			HeroStatsLogic::ReadRecord(Runtime,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes), RecordIndex),
				DataInputStream);
			const GameValue PotionCounts = Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCounts);
			Runtime.At(PotionCounts, RecordIndex) = int8_t(Runtime.ReadByte(DataInputStream));
			const GameValue PotionCapacities = Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCapacities);
			Runtime.At(PotionCapacities, RecordIndex) = int8_t(Runtime.ReadByte(DataInputStream));
			const GameValue UnlockedDifficulties = Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulties);
			Runtime.At(UnlockedDifficulties, RecordIndex) = int8_t(Runtime.ReadByte(DataInputStream));
			const GameValue ReservedSlotCounters = Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedSlotCounters);
			Runtime.At(ReservedSlotCounters, RecordIndex) = Runtime.ReadInt(DataInputStream);
			const GameValue UnlockedDifficulty = Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulty);
			Runtime.At(UnlockedDifficulty, RecordIndex) = Runtime.ReadInt(DataInputStream);
		}

		ReadQualities(Runtime, DataInputStream);
		OpenReader = 0;

		OpenStore = 0;

		return true;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtError = Error.ExceptionObject;

		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		try
		{
			if (OpenReader != 0)
			{
			}
		}

		catch (const Fault& Error)
		{
			if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
			{
				throw;
			}
		}

		Runtime.LogException(CaughtError);
		return false;
	}
}

bool SaveGameLogic::LoadSystem(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	GameValue OpenStore = 0;
	GameValue OpenReader = 0;

	try
	{
		const GameValue Store = Runtime.OpenRecordStore(Runtime.Intern(GameResource::SystemStore), 1);
		OpenStore = Store;

		if (Runtime.RecordCount(Store) <= 0)
		{
			OpenReader = 0;

			OpenStore = 0;

			return false;
		}

		const GameValue Record = Runtime.ReadRecord(Store, 1);
		const GameValue ByteArrayInputStream = Runtime.New(Kind::ByteArrayInputStream);
		Runtime.OpenByteInput(ByteArrayInputStream, Record);
		OpenReader = ByteArrayInputStream;
		const GameValue DataInputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(DataInputStream, ByteArrayInputStream);
		WarehouseDataLogic::ReadRecord(
			Runtime, Runtime.Static(Kind::SaveGame, Shared::SaveGameWarehouse), DataInputStream);

		for (GameValue SlotIndex = 0; SlotIndex < 48; SlotIndex = IntMath::Add(SlotIndex, 1))
		{
			EquipmentLogic::ReadRecord(Runtime,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameStoredItems), SlotIndex),
				DataInputStream);
		}

		Runtime.Static(Kind::SaveGame, Shared::SaveGameRewardBoost) = Runtime.ReadBoolean(DataInputStream);
		Runtime.Static(Kind::SaveGame, Shared::SaveGameAffixBoost) = Runtime.ReadBoolean(DataInputStream);
		Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedOptionThree) = Runtime.ReadBoolean(DataInputStream);
		Runtime.Static(Kind::SaveGame, Shared::SaveGameStarterPack) = Runtime.ReadBoolean(DataInputStream);
		Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedOptionFive) = Runtime.ReadBoolean(DataInputStream);

		for (GameValue RecordIndex = 0;
			RecordIndex < Runtime.Length(Runtime.Static(Kind::SaveGame, Shared::SaveGameSystemValues));
			RecordIndex = IntMath::Add(RecordIndex, 1))
		{
			const GameValue SystemValues = Runtime.Static(Kind::SaveGame, Shared::SaveGameSystemValues);
			Runtime.At(SystemValues, RecordIndex) = Runtime.ReadByte(DataInputStream);
		}

		OpenReader = 0;

		OpenStore = 0;

		return true;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtError = Error.ExceptionObject;

		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		try
		{
			if (OpenReader != 0)
			{
			}
		}

		catch (const Fault& Error)
		{
			if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
			{
				throw;
			}
		}

		Runtime.LogException(CaughtError);
		return false;
	}
}

GameValue SaveGameLogic::PotionCapacity(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue PotionCapacities = Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCapacities);
	return Runtime.At(PotionCapacities, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

GameValue SaveGameLogic::PotionCount(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue PotionCounts = Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCounts);
	return Runtime.At(PotionCounts, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

GameValue SaveGameLogic::ReadEquipment(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped), Index), 0);
}

GameValue SaveGameLogic::ReadHeroRecord(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Records = Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords);
	return Runtime.At(Records, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

GameValue SaveGameLogic::ReadProgress(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Quests = Runtime.Static(Kind::SaveGame, Shared::SaveGameQuests);
	return Runtime.At(Quests, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

GameValue SaveGameLogic::ReadSkill(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SkillShortcuts = Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts);

	if (Runtime.At(Runtime.At(SkillShortcuts, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), Index) < 0)
	{
		return Runtime.Static(Kind::HeroSkill, Shared::EmptyHeroSkill);
	}

	const GameValue SkillShortcuts2 = Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts);
	const GameValue SlotEntry =
		Runtime.At(Runtime.At(SkillShortcuts2, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), Index);
	const GameValue SkillValues = Runtime.Static(Kind::HeroSkill, Shared::HeroSkillSkillValues);
	const GameValue Heroes = Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes);
	return SaveGameLogic::ReadSlotSkill(Runtime,
		IntMath::Subtract(SlotEntry,
			Runtime.At(SkillValues,
				HeroStatsLogic::HeroClass(
					Runtime, Runtime.At(Heroes, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot))))));
}

GameValue SaveGameLogic::ReadSlotSkill(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Skills = Runtime.Static(Kind::SaveGame, Shared::SaveGameSkills);
	return Runtime.At(Runtime.At(Skills, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), Index);
}

void SaveGameLogic::ResetSlot(Engine& Runtime, GameValue Slot)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameOccupied), Slot) = int8_t(0);
	Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameTownProgress), Slot) = 0;
	Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameTutorialComplete), Slot) = int8_t(0);

	for (GameValue RecordIndex = 0; RecordIndex < 5; RecordIndex = IntMath::Add(RecordIndex, 1))
	{
		const GameValue EquippedEntry = Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped), Slot);
		const GameValue Equipment = Runtime.New(Kind::Equipment);
		EquipmentLogic::RollEquipmentInstance(Runtime,
			Equipment,
			Runtime.At(Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::HeroClasses), Slot),
						   FieldId::HeroDefinitionInitialValues),
				RecordIndex));
		Runtime.At(EquippedEntry, RecordIndex) = Equipment;
	}

	for (GameValue RecordIndex2 = 0; RecordIndex2 < 4; RecordIndex2 = IntMath::Add(RecordIndex2, 1))
	{
		const GameValue SlotBagPages = Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameBagPages), Slot);
		const GameValue BagPage = Runtime.New(Kind::BagPage);
		const GameValue StartingValues = Runtime.Static(Kind::HeroStats, Shared::HeroStatsStartingValues);
		const GameValue StarterPackIndex = Runtime.Static(Kind::SaveGame, Shared::SaveGameStarterPack) != 0;
		BagPageLogic::BuildBagPage(
			Runtime, BagPage, Runtime.At(Runtime.At(StartingValues, StarterPackIndex), RecordIndex2));
		Runtime.At(SlotBagPages, RecordIndex2) = BagPage;
	}

	for (GameValue RecordIndex3 = 0; RecordIndex3 < 64; RecordIndex3 = IntMath::Add(RecordIndex3, 1))
	{
		const GameValue Backpack = Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameBackpacks), Slot);
		const GameValue Equipment = Runtime.New(Kind::Equipment);
		EquipmentLogic::InitializeEmptySlot(Runtime, Equipment);
		Runtime.At(Backpack, RecordIndex3) = Equipment;
	}

	for (GameValue RecordIndex4 = 0; RecordIndex4 < 10; RecordIndex4 = IntMath::Add(RecordIndex4, 1))
	{
		const GameValue Skill = Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSkills), Slot);
		const GameValue HeroSkill = Runtime.New(Kind::HeroSkill);
		HeroSkillLogic::AssignSkillDefinition(
			Runtime, HeroSkill, IntMath::Add(IntMath::Multiply(Slot, 10), RecordIndex4), 0);
		Runtime.At(Skill, RecordIndex4) = HeroSkill;
	}

	for (GameValue RecordIndex5 = 0; RecordIndex5 < 4; RecordIndex5 = IntMath::Add(RecordIndex5, 1))
	{
		Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts), Slot), RecordIndex5) =
			int8_t(-1);
	}

	const GameValue Heroes = Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes);
	const GameValue HeroStats = Runtime.New(Kind::HeroStats);
	HeroStatsLogic::InitializeClassStats(Runtime, HeroStats, Slot);
	Runtime.At(Heroes, Slot) = HeroStats;
	Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameCoins), Slot) = Rewards::StartingGold;
	const GameValue Quests = Runtime.Static(Kind::SaveGame, Shared::SaveGameQuests);
	const GameValue ProgressData = Runtime.New(Kind::ProgressData);
	ProgressDataLogic::BuildProgressData(Runtime, ProgressData);
	Runtime.At(Quests, Slot) = ProgressData;
	const GameValue Records = Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords);
	const GameValue HeroRecord = Runtime.New(Kind::HeroRecord);
	HeroRecordLogic::BuildHeroRecord(Runtime, HeroRecord);
	Runtime.At(Records, Slot) = HeroRecord;

	for (GameValue RecordIndex6 = 0; RecordIndex6 < 5; RecordIndex6 = IntMath::Add(RecordIndex6, 1))
	{
		const GameValue Record = Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords), Slot);
		HeroRecordLogic::SetFlag(Runtime,
			Record,
			EquipmentLogic::DefinitionIndex(Runtime,
				Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped), Slot), RecordIndex6)));
	}

	Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCounts), Slot) =
		int8_t(Rewards::StartingPotionCount);
	const GameValue PotionCapacities = Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCapacities);
	const GameValue InitialPotionCapacity = Runtime.Static(Kind::SaveGame, Shared::SaveGameStarterPack) != 0
		? Rewards::StarterPackPotionCapacity
		: Rewards::NormalPotionCapacity;
	Runtime.At(PotionCapacities, Slot) = int8_t(InitialPotionCapacity);
	Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulties), Slot) = int8_t(0);
	Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedSlotCounters), Slot) = 3;
	SaveGameLogic::SaveHeroes(Runtime);
}

void SaveGameLogic::SaveHeroes(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	GameValue OpenStore = 0;
	GameValue OpenWriter = 0;
	const GameValue Occupied = Runtime.Static(Kind::SaveGame, Shared::SaveGameOccupied);
	Runtime.At(Occupied, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)) = int8_t(1);

	try
	{
		const GameValue Store = Runtime.OpenRecordStore(Runtime.Intern(GameResource::HeroStore), 1);
		OpenStore = Store;

		if (Runtime.RecordCount(Store) <= 0)
		{
			Runtime.AppendRecord(Store, Runtime.Array(Kind::ArrayOfByte, 1), 0, 1);
		}

		const GameValue ByteArrayOutputStream = Runtime.New(Kind::ByteArrayOutputStream);
		Runtime.OpenByteOutput(ByteArrayOutputStream);
		const GameValue DataOutputStream = Runtime.New(Kind::DataOutputStream);
		Runtime.AttachStream(DataOutputStream, ByteArrayOutputStream);
		OpenWriter = DataOutputStream;

		for (GameValue RecordIndex = 0; RecordIndex < 3; RecordIndex = IntMath::Add(RecordIndex, 1))
		{
			Runtime.WriteBoolean(
				DataOutputStream, Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameOccupied), RecordIndex));
			Runtime.WriteInt(DataOutputStream,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameTownProgress), RecordIndex));
			Runtime.WriteBoolean(DataOutputStream,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameTutorialComplete), RecordIndex));
			Runtime.WriteInt(
				DataOutputStream, Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameCoins), RecordIndex));
			ProgressDataLogic::WriteRecord(Runtime,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameQuests), RecordIndex),
				DataOutputStream);
			HeroRecordLogic::WriteRecord(Runtime,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameRecords), RecordIndex),
				DataOutputStream);

			for (GameValue RecordIndex2 = 0; RecordIndex2 < 4; RecordIndex2 = IntMath::Add(RecordIndex2, 1))
			{
				BagPageLogic::WriteRecord(Runtime,
					Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameBagPages), RecordIndex),
						RecordIndex2),
					DataOutputStream);
			}

			for (GameValue RecordIndex3 = 0; RecordIndex3 < 64; RecordIndex3 = IntMath::Add(RecordIndex3, 1))
			{
				EquipmentLogic::WriteRecord(Runtime,
					Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameBackpacks), RecordIndex),
						RecordIndex3),
					DataOutputStream);
			}

			for (GameValue RecordIndex4 = 0; RecordIndex4 < 5; RecordIndex4 = IntMath::Add(RecordIndex4, 1))
			{
				EquipmentLogic::WriteRecord(Runtime,
					Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameEquipped), RecordIndex),
						RecordIndex4),
					DataOutputStream);
			}

			for (GameValue RecordIndex5 = 0; RecordIndex5 < 10; RecordIndex5 = IntMath::Add(RecordIndex5, 1))
			{
				HeroSkillLogic::WriteRecord(Runtime,
					Runtime.At(
						Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSkills), RecordIndex), RecordIndex5),
					DataOutputStream);
			}

			for (GameValue RecordIndex6 = 0; RecordIndex6 < 4; RecordIndex6 = IntMath::Add(RecordIndex6, 1))
			{
				Runtime.WriteByte(DataOutputStream,
					Runtime.At(Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts), RecordIndex),
						RecordIndex6));
			}

			HeroStatsLogic::WriteRecord(Runtime,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes), RecordIndex),
				DataOutputStream);
			Runtime.WriteByte(DataOutputStream,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCounts), RecordIndex));
			Runtime.WriteByte(DataOutputStream,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCapacities), RecordIndex));
			Runtime.WriteByte(DataOutputStream,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulties), RecordIndex));
			Runtime.WriteInt(DataOutputStream,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedSlotCounters), RecordIndex));
			Runtime.WriteInt(DataOutputStream,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulty), RecordIndex));
		}

		WriteQualities(Runtime, DataOutputStream);
		const GameValue Bytes = Runtime.WrittenBytes(ByteArrayOutputStream);
		Runtime.ReplaceRecord(Store, 1, Bytes, 0, Runtime.Length(Bytes));

		OpenWriter = 0;
		OpenStore = 0;

		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtError = Error.ExceptionObject;

		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		try
		{
			if (OpenWriter != 0)
			{
			}
		}

		catch (const Fault& Error)
		{
			if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
			{
				throw;
			}
		}

		Runtime.LogException(CaughtError);
		return;
	}
}

void SaveGameLogic::SaveSystem(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	GameValue OpenStore = 0;
	GameValue OpenWriter = 0;

	try
	{
		const GameValue Store = Runtime.OpenRecordStore(Runtime.Intern(GameResource::SystemStore), 1);
		OpenStore = Store;

		if (Runtime.RecordCount(Store) <= 0)
		{
			Runtime.AppendRecord(Store, Runtime.Array(Kind::ArrayOfByte, 1), 0, 1);
		}

		const GameValue ByteArrayOutputStream = Runtime.New(Kind::ByteArrayOutputStream);
		Runtime.OpenByteOutput(ByteArrayOutputStream);
		const GameValue DataOutputStream = Runtime.New(Kind::DataOutputStream);
		Runtime.AttachStream(DataOutputStream, ByteArrayOutputStream);
		OpenWriter = DataOutputStream;
		WarehouseDataLogic::WriteRecord(
			Runtime, Runtime.Static(Kind::SaveGame, Shared::SaveGameWarehouse), DataOutputStream);

		for (GameValue SlotIndex = 0; SlotIndex < 48; SlotIndex = IntMath::Add(SlotIndex, 1))
		{
			EquipmentLogic::WriteRecord(Runtime,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameStoredItems), SlotIndex),
				DataOutputStream);
		}

		Runtime.WriteBoolean(DataOutputStream, Runtime.Static(Kind::SaveGame, Shared::SaveGameRewardBoost));
		Runtime.WriteBoolean(DataOutputStream, Runtime.Static(Kind::SaveGame, Shared::SaveGameAffixBoost));
		Runtime.WriteBoolean(DataOutputStream, Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedOptionThree));
		Runtime.WriteBoolean(DataOutputStream, Runtime.Static(Kind::SaveGame, Shared::SaveGameStarterPack));
		Runtime.WriteBoolean(DataOutputStream, Runtime.Static(Kind::SaveGame, Shared::SaveGameReservedOptionFive));

		for (GameValue RecordIndex = 0;
			RecordIndex < Runtime.Length(Runtime.Static(Kind::SaveGame, Shared::SaveGameSystemValues));
			RecordIndex = IntMath::Add(RecordIndex, 1))
		{
			Runtime.WriteByte(DataOutputStream,
				Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameSystemValues), RecordIndex));
		}

		const GameValue Bytes = Runtime.WrittenBytes(ByteArrayOutputStream);
		Runtime.ReplaceRecord(Store, 1, Bytes, 0, Runtime.Length(Bytes));

		OpenWriter = 0;
		OpenStore = 0;

		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtError = Error.ExceptionObject;

		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		try
		{
			if (OpenWriter != 0)
			{
			}
		}

		catch (const Fault& Error)
		{
			if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
			{
				throw;
			}
		}

		Runtime.LogException(CaughtError);
		return;
	}
}

void SaveGameLogic::SelectSlot(Engine& Runtime, GameValue Slot)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot) = Slot;
}

void SaveGameLogic::SetDifficulty(Engine& Runtime, GameValue Difficulty)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.Static(Kind::SaveGame, Shared::SaveGameDifficulty) = Difficulty;
}

void SaveGameLogic::SetPotionCount(Engine& Runtime, GameValue PotionCount)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue PotionCounts = Runtime.Static(Kind::SaveGame, Shared::SaveGamePotionCounts);
	const GameValue Slot = Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot);
	Runtime.At(PotionCounts, Slot) = int8_t(PotionCount);
}

void SaveGameLogic::SetShortcut(Engine& Runtime, GameValue HeroSkill, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SkillShortcuts = Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts);
	const GameValue SlotEntry = Runtime.At(SkillShortcuts, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
	Runtime.At(SlotEntry, Index) = int8_t(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill));

	if (HeroActorLogic::CurrentHero(Runtime) == 0)
	{
		return;
	}

	Behavior::HeroActorAssignSkill(Runtime, HeroActorLogic::CurrentHero(Runtime), HeroSkill);
	const GameValue Heroes = Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes);
	HeroStatsLogic::Recalculate(Runtime, Runtime.At(Heroes, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)));
}

void SaveGameLogic::SetSlotProgress(Engine& Runtime, GameValue ProgressIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue UnlockedDifficulties = Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulties);
	const GameValue Slot = Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot);
	Runtime.At(UnlockedDifficulties, Slot) = int8_t(ProgressIndex);
}

void SaveGameLogic::SetTownProgress(Engine& Runtime, GameValue TownProgress)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue TownProgress2 = Runtime.Static(Kind::SaveGame, Shared::SaveGameTownProgress);
	Runtime.At(TownProgress2, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)) = TownProgress;
}

void SaveGameLogic::SpendGold(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Coins = Runtime.Static(Kind::SaveGame, Shared::SaveGameCoins);
	const GameValue Slot = Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot);
	Runtime.At(Coins, Slot) = IntMath::Subtract(Runtime.At(Coins, Slot), Index);
}

GameValue SaveGameLogic::StoredItem(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameStoredItems), Index);
}

bool SaveGameLogic::StoreItem(Engine& Runtime, GameValue Equipment)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	for (GameValue SlotIndex = 0; SlotIndex < 48; SlotIndex = IntMath::Add(SlotIndex, 1))
	{
		if (EquipmentLogic::IsEmpty(
				Runtime, Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameStoredItems), SlotIndex)) != 0)
		{
			EquipmentLogic::CopyFrom(
				Runtime, Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameStoredItems), SlotIndex), Equipment);
			return true;
		}
	}

	return false;
}

GameValue SaveGameLogic::TownProgress(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue TownProgress = Runtime.Static(Kind::SaveGame, Shared::SaveGameTownProgress);
	return Runtime.At(TownProgress, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

void SaveGameLogic::UnlockDifficulty(Engine& Runtime, GameValue DifficultyIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue UnlockedDifficulty = Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulty);
	const GameValue Slot = Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot);
	const GameValue UnlockedDifficulty2 = Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulty);
	Runtime.At(UnlockedDifficulty, Slot) = std::max<GameValue>(
		Runtime.At(UnlockedDifficulty2, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), DifficultyIndex);
}

GameValue SaveGameLogic::UnlockedDifficulty(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue UnlockedDifficulties = Runtime.Static(Kind::SaveGame, Shared::SaveGameUnlockedDifficulties);
	return Runtime.At(UnlockedDifficulties, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot));
}

void SaveGameLogic::UpdateSkill(Engine& Runtime, GameValue HeroSkill)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue FindSkillShortcut = SaveGameLogic::FindSkillShortcut(Runtime, HeroSkill);

	if (FindSkillShortcut < 0)
	{
		return;
	}

	const GameValue SkillShortcuts = Runtime.Static(Kind::SaveGame, Shared::SaveGameSkillShortcuts);
	Runtime.At(Runtime.At(SkillShortcuts, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)), FindSkillShortcut) =
		int8_t(-1);
	const GameValue Heroes = Runtime.Static(Kind::SaveGame, Shared::SaveGameHeroes);
	HeroStatsLogic::Recalculate(Runtime, Runtime.At(Heroes, Runtime.Static(Kind::SaveGame, Shared::SaveGameSlot)));
}

void StatComparisonLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	GameValue Index = 0;

	while (true)
	{
		const GameValue StatLabels = Runtime.Static(Kind::StatComparison, Shared::StatComparisonStatLabels);

		if (Index < Runtime.Length(Runtime.At(StatLabels,
						HeroStatsLogic::HeroClass(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats)))))
		{
			const GameValue StatLabels2 = Runtime.Static(Kind::StatComparison, Shared::StatComparisonStatLabels);
			const GameValue HeroClassEntry = Runtime.At(
				Runtime.At(StatLabels2,
					HeroStatsLogic::HeroClass(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats))),
				Index);
			DrawingContextLogic::DrawStyledText(Runtime,
				Context,
				HeroClassEntry,
				ScreenX,
				IntMath::Add(ScreenY, IntMath::Multiply(Index, LayoutRules::StatComparisonDrawSlotSpacing)),
				20,
				Palette::Copper,
				Palette::Parchment);
			Index = IntMath::Add(Index, 1);
		}
		else
		{
			break;
		}
	}

	const GameValue FirstAttribute =
		HeroStatsLogic::FirstAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	DrawingContextLogic::SetColor(Runtime,
		Context,
		HeroStatsLogic::CompareStatColor(Runtime,
			FirstAttribute,
			HeroStatsLogic::FirstAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats))));
	const GameValue Text = Runtime.NumberText(
		HeroStatsLogic::FirstAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats)));
	DrawingContextLogic::DrawString(
		Runtime, Context, Text, IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset), ScreenY, 24);
	const GameValue SecondAttribute =
		HeroStatsLogic::SecondAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	DrawingContextLogic::SetColor(Runtime,
		Context,
		HeroStatsLogic::CompareStatColor(Runtime,
			SecondAttribute,
			HeroStatsLogic::SecondAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats))));
	const GameValue Text2 = Runtime.NumberText(
		HeroStatsLogic::SecondAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats)));
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text2,
		AdjustedScreenX,
		IntMath::Add(ScreenY, LayoutRules::StatComparisonDrawScreenYOffset),
		24);
	const GameValue ThirdAttribute =
		HeroStatsLogic::ThirdAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	DrawingContextLogic::SetColor(Runtime,
		Context,
		HeroStatsLogic::CompareStatColor(Runtime,
			ThirdAttribute,
			HeroStatsLogic::ThirdAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats))));
	const GameValue Text3 = Runtime.NumberText(
		HeroStatsLogic::ThirdAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats)));
	const GameValue AdjustedScreenX2 = IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text3,
		AdjustedScreenX2,
		IntMath::Add(ScreenY, LayoutRules::StatComparisonDrawScreenYOffsetStep2),
		24);
	const GameValue FourthAttribute =
		HeroStatsLogic::FourthAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	DrawingContextLogic::SetColor(Runtime,
		Context,
		HeroStatsLogic::CompareStatColor(Runtime,
			FourthAttribute,
			HeroStatsLogic::FourthAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats))));
	const GameValue Text4 = Runtime.NumberText(
		HeroStatsLogic::FourthAttribute(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats)));
	const GameValue AdjustedScreenX3 = IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text4,
		AdjustedScreenX3,
		IntMath::Add(ScreenY, LayoutRules::StatComparisonDrawScreenYOffsetStep3),
		24);
	const GameValue MaxHealth =
		HeroStatsLogic::GetMaxHealth(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	DrawingContextLogic::SetColor(Runtime,
		Context,
		HeroStatsLogic::CompareStatColor(Runtime,
			MaxHealth,
			HeroStatsLogic::GetMaxHealth(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats))));
	const GameValue Text5 = Runtime.NumberText(
		Runtime.Divide(HeroStatsLogic::GetMaxHealth(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats)),
			CombatUnits::BasisPoints,
			true));
	const GameValue AdjustedScreenX4 = IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text5,
		AdjustedScreenX4,
		IntMath::Add(ScreenY, LayoutRules::StatComparisonDrawScreenYOffsetStep4),
		24);
	const GameValue MaxResource =
		HeroStatsLogic::GetMaxResource(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	DrawingContextLogic::SetColor(Runtime,
		Context,
		HeroStatsLogic::CompareStatColor(Runtime,
			MaxResource,
			HeroStatsLogic::GetMaxResource(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats))));
	const GameValue Text6 = Runtime.NumberText(Runtime.Divide(
		HeroStatsLogic::GetMaxResource(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats)),
		CombatUnits::BasisPoints,
		true));
	const GameValue AdjustedScreenX5 = IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text6,
		AdjustedScreenX5,
		IntMath::Add(ScreenY, LayoutRules::StatComparisonDrawScreenYOffsetStep5),
		24);
	const GameValue AttackPower =
		HeroStatsLogic::GetAttackPower(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	DrawingContextLogic::SetColor(Runtime,
		Context,
		HeroStatsLogic::CompareStatColor(Runtime,
			AttackPower,
			HeroStatsLogic::GetAttackPower(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats))));
	const GameValue Text7 = Runtime.NumberText(Runtime.Divide(
		HeroStatsLogic::GetAttackPower(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats)),
		CombatUnits::BasisPoints,
		true));
	const GameValue AdjustedScreenX6 = IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text7,
		AdjustedScreenX6,
		IntMath::Add(ScreenY, LayoutRules::StatComparisonDrawScreenYOffsetStep6),
		24);
	const GameValue DefensePower =
		HeroStatsLogic::GetDefensePower(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	DrawingContextLogic::SetColor(Runtime,
		Context,
		HeroStatsLogic::CompareStatColor(Runtime,
			DefensePower,
			HeroStatsLogic::GetDefensePower(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats))));
	const GameValue Text8 = Runtime.NumberText(Runtime.Divide(
		HeroStatsLogic::GetDefensePower(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats)),
		CombatUnits::BasisPoints,
		true));
	const GameValue AdjustedScreenX7 = IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text8,
		AdjustedScreenX7,
		IntMath::Add(ScreenY, LayoutRules::StatComparisonDrawScreenYOffsetStep7),
		24);
	const GameValue CurrentChance =
		HeroStatsLogic::GetCriticalChance(Runtime, Runtime.Field(Self, FieldId::StatComparisonCurrentStats));
	const GameValue PreviewChance =
		HeroStatsLogic::GetCriticalChance(Runtime, Runtime.Field(Self, FieldId::StatComparisonPreviewStats));
	DrawingContextLogic::SetColor(
		Runtime, Context, HeroStatsLogic::CompareStatColor(Runtime, CurrentChance, PreviewChance));
	const GameValue WholePercent = Runtime.Divide(PreviewChance, 100, true);
	const GameValue Fraction = Runtime.Remainder(PreviewChance, 100, true);
	const GameValue ChanceLabel = Runtime.String(
		std::to_wstring(WholePercent) + GameText::Period + std::to_wstring(Fraction) + GameText::PercentSign);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		ChanceLabel,
		IntMath::Add(ScreenX, LayoutRules::StatComparisonDrawScreenXOffset),
		IntMath::Add(ScreenY, LayoutRules::StatComparisonDrawScreenYOffsetStep8),
		24);
}

void StatComparisonLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StatComparison, __FUNCTION__);

	const GameValue StatLabels = Runtime.Array(Kind::ArrayOfObject, 3);
	const GameValue StatLabelsRow0 = Runtime.Array(Kind::ArrayOfObject, 9);
	Runtime.Fill(StatLabelsRow0,
		0,
		{Runtime.Intern(GameText::StatComparisonInitializeLine1),
			Runtime.Intern(GameText::StatComparisonInitializeLine2),
			Runtime.Intern(GameText::StatComparisonInitializeLine3),
			Runtime.Intern(GameText::StatComparisonInitializeLine4),
			Runtime.Intern(GameText::StatComparisonInitializeLine5),
			Runtime.Intern(GameText::StatComparisonInitializeLine6),
			Runtime.Intern(GameText::EquipmentInitializeLine1),
			Runtime.Intern(GameText::EquipmentInitializeLine2),
			Runtime.Intern(GameText::StatComparisonInitializeLine7)});
	Runtime.At(StatLabels, 0) = StatLabelsRow0;
	const GameValue StatLabelsRow1 = Runtime.Array(Kind::ArrayOfObject, 9);
	Runtime.Fill(StatLabelsRow1,
		0,
		{Runtime.Intern(GameText::StatComparisonInitializeLine1),
			Runtime.Intern(GameText::StatComparisonInitializeLine2),
			Runtime.Intern(GameText::StatComparisonInitializeLine3),
			Runtime.Intern(GameText::StatComparisonInitializeLine4),
			Runtime.Intern(GameText::StatComparisonInitializeLine5),
			Runtime.Intern(GameText::StatComparisonInitializeLine8),
			Runtime.Intern(GameText::EquipmentInitializeLine1),
			Runtime.Intern(GameText::EquipmentInitializeLine2),
			Runtime.Intern(GameText::StatComparisonInitializeLine7)});
	Runtime.At(StatLabels, 1) = StatLabelsRow1;
	const GameValue StatLabelsRow2 = Runtime.Array(Kind::ArrayOfObject, 9);
	Runtime.Fill(StatLabelsRow2,
		0,
		{Runtime.Intern(GameText::StatComparisonInitializeLine1),
			Runtime.Intern(GameText::StatComparisonInitializeLine2),
			Runtime.Intern(GameText::StatComparisonInitializeLine3),
			Runtime.Intern(GameText::StatComparisonInitializeLine4),
			Runtime.Intern(GameText::StatComparisonInitializeLine5),
			Runtime.Intern(GameText::StatComparisonInitializeLine9),
			Runtime.Intern(GameText::EquipmentInitializeLine1),
			Runtime.Intern(GameText::EquipmentInitializeLine2),
			Runtime.Intern(GameText::StatComparisonInitializeLine7)});
	Runtime.At(StatLabels, 2) = StatLabelsRow2;
	Runtime.Static(Kind::StatComparison, Shared::StatComparisonStatLabels) = StatLabels;
}

void StatComparisonLogic::InitializeStatComparisonState(
	Engine& Runtime, GameValue Self, GameValue CurrentStats, GameValue PreviewStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::StatComparisonCurrentStats) = CurrentStats;
	Runtime.Field(Self, FieldId::StatComparisonPreviewStats) = PreviewStats;
}
