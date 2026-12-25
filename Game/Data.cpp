#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

static GameValue ReadAttributeBonus(Engine& Runtime, GameValue Attribute, const AffixRule& Rule)
{
	const GameValue KindId = Runtime.Field(Attribute, FieldId::ItemAttributeKind);

	for (const AttributeBonus& Fixed : Rule.Fixed)
	{
		if (KindId == Fixed.KindId)
		{
			return Fixed.Amount;
		}
	}

	for (const AttributeRange& Range : Rule.Rolled)
	{
		if (KindId >= Range.First && KindId <= Range.Last)
		{
			return Runtime.Field(Attribute, FieldId::ItemAttributeAmount);
		}
	}

	return 0;
}

void GameDataLogic::BuildGameData(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void StoryDefinitionLogic::ReadStoryDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::StoryDefinitionSpeaker) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::StoryDefinitionText) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::StoryDefinitionActivationType) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::StoryDefinitionAdvanceType) = Runtime.ReadByte(DataInputStream);
}

void ItemAttributeDefinitionLogic::ReadItemAttributeDefinitionRecord(
	Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemAttributeDefinitionName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::ItemAttributeDefinitionSetBonuses) = Runtime.Array(Kind::ArrayOfShort, 5);
	GameValue Index = 0;

	while (Index < Runtime.Length(Runtime.Field(Self, FieldId::ItemAttributeDefinitionSetBonuses)))
	{
		const GameValue SetBonuses = Runtime.Field(Self, FieldId::ItemAttributeDefinitionSetBonuses);
		Runtime.At(SetBonuses, Index) = int16_t(Runtime.ReadShort(DataInputStream));
		Index = int16_t(IntMath::Add(Index, 1));
	}

	Runtime.Field(Self, FieldId::ItemAttributeDefinitionAttributeGroup) = Runtime.ReadByte(DataInputStream);
}

void ItemDescriptorLogic::ReadItemDescriptorRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemDescriptorName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::ItemDescriptorMinimum) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::ItemDescriptorMaximum) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::ItemDescriptorDescription) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::ItemDescriptorMinimumLevel) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::ItemDescriptorAttributeGroup) = Runtime.ReadByte(DataInputStream);
}

void EquipmentDefinitionLogic::ReadEquipmentDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EquipmentDefinitionItemIndex) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::EquipmentDefinitionEquipmentGroup) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EquipmentDefinitionBaseMagnitude) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::EquipmentDefinitionRequiredLevel) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EquipmentDefinitionPrice) = Runtime.ReadInt(DataInputStream);
	Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EquipmentDefinitionIdentificationType) = Runtime.ReadByte(DataInputStream);
}

void SkillGrowthLogic::ReadSkillGrowthRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::SkillGrowthValues) = Runtime.Array(Kind::ArrayOfShort, 24);

	for (GameValue Index = 1; Index < 24; Index = IntMath::Add(Index, 1))
	{
		const GameValue Values = Runtime.Field(Self, FieldId::SkillGrowthValues);
		Runtime.At(Values, Index) = int16_t(Runtime.ReadShort(DataInputStream));
	}
}

void EncounterDefinitionLogic::ReadEncounterDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EncounterDefinitionName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::EncounterDefinitionEnemyIndex) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EncounterDefinitionPlacement) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::EncounterDefinitionSpawnType) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EncounterDefinitionSpawnGroup) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EncounterDefinitionSpawnPosition) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::EncounterDefinitionWaveType) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EncounterDefinitionWaveGroup) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EncounterDefinitionDirectionIndex) = Runtime.ReadByte(DataInputStream);
}

void ItemModifierLogic::ReadItemModifierRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemModifierMinimumValue) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::ItemModifierMaximumValue) = Runtime.ReadShort(DataInputStream);
}

void EnemyDefinitionLogic::ReadEnemyDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EnemyDefinitionResourceName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::EnemyDefinitionHitOffsetX) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EnemyDefinitionHitOffsetY) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EnemyDefinitionHitHeight) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EnemyDefinitionEnemyType) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EnemyDefinitionNameOffsetX) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::EnemyDefinitionNameOffsetY) = Runtime.ReadByte(DataInputStream);
}

void ItemGradeDefinitionLogic::ReadItemGradeDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemGradeDefinitionName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::ItemGradeDefinitionIconIndex) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::ItemGradeDefinitionEquipmentSlot) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::ItemGradeDefinitionGradeIndex) = Runtime.ReadByte(DataInputStream);
}

void StageDefinitionLogic::ReadStageDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::StageDefinitionStageCode) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::StageDefinitionPreviewIndex) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::StageDefinitionEncounters) = Runtime.Array(Kind::ArrayOfByte, 4);

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::StageDefinitionEncounters));
		Index = IntMath::Add(Index, 1))
	{
		const GameValue Encounters = Runtime.Field(Self, FieldId::StageDefinitionEncounters);
		Runtime.At(Encounters, Index) = int8_t(Runtime.ReadByte(DataInputStream));
	}

	Runtime.Field(Self, FieldId::StageDefinitionMinimumLevel) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::StageDefinitionMaximumLevel) = Runtime.ReadByte(DataInputStream);
}

void HeroDefinitionLogic::ReadHeroDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::HeroClassName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::HeroDescription) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::HeroDefinitionInitialValues) = Runtime.Array(Kind::ArrayOfShort, 5);
	GameValue Index = 0;

	while (Index < 5)
	{
		const GameValue InitialValues = Runtime.Field(Self, FieldId::HeroDefinitionInitialValues);
		Runtime.At(InitialValues, Index) = int16_t(Runtime.ReadShort(DataInputStream));
		Index = int16_t(IntMath::Add(Index, 1));
	}

	Runtime.Field(Self, FieldId::HeroDefinitionBaseAttributes) = Runtime.Array(Kind::ArrayOfByte, 4);
	GameValue Index2 = 0;

	while (Index2 < 4)
	{
		const GameValue BaseAttributes = Runtime.Field(Self, FieldId::HeroDefinitionBaseAttributes);
		Runtime.At(BaseAttributes, Index2) = int8_t(Runtime.ReadByte(DataInputStream));
		Index2 = int8_t(IntMath::Add(Index2, 1));
	}

	Runtime.Field(Self, FieldId::HeroDefinitionSkillFactor) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::HeroDefinitionSkillGrowth) = Runtime.ReadByte(DataInputStream);
}

void BackdropDefinitionLogic::ReadBackdropDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BackdropDefinitionResourceName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::BackdropDefinitionType) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::BackdropDefinitionOffsetX) = Runtime.ReadShort(DataInputStream);
	Runtime.Field(Self, FieldId::BackdropDefinitionOffsetY) = Runtime.ReadShort(DataInputStream);
}

void SkillDefinitionLogic::ReadSkillDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::SkillDefinitionName) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionDescription) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionDetailTemplate) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionRequiredLevel) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionBaseValue) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionGrowth) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionEffectText) = Runtime.ReadModifiedUtf(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionShortcutFlag) = Runtime.ReadBoolean(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionCostFlag) = Runtime.ReadBoolean(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionPrerequisite) = Runtime.ReadByte(DataInputStream);
	Runtime.Field(Self, FieldId::SkillDefinitionPrerequisiteLevel) = Runtime.ReadByte(DataInputStream);
}

void BagPageLogic::BuildBagPage(Engine& Runtime, GameValue Self, GameValue PageState)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BagPageState) = PageState;
}

bool BagPageLogic::CanSelect(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BagPageState) == 1;
}

void BagPageLogic::Deselect(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BagPageLogic::IsSelected(Runtime, Self) == 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::BagPageState) = 1;
}

void BagPageLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bag = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsBag);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Bag,
		IntMath::Multiply(Runtime.Field(Self, FieldId::BagPageState), 20),
		0,
		LayoutRules::BagPageDrawDrawRegionWidth,
		LayoutRules::BagPageDrawDrawRegionHeight,
		0,
		X,
		Y,
		20);
}

bool BagPageLogic::IsSelected(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BagPageState) == 2;
}

bool BagPageLogic::IsUnlocked(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BagPageState) > 0;
}

void BagPageLogic::ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BagPageState) = Runtime.ReadByte(DataInputStream);
}

void BagPageLogic::Select(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BagPageLogic::CanSelect(Runtime, Self) == 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::BagPageState) = 2;
}

void BagPageLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::BagPageState));
}

void GaugeSegmentLogic::BuildGaugeSegment(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue DigitCount,
	GameValue OriginX,
	GameValue OriginY,
	GameValue FillMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::GaugeSegmentDigitCount) = DigitCount;
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	Runtime.Field(Self, FieldId::GaugeSegmentFill) = FillMode;
	GaugeSegmentLogic::SetDigits(Runtime, Self, Text);
}

GameValue GaugeSegmentLogic::BuildNumericGauge(
	Engine& Runtime, GameValue DisplayedNumber, GameValue DigitCount, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::GaugeSegment, __FUNCTION__);

	const GameValue GaugeSegment = Runtime.New(Kind::GaugeSegment);
	GaugeSegmentLogic::BuildGaugeSegment(
		Runtime, GaugeSegment, Runtime.NumberText(DisplayedNumber), DigitCount, OriginX, OriginY, 0);
	return GaugeSegment;
}

GameValue GaugeSegmentLogic::BuildTextGauge(Engine& Runtime, GameValue Text, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::GaugeSegment, __FUNCTION__);

	const GameValue GaugeSegment = Runtime.New(Kind::GaugeSegment);
	GaugeSegmentLogic::BuildGaugeSegment(Runtime, GaugeSegment, Text, 0, OriginX, OriginY, 0);
	return GaugeSegment;
}

GameValue GaugeSegmentLogic::DigitHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 11;
}

GameValue GaugeSegmentLogic::DigitWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 10;
}

void GaugeSegmentLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DigitWidth = Behavior::GaugeSegmentDigitWidth(Runtime, Self);
	const GameValue ScaledDigitWidth =
		IntMath::Multiply(DigitWidth, Runtime.Length(Runtime.Field(Self, FieldId::GaugeSegmentDigits)));
	const GameValue DigitHeight = Behavior::GaugeSegmentDigitHeight(Runtime, Self);
	GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	GameValue DigitTop = IntMath::Subtract(ScreenY, Runtime.Field(Self, FieldId::GaugeSegmentFill));

	if (IntMath::And(Runtime.Field(Self, FieldId::GaugeSegmentDigitCount), 1) != 0)
	{
		ScreenX = IntMath::Subtract(ScreenX, IntMath::ShiftRight(ScaledDigitWidth, 1));
	}
	else
	{
		if (IntMath::And(Runtime.Field(Self, FieldId::GaugeSegmentDigitCount), 8) != 0)
		{
			ScreenX = IntMath::Subtract(ScreenX, ScaledDigitWidth);
		}
	}

	if (IntMath::And(Runtime.Field(Self, FieldId::GaugeSegmentDigitCount), 2) != 0)
	{
		DigitTop = IntMath::Subtract(DigitTop, IntMath::ShiftRight(DigitHeight, 1));
	}
	else
	{
		if (IntMath::And(Runtime.Field(Self, FieldId::GaugeSegmentDigitCount), 32) != 0)
		{
			DigitTop = IntMath::Subtract(DigitTop, DigitHeight);
		}
	}

	GameValue Total = ScreenX;

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::GaugeSegmentDigits));
		Index = IntMath::Add(Index, 1))
	{
		Behavior::GaugeSegmentDrawContent(Runtime,
			Self,
			Context,
			Total,
			DigitTop,
			Runtime.At(Runtime.Field(Self, FieldId::GaugeSegmentDigits), Index));
		Total = IntMath::Add(Total, Behavior::GaugeSegmentDigitWidth(Runtime, Self));
	}
}

void GaugeSegmentLogic::DrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MediumNumbers = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsMediumNumbers);
	const GameValue Product = IntMath::Multiply(DigitIndex, Behavior::GaugeSegmentDigitWidth(Runtime, Self));
	const GameValue DigitWidth = Behavior::GaugeSegmentDigitWidth(Runtime, Self);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		MediumNumbers,
		Product,
		0,
		DigitWidth,
		Behavior::GaugeSegmentDigitHeight(Runtime, Self),
		0,
		X,
		Y,
		0);
}

GameValue GaugeSegmentLogic::GetFill(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::GaugeSegmentFill);
}

void GaugeSegmentLogic::SetDigits(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StringLength = Runtime.TextLength(Text);
	Runtime.Field(Self, FieldId::GaugeSegmentDigits) = Runtime.Array(Kind::ArrayOfByte, StringLength);

	for (GameValue Index = 0; Index < StringLength; Index = IntMath::Add(Index, 1))
	{
		const GameValue Character = Runtime.CharacterAt(Text, Index);

		switch (int(Character))
		{
			case 37:
			{
				Runtime.At(Runtime.Field(Self, FieldId::GaugeSegmentDigits), Index) = int8_t(10);
				break;
			}
			case 43:
			{
				Runtime.At(Runtime.Field(Self, FieldId::GaugeSegmentDigits), Index) = int8_t(11);
				break;
			}
			default:
			{
				const GameValue Digits = Runtime.Field(Self, FieldId::GaugeSegmentDigits);
				Runtime.At(Digits, Index) = int8_t(IntMath::Subtract(Character, 48));
				break;
			}
		}
	}
}

void GaugeSegmentLogic::SetFill(Engine& Runtime, GameValue Self, GameValue NewFill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::GaugeSegmentFill) = NewFill;
}

void AnimatedGaugeLogic::BuildAnimatedGauge(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue DigitCount,
	GameValue OriginX,
	GameValue OriginY,
	GameValue FillMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GaugeSegmentLogic::BuildGaugeSegment(Runtime, Self, Text, DigitCount, OriginX, OriginY, FillMode);
	Runtime.Field(Self, FieldId::AnimatedGaugeGaugeIndex) = GameRandomLogic::NextInRange(
		Runtime, RandomRanges::AnimatedGaugeBuildGaugeIndexMinimum, RandomRanges::AnimatedGaugeBuildGaugeIndexMaximum);
}

void AnimatedGaugeLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AnimatedGaugeGaugeIndex) > 0)
	{
		const GameValue Fill = GaugeSegmentLogic::GetFill(Runtime, Self);
		GaugeSegmentLogic::SetFill(
			Runtime, Self, IntMath::Add(Fill, Runtime.Field(Self, FieldId::AnimatedGaugeGaugeIndex)));
		Runtime.Field(Self, FieldId::AnimatedGaugeGaugeIndex) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::AnimatedGaugeGaugeIndex), 1);
		return;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void GaugeFillLogic::BuildGaugeFill(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue DigitCount,
	GameValue OriginX,
	GameValue OriginY,
	GameValue FillMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedGaugeLogic::BuildAnimatedGauge(Runtime, Self, Text, 3, OriginX, OriginY, FillMode);
}

GameValue GaugeFillLogic::DigitHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 15;
}

GameValue GaugeFillLogic::DigitWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 13;
}

void GaugeFillLogic::DrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LargeNumbers = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsLargeNumbers);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		LargeNumbers,
		IntMath::Multiply(DigitIndex, LayoutRules::GaugeFillDrawContentSlotSpacing),
		0,
		LayoutRules::GaugeFillDrawContentDrawRegionWidth,
		LayoutRules::GaugeFillDrawContentDrawRegionHeight,
		0,
		X,
		Y,
		0);
}

void GaugeLeftLogic::BuildGaugeLeft(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue OriginX, GameValue OriginY, GameValue FillMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GaugeSegmentLogic::BuildGaugeSegment(Runtime, Self, Text, 40, OriginX, OriginY, FillMode);
}

GameValue GaugeLeftLogic::DigitHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 15;
}

GameValue GaugeLeftLogic::DigitWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 13;
}

void GaugeLeftLogic::DrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LargeNumbers = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsLargeNumbers);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		LargeNumbers,
		IntMath::Multiply(DigitIndex, LayoutRules::GaugeLeftDrawContentSlotSpacing),
		0,
		LayoutRules::GaugeLeftDrawContentDrawRegionWidth,
		LayoutRules::GaugeLeftDrawContentDrawRegionHeight,
		0,
		X,
		Y,
		0);
}

void GaugeRightLogic::BuildGaugeRight(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue DigitCount,
	GameValue OriginX,
	GameValue OriginY,
	GameValue FillMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GaugeSegmentLogic::BuildGaugeSegment(Runtime, Self, Text, DigitCount, OriginX, OriginY, FillMode);
}

GameValue GaugeRightLogic::DigitHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 8;
}

GameValue GaugeRightLogic::DigitWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 8;
}

void GaugeRightLogic::DrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SmallNumbers = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsSmallNumbers);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		SmallNumbers,
		IntMath::ShiftLeft(DigitIndex, 3),
		0,
		LayoutRules::GaugeRightDrawContentDrawRegionWidth,
		LayoutRules::GaugeRightDrawContentDrawRegionHeight,
		0,
		X,
		Y,
		0);
}

void MenuIconLogic::BuildMenuIcon(
	Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PictureLogic::BindBitmap(
		Runtime, Self, Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsMissText));
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	Runtime.Field(Self, FieldId::MenuIconFrameIndex) = FrameIndex;
	PictureLogic::SetAnchor(Runtime, Self, 3);
	Runtime.Field(Self, FieldId::MenuIconIconIndex) = GameRandomLogic::NextInRange(
		Runtime, RandomRanges::MenuIconBuildIconIndexMinimum, RandomRanges::MenuIconBuildIconIndexMaximum);
}

void MenuIconLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	const GameValue Height = WidgetLogic::Height(Runtime, Self);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, Runtime.Field(Self, FieldId::MenuIconFrameIndex));
	PictureLogic::DrawContent(Runtime,
		Self,
		Context,
		0,
		0,
		Width,
		Height,
		0,
		ScreenX,
		AdjustedScreenY,
		PictureLogic::GetAnchor(Runtime, Self));
}

void MenuIconLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::MenuIconIconIndex) > 0)
	{
		const GameValue FrameIndex = Runtime.Field(Self, FieldId::MenuIconFrameIndex);
		Runtime.Field(Self, FieldId::MenuIconFrameIndex) =
			IntMath::Add(FrameIndex, Runtime.Field(Self, FieldId::MenuIconIconIndex));
		Runtime.Field(Self, FieldId::MenuIconIconIndex) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::MenuIconIconIndex), 1);
		return;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void HeroRecordLogic::BuildHeroRecord(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroRecordCounters) = Runtime.Array(Kind::ArrayOfInt, 43);
	Runtime.Field(Self, FieldId::HeroRecordRecords) = Runtime.Array(Kind::ArrayOfInt, 5);
	Runtime.Field(Self, FieldId::HeroRecordUnlockedFlags) = Runtime.Array(Kind::ArrayOfBool, 540);
}

GameValue HeroRecordLogic::GetDefeatCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroRecordDefeatCount);
}

GameValue HeroRecordLogic::GetRecordAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::HeroRecordRecords), Index);
}

bool HeroRecordLogic::GetUnlockedFlagAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::HeroRecordUnlockedFlags), Index);
}

void HeroRecordLogic::ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroRecordRecordId) = Runtime.ReadInt(DataInputStream);
	Runtime.Field(Self, FieldId::HeroRecordDefeatCount) = Runtime.ReadInt(DataInputStream);

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::HeroRecordCounters));
		Index = IntMath::Add(Index, 1))
	{
		const GameValue Counters = Runtime.Field(Self, FieldId::HeroRecordCounters);
		Runtime.At(Counters, Index) = Runtime.ReadInt(DataInputStream);
	}

	for (GameValue RecordIndex = 0; RecordIndex < Runtime.Length(Runtime.Field(Self, FieldId::HeroRecordRecords));
		RecordIndex = IntMath::Add(RecordIndex, 1))
	{
		const GameValue Records = Runtime.Field(Self, FieldId::HeroRecordRecords);
		Runtime.At(Records, RecordIndex) = Runtime.ReadInt(DataInputStream);
	}

	for (GameValue UnlockedFlagIndex = 0;
		UnlockedFlagIndex < Runtime.Length(Runtime.Field(Self, FieldId::HeroRecordUnlockedFlags));
		UnlockedFlagIndex = IntMath::Add(UnlockedFlagIndex, 1))
	{
		const GameValue UnlockedFlags = Runtime.Field(Self, FieldId::HeroRecordUnlockedFlags);
		Runtime.At(UnlockedFlags, UnlockedFlagIndex) = int8_t(Runtime.ReadBoolean(DataInputStream));
	}
}

void HeroRecordLogic::SetDefeatCount(Engine& Runtime, GameValue Self, GameValue NewDefeatCount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroRecordDefeatCount) = NewDefeatCount;
}

void HeroRecordLogic::SetFlag(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.At(Runtime.Field(Self, FieldId::HeroRecordUnlockedFlags), Index) = int8_t(1);
}

void HeroRecordLogic::SetRecordCounter(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Records = Runtime.Field(Self, FieldId::HeroRecordRecords);
	Runtime.At(Records, Index) = IntMath::Add(Runtime.At(Records, Index), 1);
}

void HeroRecordLogic::SetRecordValue(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Counters = Runtime.Field(Self, FieldId::HeroRecordCounters);
	Runtime.At(Counters, Index) = IntMath::Add(Runtime.At(Counters, Index), 1);
}

GameValue HeroRecordLogic::TotalDefeats(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::HeroRecordCounters));
		Index = IntMath::Add(Index, 1))
	{
		Total = IntMath::Add(Total, Runtime.At(Runtime.Field(Self, FieldId::HeroRecordCounters), Index));
	}

	return Total;
}

void HeroRecordLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.WriteInt(DataOutputStream, Runtime.Field(Self, FieldId::HeroRecordRecordId));
	Runtime.WriteInt(DataOutputStream, Runtime.Field(Self, FieldId::HeroRecordDefeatCount));

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::HeroRecordCounters));
		Index = IntMath::Add(Index, 1))
	{
		Runtime.WriteInt(DataOutputStream, Runtime.At(Runtime.Field(Self, FieldId::HeroRecordCounters), Index));
	}

	for (GameValue RecordIndex = 0; RecordIndex < Runtime.Length(Runtime.Field(Self, FieldId::HeroRecordRecords));
		RecordIndex = IntMath::Add(RecordIndex, 1))
	{
		Runtime.WriteInt(DataOutputStream, Runtime.At(Runtime.Field(Self, FieldId::HeroRecordRecords), RecordIndex));
	}

	for (GameValue UnlockedFlagIndex = 0;
		UnlockedFlagIndex < Runtime.Length(Runtime.Field(Self, FieldId::HeroRecordUnlockedFlags));
		UnlockedFlagIndex = IntMath::Add(UnlockedFlagIndex, 1))
	{
		Runtime.WriteBoolean(
			DataOutputStream, Runtime.At(Runtime.Field(Self, FieldId::HeroRecordUnlockedFlags), UnlockedFlagIndex));
	}
}

void HeroRecordPanelLogic::BuildHeroRecordPanel(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (!Runtime.Field(Self, FieldId::WidgetGroupChildren))
	{
		WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	}

	WidgetGroupLogic::ClearChildren(Runtime, Self);
	GameValue FireResistancePercent = Runtime.Divide(HeroStatsLogic::GetFireResistance(Runtime, HeroStats), 100, true);
	GameValue IceResistancePercent = Runtime.Divide(HeroStatsLogic::GetIceResistance(Runtime, HeroStats), 100, true);
	GameValue LightningResistancePercent =
		Runtime.Divide(HeroStatsLogic::GetLightningResistance(Runtime, HeroStats), 100, true);
	GameValue HasEighthSkill = 0;
	GameValue Index = 0;

	while (Index < 4)
	{
		if (HeroSkillLogic::GetSkillIndex(Runtime, SaveGameLogic::ReadSkill(Runtime, Index)) == 8)
		{
			HasEighthSkill = 1;
			break;
		}
		else
		{
			Index = IntMath::Add(Index, 1);
		}
	}

	if (HasEighthSkill != 0)
	{
		FireResistancePercent = LongMath::Add(
			FireResistancePercent, HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 8), 0));
		IceResistancePercent = LongMath::Add(
			IceResistancePercent, HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 8), 0));
		LightningResistancePercent = LongMath::Add(LightningResistancePercent,
			HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 8), 0));
	}

	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendNumber(TextBuilder, FireResistancePercent);
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.FinishText(Runtime.AppendText(Builder, Runtime.Intern(GameText::PercentSign))),
			LayoutRules::HeroRecordPanelBuildTextGaugeOriginX,
			LayoutRules::HeroRecordPanelBuildTextGaugeOriginY));
	const GameValue Builder2 = Runtime.AppendNumber(Runtime.New(Kind::StringBuffer), IceResistancePercent);
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameText::PercentSign))),
			LayoutRules::HeroRecordPanelBuildTextGaugeOriginX,
			LayoutRules::HeroRecordPanelBuildTextGaugeOriginYStep2));
	const GameValue Builder3 = Runtime.AppendNumber(Runtime.New(Kind::StringBuffer), LightningResistancePercent);
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.FinishText(Runtime.AppendText(Builder3, Runtime.Intern(GameText::PercentSign))),
			LayoutRules::HeroRecordPanelBuildTextGaugeOriginX,
			LayoutRules::HeroRecordPanelBuildTextGaugeOriginYStep3));
}

void HeroRecordPanelLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	for (GameValue Index = 0;
		Index < Runtime.Length(Runtime.Static(Kind::HeroRecordPanel, Shared::HeroRecordPanelGlyphs));
		Index = IntMath::Add(Index, 1))
	{
		for (GameValue Index2 = 0; Index2 <
			Runtime.Length(Runtime.At(Runtime.Static(Kind::HeroRecordPanel, Shared::HeroRecordPanelGlyphs), Index));
			Index2 = IntMath::Add(Index2, 1))
		{
			StatSymbolsLogic::DrawStatSymbol(Runtime,
				Context,
				Runtime.At(
					Runtime.At(Runtime.Static(Kind::HeroRecordPanel, Shared::HeroRecordPanelGlyphs), Index), Index2),
				ScreenX,
				ScreenY);
			ScreenX = IntMath::Add(ScreenX, LayoutRules::HeroRecordPanelDrawContentScreenXOffset);
		}

		ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		ScreenY = IntMath::Add(ScreenY, LayoutRules::HeroRecordPanelDrawContentScreenYOffset);
	}
}

void HeroRecordPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroRecordPanel, __FUNCTION__);

	const GameValue Glyphs = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.FillRows(Glyphs, 0, Kind::ArrayOfByte, GameTables::HeroRecordPanelGlyphs);
	Runtime.Static(Kind::HeroRecordPanel, Shared::HeroRecordPanelGlyphs) = Glyphs;
}

void AttributeBarLogic::BuildAttributeBar(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	AttributeBarLogic::SetHero(Runtime, Self, HeroStats);
}

void AttributeBarLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	for (GameValue Index = 0;
		Index < Runtime.Length(Runtime.At(Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs), 0));
		Index = IntMath::Add(Index, 1))
	{
		const GameValue GlyphOffset =
			Runtime.At(Runtime.At(Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs), 0), Index);
		StatSymbolsLogic::DrawStatSymbol(Runtime,
			Context,
			GlyphOffset,
			IntMath::Add(ScreenX, IntMath::Multiply(Index, LayoutRules::AttributeBarDrawContentSlotSpacing)),
			ScreenY);
	}

	for (GameValue GlyphIndex = 0;
		GlyphIndex < Runtime.Length(Runtime.At(Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs), 2));
		GlyphIndex = IntMath::Add(GlyphIndex, 1))
	{
		const GameValue GlyphOffset =
			Runtime.At(Runtime.At(Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs), 2), GlyphIndex);
		StatSymbolsLogic::DrawStatSymbol(Runtime,
			Context,
			GlyphOffset,
			IntMath::Add(
				IntMath::Add(ScreenX, IntMath::Multiply(GlyphIndex, LayoutRules::AttributeBarDrawContentSlotSpacing)),
				LayoutRules::AttributeBarDrawContentScreenXOffset),
			ScreenY);
	}

	const GameValue Index3 = IntMath::Add(ScreenY, LayoutRules::AttributeBarDrawContentScreenYOffset);

	for (GameValue CurrentGlyphIndex = 0; CurrentGlyphIndex <
		Runtime.Length(Runtime.At(Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs), 1));
		CurrentGlyphIndex = IntMath::Add(CurrentGlyphIndex, 1))
	{
		const GameValue GlyphOffset = Runtime.At(
			Runtime.At(Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs), 1), CurrentGlyphIndex);
		StatSymbolsLogic::DrawStatSymbol(Runtime,
			Context,
			GlyphOffset,
			IntMath::Add(
				ScreenX, IntMath::Multiply(CurrentGlyphIndex, LayoutRules::AttributeBarDrawContentSlotSpacing)),
			Index3);
	}

	for (GameValue Index5 = 0;
		Index5 < Runtime.Length(Runtime.At(Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs), 3));
		Index5 = IntMath::Add(Index5, 1))
	{
		const GameValue GlyphOffset =
			Runtime.At(Runtime.At(Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs), 3), Index5);
		StatSymbolsLogic::DrawStatSymbol(Runtime,
			Context,
			GlyphOffset,
			IntMath::Add(
				IntMath::Add(ScreenX, IntMath::Multiply(Index5, LayoutRules::AttributeBarDrawContentSlotSpacing)),
				LayoutRules::AttributeBarDrawContentScreenXOffset),
			Index3);
	}
}

void AttributeBarLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AttributeBar, __FUNCTION__);

	const GameValue Glyphs = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.FillRows(Glyphs, 0, Kind::ArrayOfByte, GameTables::AttributeBarGlyphs);
	Runtime.Static(Kind::AttributeBar, Shared::AttributeBarGlyphs) = Glyphs;
}

void AttributeBarLogic::SetHero(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.NumberText(HeroStatsLogic::AllocatedFirstAttribute(Runtime, HeroStats)),
			LayoutRules::AttributeBarSetHeroTextGaugeOriginX,
			LayoutRules::AttributeBarSetHeroTextGaugeOriginY));
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.NumberText(HeroStatsLogic::AllocatedSecondAttribute(Runtime, HeroStats)),
			LayoutRules::AttributeBarSetHeroTextGaugeOriginX,
			LayoutRules::AttributeBarSetHeroTextGaugeOriginYStep2));
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.NumberText(HeroStatsLogic::AllocatedThirdAttribute(Runtime, HeroStats)),
			LayoutRules::AttributeBarSetHeroTextGaugeOriginXStep2,
			LayoutRules::AttributeBarSetHeroTextGaugeOriginY));
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.NumberText(HeroStatsLogic::AllocatedFourthAttribute(Runtime, HeroStats)),
			LayoutRules::AttributeBarSetHeroTextGaugeOriginXStep2,
			LayoutRules::AttributeBarSetHeroTextGaugeOriginYStep2));
}

void HeroLevelBarLogic::BuildHeroLevelBar(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	HeroLevelBarLogic::SetHero(Runtime, Self, HeroStats);
}

void HeroLevelBarLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HeroClass = HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime));

	for (GameValue Index = 0;
		Index < Runtime.Length(Runtime.At(Runtime.Static(Kind::HeroLevelBar, Shared::HeroLevelBarGlyphs), HeroClass));
		Index = IntMath::Add(Index, 1))
	{
		for (GameValue GlyphIndex = 0; GlyphIndex <
			Runtime.Length(Runtime.At(
				Runtime.At(Runtime.Static(Kind::HeroLevelBar, Shared::HeroLevelBarGlyphs), HeroClass), Index));
			GlyphIndex = IntMath::Add(GlyphIndex, 1))
		{
			StatSymbolsLogic::DrawStatSymbol(Runtime,
				Context,
				Runtime.At(
					Runtime.At(
						Runtime.At(Runtime.Static(Kind::HeroLevelBar, Shared::HeroLevelBarGlyphs), HeroClass), Index),
					GlyphIndex),
				ScreenX,
				ScreenY);
			ScreenX = IntMath::Add(ScreenX, LayoutRules::HeroLevelBarDrawContentScreenXOffset);
		}

		ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		ScreenY = IntMath::Add(ScreenY, LayoutRules::HeroLevelBarDrawContentScreenYOffset);
	}
}

void HeroLevelBarLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroLevelBar, __FUNCTION__);

	const GameValue Glyphs = Runtime.Array(Kind::ArrayOfObject, 3);
	const GameValue GlyphsRow0 = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.FillRows(GlyphsRow0, 0, Kind::ArrayOfByte, GameTables::HeroLevelBarGlyphsFirst);
	Runtime.At(Glyphs, 0) = GlyphsRow0;
	const GameValue GlyphsRow1 = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.FillRows(GlyphsRow1, 0, Kind::ArrayOfByte, GameTables::HeroLevelBarGlyphsSecond);
	Runtime.At(Glyphs, 1) = GlyphsRow1;
	const GameValue GlyphsRow2 = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.FillRows(GlyphsRow2, 0, Kind::ArrayOfByte, GameTables::HeroLevelBarGlyphsThird);
	Runtime.At(Glyphs, 2) = GlyphsRow2;
	Runtime.Static(Kind::HeroLevelBar, Shared::HeroLevelBarGlyphs) = Glyphs;
}

void HeroLevelBarLogic::SetHero(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildNumericGauge(Runtime,
			HeroStatsLogic::Level(Runtime, HeroStats),
			0,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginX,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginY));
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildNumericGauge(Runtime,
			Runtime.Divide(HeroStatsLogic::GetMaxHealth(Runtime, HeroStats), CombatUnits::BasisPoints, true),
			0,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginX,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginYStep2));
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildNumericGauge(Runtime,
			Runtime.Divide(HeroStatsLogic::GetMaxResource(Runtime, HeroStats), CombatUnits::BasisPoints, true),
			0,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginX,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginYStep3));
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildNumericGauge(Runtime,
			Runtime.Divide(HeroStatsLogic::GetAttackPower(Runtime, HeroStats), CombatUnits::BasisPoints, true),
			0,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginX,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginYStep4));
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildNumericGauge(Runtime,
			Runtime.Divide(HeroStatsLogic::GetDefensePower(Runtime, HeroStats), CombatUnits::BasisPoints, true),
			0,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginX,
			LayoutRules::HeroLevelBarSetHeroNumericGaugeOriginYStep5));
	const GameValue CriticalBasisPoints = int32_t(HeroStatsLogic::GetCriticalChance(Runtime, HeroStats));
	const GameValue CriticalPercent = Runtime.Divide(CriticalBasisPoints, 100);
	const GameValue CriticalLabel = Runtime.String(std::to_wstring(CriticalPercent) + GameText::PercentSign);
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			CriticalLabel,
			LayoutRules::HeroLevelBarSetHeroTextGaugeOriginX,
			LayoutRules::HeroLevelBarSetHeroTextGaugeOriginY));
}

void HeroStatsTextLogic::BuildHeroStatsText(
	Engine& Runtime, GameValue Self, GameValue HeroStats, GameValue ContentWidth, GameValue ContentHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ParagraphLogic::WrapParagraphToBounds(
		Runtime, Self, HeroStatsLogic::ClassText(Runtime, HeroStats), ContentWidth, ContentHeight);
}

void UpgradeStatsLogic::BuildUpgradeStats(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	UpgradeStatsLogic::SetHero(Runtime, Self, HeroStats);
}

void UpgradeStatsLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Static(Kind::UpgradeStats, Shared::UpgradeStatsGlyphs));
		Index = IntMath::Add(Index, 1))
	{
		for (GameValue GlyphIndex = 0; GlyphIndex <
			Runtime.Length(Runtime.At(Runtime.Static(Kind::UpgradeStats, Shared::UpgradeStatsGlyphs), Index));
			GlyphIndex = IntMath::Add(GlyphIndex, 1))
		{
			StatSymbolsLogic::DrawStatSymbol(Runtime,
				Context,
				Runtime.At(
					Runtime.At(Runtime.Static(Kind::UpgradeStats, Shared::UpgradeStatsGlyphs), Index), GlyphIndex),
				ScreenX,
				ScreenY);
			ScreenX = IntMath::Add(ScreenX, LayoutRules::UpgradeStatsDrawContentScreenXOffset);
		}

		ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		ScreenY = IntMath::Add(ScreenY, LayoutRules::UpgradeStatsDrawContentScreenYOffset);
	}
}

void UpgradeStatsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::UpgradeStats, __FUNCTION__);

	const GameValue Glyphs = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.FillRows(Glyphs, 0, Kind::ArrayOfByte, GameTables::UpgradeStatsGlyphs);
	Runtime.Static(Kind::UpgradeStats, Shared::UpgradeStatsGlyphs) = Glyphs;
}

void UpgradeStatsLogic::SetHero(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.NumberText(HeroStatsLogic::GetAttributePoints(Runtime, HeroStats)),
			LayoutRules::UpgradeStatsSetHeroTextGaugeOriginX,
			LayoutRules::UpgradeStatsSetHeroTextGaugeOriginY));

	for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
	{
		const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

		const GameValue Builder = Runtime.AppendText(
			TextBuilder, Runtime.NumberText(HeroStatsLogic::AllocatedAttribute(Runtime, HeroStats, Index)));
		const GameValue Builder2 = Runtime.AppendText(Builder, Runtime.Intern(GameText::PlusSign));
		const GameValue EquipmentAttributeAt = HeroStatsLogic::GetEquipmentAttributeAt(Runtime, HeroStats, Index);
		const GameValue Text = Runtime.FinishText(Runtime.AppendText(Builder2,
			Runtime.NumberText(
				IntMath::Add(EquipmentAttributeAt, HeroStatsLogic::GetSkillAttributeAt(Runtime, HeroStats, Index)))));
		Behavior::WidgetGroupAddChild(Runtime,
			Self,
			GaugeSegmentLogic::BuildTextGauge(Runtime,
				Text,
				LayoutRules::UpgradeStatsSetHeroTextGaugeOriginXStep2,
				IntMath::Add(16, IntMath::Multiply(Index, 14))));
	}
}

void StatLineLogic::BuildStatLine(Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
}

void StatLineLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue PointButton = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsPointButton);
	const GameValue IsEnabled = Behavior::WidgetIsEnabled(Runtime, Self) == 0;
	const GameValue ScaledIsEnabled = IntMath::Multiply(IsEnabled, 11);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		PointButton,
		ScaledIsEnabled,
		0,
		LayoutRules::StatLineDrawDrawRegionWidth,
		LayoutRules::StatLineDrawDrawRegionHeight,
		0,
		ScreenX,
		Behavior::WidgetScreenY(Runtime, Self),
		20);
}

void SkillLevelLabelLogic::BuildSkillLevelLabel(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SkillLabelLogic::BuildSkillLabel(Runtime, Self, HeroSkill);
}

void SkillLevelLabelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	HeroSkillLogic::DrawSkillIcon(Runtime, SkillLabelLogic::GetSkill(Runtime, Self), Context, ScreenX, ScreenY);
	const GameValue Skill = SkillLabelLogic::GetSkill(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::SkillLevelLabelDrawScreenXOffset);
	HeroSkillLogic::DrawSkillLevel(
		Runtime, Skill, Context, AdjustedScreenX, IntMath::Add(ScreenY, LayoutRules::SkillLevelLabelDrawScreenYOffset));
	const GameValue Skill2 = SkillLabelLogic::GetSkill(Runtime, Self);
	const GameValue AdjustedScreenX2 = IntMath::Add(ScreenX, LayoutRules::SkillLevelLabelDrawScreenXOffsetStep2);
	HeroSkillLogic::DrawSkillRequirements(Runtime,
		Skill2,
		Context,
		AdjustedScreenX2,
		IntMath::Add(ScreenY, LayoutRules::SkillLevelLabelDrawScreenYOffsetStep2));
}

void SkillGaugeLogic::BuildSkillGauge(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	SkillGaugeLogic::SetHero(Runtime, Self, HeroStats);
}

void SkillGaugeLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Static(Kind::SkillGauge, Shared::SkillGaugeGlyphs));
		Index = IntMath::Add(Index, 1))
	{
		for (GameValue GlyphIndex = 0;
			GlyphIndex < Runtime.Length(Runtime.At(Runtime.Static(Kind::SkillGauge, Shared::SkillGaugeGlyphs), Index));
			GlyphIndex = IntMath::Add(GlyphIndex, 1))
		{
			StatSymbolsLogic::DrawStatSymbol(Runtime,
				Context,
				Runtime.At(Runtime.At(Runtime.Static(Kind::SkillGauge, Shared::SkillGaugeGlyphs), Index), GlyphIndex),
				ScreenX,
				ScreenY);
			ScreenX = IntMath::Add(ScreenX, LayoutRules::SkillGaugeDrawContentScreenXOffset);
		}

		ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		ScreenY = IntMath::Add(ScreenY, LayoutRules::SkillGaugeDrawContentScreenYOffset);
	}
}

void SkillGaugeLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SkillGauge, __FUNCTION__);

	const GameValue Glyphs = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(Glyphs, 0) = Runtime.CopyRow(Kind::ArrayOfByte, GameTables::SkillGaugeGlyphs);
	Runtime.Static(Kind::SkillGauge, Shared::SkillGaugeGlyphs) = Glyphs;
}

void SkillGaugeLogic::SetHero(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Behavior::WidgetGroupAddChild(Runtime,
		Self,
		GaugeSegmentLogic::BuildTextGauge(Runtime,
			Runtime.NumberText(HeroStatsLogic::GetSkillPoints(Runtime, HeroStats)),
			LayoutRules::SkillGaugeSetHeroTextGaugeOriginX,
			LayoutRules::SkillGaugeSetHeroTextGaugeOriginY));
}

void SkillCostLabelLogic::BuildSkillDescription(
	Engine& Runtime, GameValue Self, GameValue HeroSkill, GameValue ContentWidth, GameValue ContentHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SkillLevelLabelLogic::BuildSkillLevelLabel(Runtime, Self, HeroSkill);
	Behavior::WidgetSetBounds(Runtime,
		Self,
		LayoutRules::SkillCostLabelBuildSkillDescriptionSetBoundsLeft,
		LayoutRules::SkillCostLabelBuildSkillDescriptionSetBoundsTop,
		ContentWidth,
		ContentHeight);

	if (Runtime.Field(Self, FieldId::SkillCostLabelParagraph) == 0)
	{
		const GameValue Paragraph = Runtime.New(Kind::Paragraph);
		ParagraphLogic::WrapParagraphToBounds(
			Runtime, Paragraph, HeroSkillLogic::Description(Runtime, HeroSkill), ContentWidth, ContentHeight);
		Runtime.Field(Self, FieldId::SkillCostLabelParagraph) = Paragraph;
	}

	ParagraphLogic::SetTextColor(Runtime, Runtime.Field(Self, FieldId::SkillCostLabelParagraph), Palette::Parchment);
	ParagraphLogic::AdvanceText(Runtime, Runtime.Field(Self, FieldId::SkillCostLabelParagraph));
}

void SkillCostLabelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Skill = SkillLabelLogic::GetSkill(Runtime, Self);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	GameValue DrawDescription =
		HeroSkillLogic::DrawDescription(Runtime, Skill, Context, ScreenX, Behavior::WidgetScreenY(Runtime, Self));

	if (Runtime.Field(Self, FieldId::SkillCostLabelParagraph) != 0)
	{
		const GameValue Paragraph = Runtime.Field(Self, FieldId::SkillCostLabelParagraph);
		WidgetLogic::MoveTo(Runtime, Paragraph, Behavior::WidgetScreenX(Runtime, Self), DrawDescription);
		ParagraphLogic::Draw(Runtime, Runtime.Field(Self, FieldId::SkillCostLabelParagraph), Context);
		DrawDescription = IntMath::Add(DrawDescription,
			ParagraphLogic::TextHeight(Runtime, Runtime.Field(Self, FieldId::SkillCostLabelParagraph)));
	}

	const GameValue Index = IntMath::Add(DrawDescription, 4);

	if (Runtime.Field(Self, FieldId::SkillCostLabelCaption) == 0)
	{
		return;
	}

	if (HeroSkillLogic::HasCostFlag(Runtime, SkillLabelLogic::GetSkill(Runtime, Self)) == 0)
	{
		return;
	}

	const GameValue Label = Runtime.Field(Self, FieldId::SkillCostLabelCaption);
	WidgetLogic::MoveTo(Runtime, Label, Behavior::WidgetScreenX(Runtime, Self), Index);
	Behavior::LabelDraw(Runtime, Runtime.Field(Self, FieldId::SkillCostLabelCaption), Context);
}

void SkillCostLabelLogic::SetSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SkillLabelLogic::SetSkill(Runtime, Self, HeroSkill);

	if (Runtime.Field(Self, FieldId::SkillCostLabelParagraph) != 0)
	{
		const GameValue Paragraph = Runtime.Field(Self, FieldId::SkillCostLabelParagraph);
		ParagraphLogic::SetText(Runtime, Paragraph, HeroSkillLogic::Description(Runtime, HeroSkill));
		ParagraphLogic::AdvanceText(Runtime, Runtime.Field(Self, FieldId::SkillCostLabelParagraph));
	}

	if (Runtime.Field(Self, FieldId::SkillCostLabelCaption) == 0)
	{
		const GameValue Label = Runtime.New(Kind::Label);
		const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

		const GameValue Builder =
			Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::SkillCostLabelSetSkillLine1));
		const GameValue Builder2 = Runtime.AppendNumber(
			Builder, Runtime.Divide(HeroSkillLogic::ScaledSkillValue(Runtime, HeroSkill), CombatUnits::BasisPoints));
		const GameValue SkillNames = Runtime.Static(Kind::HeroSkill, Shared::HeroSkillSkillNames);
		LabelLogic::SetPlainLabel(Runtime,
			Label,
			Runtime.FinishText(Runtime.AppendText(Builder2,
				Runtime.At(SkillNames, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime))))));
		Runtime.Field(Self, FieldId::SkillCostLabelCaption) = Label;
		LabelLogic::SetTextColor(Runtime, Runtime.Field(Self, FieldId::SkillCostLabelCaption), Palette::WarningRed);
		return;
	}

	const GameValue Label2 = Runtime.Field(Self, FieldId::SkillCostLabelCaption);
	const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder3 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::SkillCostLabelSetSkillLine1));
	const GameValue Builder4 = Runtime.AppendNumber(
		Builder3, Runtime.Divide(HeroSkillLogic::ScaledSkillValue(Runtime, HeroSkill), CombatUnits::BasisPoints));
	const GameValue SkillNames2 = Runtime.Static(Kind::HeroSkill, Shared::HeroSkillSkillNames);
	LabelLogic::SetText(Runtime,
		Label2,
		Runtime.FinishText(Runtime.AppendText(Builder4,
			Runtime.At(SkillNames2, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime))))));
}

void SkillLabelLogic::BuildSkillLabel(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Behavior::SkillLabelSetSkill(Runtime, Self, HeroSkill);
}

void SkillLabelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillBackground =
		Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsSkillBackground);
	const GameValue LabelLeft =
		IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::SkillLabelDrawScreenXInset);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		SkillBackground,
		LabelLeft,
		IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Self), LayoutRules::SkillLabelDrawScreenYInset),
		20);
	const GameValue HeroSkill = Runtime.Field(Self, FieldId::SkillLabelHeroSkill);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	HeroSkillLogic::DrawSkillIcon(Runtime, HeroSkill, Context, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
}

GameValue SkillLabelLogic::GetSkill(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::SkillLabelHeroSkill);
}

void SkillLabelLogic::SetSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::SkillLabelHeroSkill) = HeroSkill;
}

void ItemCellLogic::BuildItemCell(
	Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::ItemCellItem) = Equipment;
	WidgetLogic::MoveTo(Runtime, Self, CellX, CellY);
}

void ItemCellLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Item = Runtime.Field(Self, FieldId::ItemCellItem);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	EquipmentLogic::DrawIcon(Runtime, Item, Context, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
}

GameValue ItemCellLogic::Item(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ItemCellItem);
}

void ItemCellLogic::SetItem(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemCellItem) = Equipment;
}

void EquippedCellLogic::BuildEquippedCell(
	Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemCellLogic::BuildItemCell(Runtime, Self, Equipment, CellX, CellY);
}

void EquippedCellLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemCellLogic::Draw(Runtime, Self, Context);
	const GameValue StatNames = Runtime.Static(Kind::Equipment, Shared::EquipmentStatNames);
	const GameValue SelectedStringRow =
		Runtime.At(StatNames, EquipmentLogic::EquipmentSlot(Runtime, ItemCellLogic::Item(Runtime, Self)));
	const GameValue IconLeft =
		IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::EquippedCellDrawScreenXOffset);
	const GameValue IconTop =
		IntMath::Add(Behavior::WidgetScreenY(Runtime, Self), LayoutRules::EquippedCellDrawScreenYOffset);
	const GameValue NameColor = EquipmentLogic::NameColor(Runtime, ItemCellLogic::Item(Runtime, Self));
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		SelectedStringRow,
		IconLeft,
		IconTop,
		6,
		NameColor,
		EquipmentLogic::OutlineColor(Runtime, ItemCellLogic::Item(Runtime, Self)));
}

void ItemSummaryLogic::BuildItemSummary(Engine& Runtime,
	GameValue Self,
	GameValue Equipment,
	GameValue CellX,
	GameValue CellY,
	GameValue BoxWidth,
	GameValue BoxHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemPreviewCellLogic::BuildItemPreviewCell(Runtime, Self, Equipment, 30, 74, BoxWidth, BoxHeight);
	ItemSummaryLogic::SetItem(Runtime, Self, Equipment);
}

void ItemSummaryLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Item = ItemCellLogic::Item(Runtime, Self);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	EquipmentLogic::DrawEquipmentSummary(Runtime, Item, Context, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
	const GameValue Index =
		Runtime.Remainder(EquipmentLogic::DefinitionIndex(Runtime, ItemCellLogic::Item(Runtime, Self)), 180);
	GameValue Index2 = IntMath::Add(Behavior::WidgetScreenY(Runtime, Self), LayoutRules::ItemSummaryDrawScreenYOffset);
	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);

	if (Index < 135)
	{
		for (GameValue Index3 = 0; Index3 < 3; Index3 = IntMath::Add(Index3, 1))
		{
			if (ItemAttributeLogic::IsEmptyAttribute(
					Runtime, EquipmentLogic::GetAttributesAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index3)) == 0)
			{
				ItemAttributeLogic::DrawContent(Runtime,
					EquipmentLogic::GetAttributesAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index3),
					Context,
					WidgetScreenX2,
					Index2,
					20);
				const GameValue AttributesAt =
					EquipmentLogic::GetAttributesAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index3);
				const GameValue AdjustedScreenX =
					IntMath::Add(WidgetScreenX2, LayoutRules::ItemSummaryDrawScreenXOffset);
				ItemAttributeLogic::DrawFormattedAttribute(Runtime,
					AttributesAt,
					Context,
					AdjustedScreenX,
					IntMath::Add(Index2, LayoutRules::ItemSummaryDrawSlotOffset));
				Index2 = IntMath::Add(Index2, 44);
			}
		}
	}
	else
	{
		for (GameValue NameIndex = 0; NameIndex < Runtime.Length(Runtime.Field(Self, FieldId::ItemSummaryItemNames));
			NameIndex = IntMath::Add(NameIndex, 1))
		{
			const GameValue ItemName = Runtime.At(Runtime.Field(Self, FieldId::ItemSummaryItemNames), NameIndex);
			const GameValue NameColor = Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors), 4);
			DrawingContextLogic::DrawStyledText(Runtime,
				Context,
				ItemName,
				WidgetScreenX2,
				Index2,
				20,
				NameColor,
				Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentOutlineColors), 4));
			Index2 = IntMath::Add(Index2, 22);
		}

		if (Index >= 153)
		{
			if (AttributeTableLogic::GetAttributeCount(
					Runtime, HeroStatsLogic::GetAttributeTable(Runtime, SaveGameLogic::CurrentHero(Runtime))) < 0 ||
				Runtime.Field(Self, FieldId::ItemSummaryEquipmentMode) == 0)
			{
				GameValue DescriptionIndex = 0;

				while (DescriptionIndex < Runtime.Length(Runtime.Field(Self, FieldId::ItemSummaryItemDescriptions)))
				{
					const GameValue ItemDescription =
						Runtime.At(Runtime.Field(Self, FieldId::ItemSummaryItemDescriptions), DescriptionIndex);
					const GameValue NameColor =
						Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors), 0);
					DrawingContextLogic::DrawStyledText(Runtime,
						Context,
						ItemDescription,
						WidgetScreenX2,
						Index2,
						20,
						NameColor,
						Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentOutlineColors), 0));
					Index2 = IntMath::Add(Index2, 22);
					DescriptionIndex = IntMath::Add(DescriptionIndex, 1);
				}
			}
			else
			{
				for (GameValue DescriptionIndex = 0;
					DescriptionIndex < Runtime.Length(Runtime.Field(Self, FieldId::ItemSummaryItemDescriptions));
					DescriptionIndex = IntMath::Add(DescriptionIndex, 1))
				{
					const GameValue ItemDescription =
						Runtime.At(Runtime.Field(Self, FieldId::ItemSummaryItemDescriptions), DescriptionIndex);
					const GameValue NameColor =
						Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors), 5);
					DrawingContextLogic::DrawStyledText(Runtime,
						Context,
						ItemDescription,
						WidgetScreenX2,
						Index2,
						20,
						NameColor,
						Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentOutlineColors), 5));
					Index2 = IntMath::Add(Index2, 22);
				}
			}
		}
	}

	GameValue Index4 = IntMath::Add(WidgetScreenX2, LayoutRules::ItemSummaryDrawScreenXOffsetStep2);

	if (EquipmentLogic::IsIdentified(Runtime, ItemCellLogic::Item(Runtime, Self)) == 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
		DrawingContextLogic::DrawString(
			Runtime, Context, Runtime.Intern(GameText::ItemSummaryDrawLine1), WidgetScreenX2, Index2, 20);
		return;
	}

	for (GameValue Index5 = 0; Index5 < 4; Index5 = IntMath::Add(Index5, 1))
	{
		if (EquipmentLogic::GetUpgradeParameterAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index5) != 0)
		{
			DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentGradeNames), Index5),
				Index4,
				Index2,
				24);

			if (EquipmentLogic::GetUpgradeParameterAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index5) > 0)
			{
				DrawingContextLogic::SetColor(Runtime, Context, Palette::Green);
				const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

				const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::PlusSign));
				DrawingContextLogic::DrawString(Runtime,
					Context,
					Runtime.FinishText(Runtime.AppendNumber(Builder,
						EquipmentLogic::GetUpgradeParameterAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index5))),
					Index4,
					Index2,
					20);
			}
			else
			{
				DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
				const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

				const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(L""));
				DrawingContextLogic::DrawString(Runtime,
					Context,
					Runtime.FinishText(Runtime.AppendNumber(Builder,
						EquipmentLogic::GetUpgradeParameterAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index5))),
					Index4,
					Index2,
					20);
			}

			Index4 = IntMath::Add(Index4, 44);
		}
	}
}

void ItemSummaryLogic::SetItem(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemCellLogic::SetItem(Runtime, Self, Equipment);
	const GameValue TemplateWithinTier =
		Runtime.Remainder(EquipmentLogic::DefinitionIndex(Runtime, Equipment), EquipmentPools::TemplatesPerGrade);
	Runtime.Field(Self, FieldId::ItemSummaryEquipmentMode) =
		SaveGameLogic::IsEquipped(Runtime, ItemCellLogic::Item(Runtime, Self));

	if (TemplateWithinTier < 135)
	{
		Runtime.Field(Self, FieldId::ItemSummaryItemNames) = 0;
		Runtime.Field(Self, FieldId::ItemSummaryItemDescriptions) = 0;
		return;
	}

	const GameValue Text =
		ItemAttributeLogic::FormatDescription(Runtime, EquipmentLogic::GetAttributesAt(Runtime, Equipment, 0), 1);
	Runtime.Field(Self, FieldId::ItemSummaryItemNames) = GameRandomLogic::WrapParagraph(
		Runtime, Text, Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont), 59, Layout::ItemSummaryWrapWidth);

	if (TemplateWithinTier < 153)
	{
		return;
	}

	const GameValue SetIndex = EquipmentLogic::FindSet(Runtime, TemplateWithinTier);

	if (SetIndex < 0)
	{
		return;
	}

	const GameValue Attributes = Runtime.Static(Kind::GameData, Shared::GameDataAttributes);
	const GameValue Attribute = Runtime.At(Attributes, SetIndex);
	const GameValue Bonus = Runtime.New(Kind::ItemAttribute);
	AttributeTableLogic::AssignSetBonus(Runtime, Bonus, Attribute);
	const GameValue Description = ItemAttributeLogic::FormatDescription(Runtime, Bonus, 1);
	Runtime.Field(Self, FieldId::ItemSummaryItemDescriptions) = GameRandomLogic::WrapParagraph(Runtime,
		Description,
		Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont),
		59,
		Layout::ItemSummaryWrapWidth);
}

void UpgradePreviewLogic::BuildUpgradePreview(
	Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	FramedItemCellLogic::BuildFramedItemCell(Runtime, Self, Equipment, 8, 28);
	const GameValue UpgradeCost = EquipmentLogic::UpgradeCost(Runtime, Equipment);
	Runtime.Field(Self, FieldId::UpgradePreviewPrice) = GaugeSegmentLogic::BuildNumericGauge(Runtime,
		UpgradeCost,
		36,
		LayoutRules::UpgradePreviewBuildNumericGaugeOriginX,
		IntMath::Add(48, Runtime.FontHeight(Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont))));
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, AnimatedSprite, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJbXma)));
	Runtime.Field(Self, FieldId::UpgradePreviewCoin) = AnimatedSprite;
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::UpgradePreviewCoin), 5);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::UpgradePreviewCoin),
		LayoutRules::UpgradePreviewBuildMoveToTargetX,
		LayoutRules::UpgradePreviewBuildMoveToTargetY);
	AnimationClipLogic::LoadSheets(
		Runtime, AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::UpgradePreviewCoin)));
}

void UpgradePreviewLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, ItemCellLogic::Item(Runtime, Self)) != 0)
	{
		return;
	}

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	EquipmentLogic::DrawIcon(Runtime, ItemCellLogic::Item(Runtime, Self), Context, ScreenX, ScreenY);
	const GameValue Item = ItemCellLogic::Item(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::UpgradePreviewDrawScreenXOffset);
	EquipmentLogic::DrawName(
		Runtime, Item, Context, AdjustedScreenX, IntMath::Add(ScreenY, LayoutRules::UpgradePreviewDrawScreenYOffset));
	const GameValue Rank = EquipmentLogic::Rank(Runtime, ItemCellLogic::Item(Runtime, Self));

	if (Rank >= IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeSteps)), 1))
	{
		const GameValue Text = Runtime.Intern(GameText::UpgradePreviewDrawLine1);
		const GameValue AdjustedScreenX2 = IntMath::Add(ScreenX, LayoutRules::UpgradePreviewDrawScreenXOffset);
		DrawingContextLogic::DrawStyledText(Runtime,
			Context,
			Text,
			AdjustedScreenX2,
			IntMath::Add(ScreenY, LayoutRules::UpgradePreviewDrawScreenYOffsetStep2),
			20,
			Palette::Copper,
			Palette::Parchment);
		return;
	}

	const GameValue Attribute = AttributeTableLogic::GetAttribute(
		Runtime, HeroStatsLogic::GetAttributeTable(Runtime, SaveGameLogic::CurrentHero(Runtime)));
	GameValue AttributeBonus = 0;

	if (ItemAttributeLogic::GetKind(Runtime, Attribute) >= 0)
	{
		if (EquipmentLogic::EquipmentSlot(Runtime, ItemCellLogic::Item(Runtime, Self)) == 0)
		{
			AttributeBonus = ItemAttributeLogic::WeaponDamageBonus(Runtime, Attribute);
		}
		else
		{
			AttributeBonus = ItemAttributeLogic::DefenseBonus(Runtime, Attribute);
		}
	}

	const GameValue AdjustedScreenX3 = IntMath::Add(ScreenX, LayoutRules::UpgradePreviewDrawScreenXOffset);
	EquipmentLogic::DrawEnhancementCost(
		Runtime, Context, AdjustedScreenX3, IntMath::Add(ScreenY, LayoutRules::UpgradePreviewDrawScreenYOffsetStep2));
	Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::UpgradePreviewCoin), Context);
	GaugeSegmentLogic::Draw(Runtime, Runtime.Field(Self, FieldId::UpgradePreviewPrice), Context);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::UpgradePreviewDrawLine2));
	const GameValue Builder2 = Runtime.AppendText(Builder,
		Runtime.NumberText(
			Runtime.Divide(EquipmentLogic::UpgradeChance(Runtime, ItemCellLogic::Item(Runtime, Self)), 100)));
	const GameValue Builder3 = Runtime.AppendText(Builder2, Runtime.Intern(GameText::Period));
	const GameValue Builder4 = Runtime.AppendText(Builder3,
		Runtime.NumberText(
			Runtime.Remainder(EquipmentLogic::UpgradeChance(Runtime, ItemCellLogic::Item(Runtime, Self)), 100)));
	const GameValue Text2 = Runtime.FinishText(Runtime.AppendText(Builder4, Runtime.Intern(GameText::PercentSign)));
	const GameValue AdjustedScreenX4 = IntMath::Add(ScreenX, LayoutRules::UpgradePreviewDrawScreenXOffset);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text2,
		AdjustedScreenX4,
		IntMath::Add(ScreenY, LayoutRules::UpgradePreviewDrawScreenYOffsetStep3),
		20,
		Palette::Copper,
		Palette::Parchment);
	const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder5 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::UpgradePreviewDrawLine3));
	const GameValue Builder6 =
		Runtime.AppendNumber(Builder5, EquipmentLogic::Rank(Runtime, ItemCellLogic::Item(Runtime, Self)));
	const GameValue Builder7 = Runtime.AppendText(Builder6, Runtime.Intern(GameText::UpgradeArrow));
	const GameValue Text3 = Runtime.FinishText(Runtime.AppendNumber(
		Builder7, IntMath::Add(EquipmentLogic::Rank(Runtime, ItemCellLogic::Item(Runtime, Self)), 1)));
	const GameValue AdjustedScreenX5 = IntMath::Add(ScreenX, LayoutRules::UpgradePreviewDrawScreenXOffset);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text3,
		AdjustedScreenX5,
		IntMath::Add(ScreenY, LayoutRules::UpgradePreviewDrawScreenYOffsetStep4),
		20,
		Palette::Copper,
		Palette::Parchment);
	const GameValue TextBuilder3 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder8 =
		Runtime.AppendText(TextBuilder3, EquipmentLogic::SlotName(Runtime, ItemCellLogic::Item(Runtime, Self)));
	const GameValue Builder9 = Runtime.AppendText(Builder8, Runtime.Intern(GameText::Space));
	const GameValue Builder10 = Runtime.AppendNumber(Builder9,
		Runtime.Divide(EquipmentLogic::CurrentStat(Runtime, ItemCellLogic::Item(Runtime, Self), AttributeBonus),
			CombatUnits::BasisPoints,
			true));
	const GameValue Builder11 = Runtime.AppendText(Builder10, Runtime.Intern(GameText::UpgradeArrow));
	const GameValue Item2 = ItemCellLogic::Item(Runtime, Self);
	const GameValue Builder12 = Runtime.AppendNumber(Builder11,
		Runtime.Divide(EquipmentLogic::StatAtUpgrade(Runtime,
						   Item2,
						   AttributeBonus,
						   IntMath::Add(EquipmentLogic::Rank(Runtime, ItemCellLogic::Item(Runtime, Self)), 1)),
			CombatUnits::BasisPoints,
			true));
	const GameValue Text4 = Runtime.FinishText(Builder12);
	const GameValue AdjustedScreenX6 = IntMath::Add(ScreenX, LayoutRules::UpgradePreviewDrawScreenXOffset);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text4,
		AdjustedScreenX6,
		IntMath::Add(ScreenY, LayoutRules::UpgradePreviewDrawScreenYOffsetStep5),
		20,
		Palette::Copper,
		Palette::Parchment);
}

void UpgradePreviewLogic::ShowItem(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemCellLogic::SetItem(Runtime, Self, Equipment);
	const GameValue Price = Runtime.Field(Self, FieldId::UpgradePreviewPrice);
	GaugeSegmentLogic::SetDigits(Runtime, Price, Runtime.NumberText(EquipmentLogic::UpgradeCost(Runtime, Equipment)));
}

GameValue ItemAttributeLogic::AccuracyBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return ReadAttributeBonus(Runtime, Self, AffixRules::AccuracyBonus);
}

void ItemAttributeLogic::AssignAttributeAmount(
	Engine& Runtime, GameValue Self, GameValue AttributeKind, GameValue Magnitude)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemAttributeKind) = int8_t(AttributeKind);
	Runtime.Field(Self, FieldId::ItemAttributeAmount) = Magnitude;
}

void ItemAttributeLogic::ClearAffix(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemAttributeLogic::AssignAttributeAmount(Runtime, Self, -1, 0);
}

void ItemAttributeLogic::CopyAttribute(Engine& Runtime, GameValue Self, GameValue ItemAttribute)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemAttributeLogic::CopyFrom(Runtime, Self, ItemAttribute);
}

void ItemAttributeLogic::CopyFrom(Engine& Runtime, GameValue Self, GameValue ItemAttribute)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemAttributeKind) = Runtime.Field(ItemAttribute, FieldId::ItemAttributeKind);
	Runtime.Field(Self, FieldId::ItemAttributeAmount) = Runtime.Field(ItemAttribute, FieldId::ItemAttributeAmount);
}

GameValue ItemAttributeLogic::CreateItemAttribute(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::ItemAttribute, __FUNCTION__);

	const GameValue ItemAttribute = Runtime.New(Kind::ItemAttribute);
	const GameValue Minimum =
		Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataItemDescriptors), Index),
			FieldId::ItemDescriptorMinimum);
	const GameValue WeightedMinimum = IntMath::Multiply(
		Minimum, Runtime.At(Runtime.Static(Kind::ItemAttribute, Shared::ItemAttributeAttributeTypes), Index));
	const GameValue Maximum =
		Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataItemDescriptors), Index),
			FieldId::ItemDescriptorMaximum);
	ItemAttributeLogic::AssignAttributeAmount(Runtime,
		ItemAttribute,
		Index,
		GameRandomLogic::NextInRange(Runtime,
			WeightedMinimum,
			IntMath::Multiply(
				Maximum, Runtime.At(Runtime.Static(Kind::ItemAttribute, Shared::ItemAttributeAttributeTypes), Index))));
	return ItemAttribute;
}

GameValue ItemAttributeLogic::CriticalChanceBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::CriticalChanceBonus);
}

GameValue ItemAttributeLogic::CriticalDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::CriticalDamageBonus);
}

GameValue ItemAttributeLogic::DefenseBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::DefenseBonus);
}

GameValue ItemAttributeLogic::DemonDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::DemonDamageBonus);
}

GameValue ItemAttributeLogic::DemonReduction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::DemonReduction);
}

void ItemAttributeLogic::DrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue AnchorMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemAttributeLogic::IsEmptyAttribute(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue ItemDescriptors = Runtime.Static(Kind::GameData, Shared::GameDataItemDescriptors);
	const GameValue Name = Runtime.Field(
		Runtime.At(ItemDescriptors, Runtime.Field(Self, FieldId::ItemAttributeKind)), FieldId::ItemDescriptorName);
	const GameValue NameColor = ItemAttributeLogic::NameColor(Runtime, Self);
	DrawingContextLogic::DrawStyledText(
		Runtime, Context, Name, X, Y, AnchorMode, NameColor, ItemAttributeLogic::OutlineColor(Runtime, Self));
}

void ItemAttributeLogic::DrawFormattedAttribute(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemAttributeLogic::IsEmptyAttribute(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue Text = ItemAttributeLogic::FormatDescription(Runtime, Self, 1);
	const GameValue NameColor = ItemAttributeLogic::NameColor(Runtime, Self);
	DrawingContextLogic::DrawStyledText(
		Runtime, Context, Text, X, Y, 20, NameColor, ItemAttributeLogic::OutlineColor(Runtime, Self));
}

GameValue ItemAttributeLogic::DropRateBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::DropRateBonus);
}

GameValue ItemAttributeLogic::EvasionBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::EvasionBonus);
}

GameValue ItemAttributeLogic::FireBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::FireBonus);
}

GameValue ItemAttributeLogic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::FireResistance);
}

GameValue ItemAttributeLogic::FormatDescription(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemAttributeLogic::IsEmptyAttribute(Runtime, Self) != 0)
	{
		return Runtime.Intern(L"");
	}

	if (Enabled == 0)
	{
		const GameValue ItemDescriptors = Runtime.Static(Kind::GameData, Shared::GameDataItemDescriptors);
		return Runtime.Field(Runtime.At(ItemDescriptors, Runtime.Field(Self, FieldId::ItemAttributeKind)),
			FieldId::ItemDescriptorDescription);
	}

	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue ItemDescriptors2 = Runtime.Static(Kind::GameData, Shared::GameDataItemDescriptors);
	const GameValue StringToCharArray =
		Runtime.Characters(Runtime.Field(Runtime.At(ItemDescriptors2, Runtime.Field(Self, FieldId::ItemAttributeKind)),
			FieldId::ItemDescriptorDescription));

	for (GameValue StringToCharArrayIndex = 0; StringToCharArrayIndex < Runtime.Length(StringToCharArray);
		StringToCharArrayIndex = IntMath::Add(StringToCharArrayIndex, 1))
	{
		if (Runtime.At(StringToCharArray, StringToCharArrayIndex) == 124)
		{
			StringToCharArrayIndex = IntMath::Add(StringToCharArrayIndex, 1);

			if (Runtime.At(StringToCharArray, StringToCharArrayIndex) == 118)
			{
				const GameValue ModifierAmount = Runtime.Field(Self, FieldId::ItemAttributeAmount);
				const GameValue AttributeTypes =
					Runtime.Static(Kind::ItemAttribute, Shared::ItemAttributeAttributeTypes);
				Runtime.AppendNumber(TextBuilder,
					Runtime.Divide(
						ModifierAmount, Runtime.At(AttributeTypes, Runtime.Field(Self, FieldId::ItemAttributeKind))));
			}
		}
		else
		{
			Runtime.AppendCharacter(TextBuilder, Runtime.At(StringToCharArray, StringToCharArrayIndex));
		}
	}

	return Runtime.FinishText(TextBuilder);
}

GameValue ItemAttributeLogic::GetAmount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ItemAttributeAmount);
}

GameValue ItemAttributeLogic::GetKind(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ItemAttributeKind);
}

GameValue ItemAttributeLogic::HealthBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::HealthBonus);
}

GameValue ItemAttributeLogic::IceBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::IceBonus);
}

GameValue ItemAttributeLogic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::IceResistance);
}

void ItemAttributeLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ItemAttribute, __FUNCTION__);

	Runtime.Static(Kind::ItemAttribute, Shared::ItemAttributeAttributeTypes) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::ItemAttributeAttributeTypes);
}

bool ItemAttributeLogic::IsEmptyAttribute(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ItemAttributeKind) < 0;
}

bool ItemAttributeLogic::IsKind(Engine& Runtime, GameValue Self, GameValue AttributeKind)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FirstKindInFamily = IntMath::Subtract(AttributeKind, Runtime.Remainder(AttributeKind, 3));

	if (Runtime.Field(Self, FieldId::ItemAttributeKind) < FirstKindInFamily)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::ItemAttributeKind) <= IntMath::Add(FirstKindInFamily, 2);
}

GameValue ItemAttributeLogic::LifeSteal(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::LifeSteal);
}

GameValue ItemAttributeLogic::LightningBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::LightningBonus);
}

GameValue ItemAttributeLogic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::LightningResistance);
}

GameValue ItemAttributeLogic::NameColor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue NameColors = Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors);
	return Runtime.At(
		NameColors, IntMath::Add(Runtime.Remainder(Runtime.Field(Self, FieldId::ItemAttributeKind), 3), 1));
}

GameValue ItemAttributeLogic::OutlineColor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue OutlineColors = Runtime.Static(Kind::Equipment, Shared::EquipmentOutlineColors);
	return Runtime.At(
		OutlineColors, IntMath::Add(Runtime.Remainder(Runtime.Field(Self, FieldId::ItemAttributeKind), 3), 1));
}

GameValue ItemAttributeLogic::ResourceRecoveryBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::ResourceRecoveryBonus);
}

void ItemAttributeLogic::SetKind(Engine& Runtime, GameValue Self, GameValue NewKind)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemAttributeKind) = int8_t(NewKind);
}

GameValue ItemAttributeLogic::SkillLevelBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::SkillLevelBonus);
}

GameValue ItemAttributeLogic::StunChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::StunChance);
}

GameValue ItemAttributeLogic::UndeadDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::UndeadDamageBonus);
}

GameValue ItemAttributeLogic::UndeadReduction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::UndeadReduction);
}

GameValue ItemAttributeLogic::WeaponDamageBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ReadAttributeBonus(Runtime, Self, AffixRules::WeaponDamageBonus);
}

void AttributeTableLogic::AssignSetBonus(Engine& Runtime, GameValue Attribute, GameValue Set)
{
	const GameValue Index = Runtime.Field(Set, FieldId::ItemAttributeDefinitionAttributeGroup);
	const GameValue Amount = Runtime.Field(Set, FieldId::ItemAttributeDefinitionAmount);
	const GameValue Types = Runtime.Static(Kind::ItemAttribute, Shared::ItemAttributeAttributeTypes);
	const GameValue Scale = Index >= 0 && Index < Runtime.Length(Types) ? Runtime.At(Types, Index) : 0;
	ItemAttributeLogic::AssignAttributeAmount(Runtime, Attribute, Index, Amount * Scale);
}

void AttributeTableLogic::BuildAttributeTable(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AttributeTableLogic::SelectAttribute(Runtime, Self, -1);
}

GameValue AttributeTableLogic::GetAttribute(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AttributeTableItemAttribute);
}

GameValue AttributeTableLogic::GetAttributeCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AttributeTableAttributeCount);
}

void AttributeTableLogic::SelectAttribute(Engine& Runtime, GameValue Self, GameValue SetBonusIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::AttributeTableAttributeCount) = int8_t(SetBonusIndex);
	const GameValue ItemAttribute = Runtime.New(Kind::ItemAttribute);

	if (SetBonusIndex >= 0)
	{
		const GameValue Sets = Runtime.Static(Kind::GameData, Shared::GameDataAttributes);
		AttributeTableLogic::AssignSetBonus(Runtime, ItemAttribute, Runtime.At(Sets, SetBonusIndex));
	}
	else
	{
		ItemAttributeLogic::ClearAffix(Runtime, ItemAttribute);
	}

	Runtime.Field(Self, FieldId::AttributeTableItemAttribute) = ItemAttribute;
}

void FramedItemCellLogic::BuildFramedItemCell(
	Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemCellLogic::BuildItemCell(Runtime, Self, Equipment, CellX, CellY);
}

void FramedItemCellLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemCellLogic::Draw(Runtime, Self, Context);
	const GameValue Item = ItemCellLogic::Item(Runtime, Self);
	const GameValue CellLeft =
		IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::FramedItemCellDrawScreenXOffset);
	EquipmentLogic::DrawName(Runtime,
		Item,
		Context,
		CellLeft,
		IntMath::Add(Behavior::WidgetScreenY(Runtime, Self), LayoutRules::FramedItemCellDrawScreenYOffset));
}

void AppraisalPreviewLogic::BuildAppraisalPreview(
	Engine& Runtime, GameValue Self, GameValue Equipment, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	FramedItemCellLogic::BuildFramedItemCell(Runtime, Self, Equipment, 8, 28);
	const GameValue IdentifyCost = EquipmentLogic::IdentifyCost(Runtime, Equipment);
	Runtime.Field(Self, FieldId::AppraisalPreviewPrice) = GaugeSegmentLogic::BuildNumericGauge(Runtime,
		IdentifyCost,
		36,
		LayoutRules::AppraisalPreviewBuildNumericGaugeOriginX,
		IntMath::Add(48, Runtime.FontHeight(Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont))));
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, AnimatedSprite, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJbXma)));
	Runtime.Field(Self, FieldId::AppraisalPreviewCoin) = AnimatedSprite;
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::AppraisalPreviewCoin), 5);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::AppraisalPreviewCoin),
		LayoutRules::AppraisalPreviewBuildMoveToTargetX,
		LayoutRules::AppraisalPreviewBuildMoveToTargetY);
	AnimationClipLogic::LoadSheets(
		Runtime, AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::AppraisalPreviewCoin)));
}

void AppraisalPreviewLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, ItemCellLogic::Item(Runtime, Self)) != 0)
	{
		return;
	}

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	EquipmentLogic::DrawIcon(Runtime, ItemCellLogic::Item(Runtime, Self), Context, ScreenX, ScreenY);
	const GameValue Item = ItemCellLogic::Item(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::AppraisalPreviewDrawScreenXOffset);
	EquipmentLogic::DrawName(
		Runtime, Item, Context, AdjustedScreenX, IntMath::Add(ScreenY, LayoutRules::AppraisalPreviewDrawScreenYOffset));

	if (EquipmentLogic::IsIdentified(Runtime, ItemCellLogic::Item(Runtime, Self)) == 0)
	{
		const GameValue Text = Runtime.Intern(GameText::AppraisalPreviewDrawLine1);
		const GameValue AdjustedScreenX2 = IntMath::Add(ScreenX, LayoutRules::AppraisalPreviewDrawScreenXOffset);
		DrawingContextLogic::DrawStyledText(Runtime,
			Context,
			Text,
			AdjustedScreenX2,
			IntMath::Add(ScreenY, LayoutRules::AppraisalPreviewDrawScreenYOffsetStep2),
			20,
			Palette::Copper,
			Palette::Parchment);
		Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::AppraisalPreviewCoin), Context);
		GaugeSegmentLogic::Draw(Runtime, Runtime.Field(Self, FieldId::AppraisalPreviewPrice), Context);
		return;
	}

	GameValue Index = IntMath::Add(ScreenX, LayoutRules::AppraisalPreviewDrawScreenXOffset);
	const GameValue AdjustedScreenY = IntMath::Add(ScreenY, LayoutRules::AppraisalPreviewDrawScreenYOffsetStep2);

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		if (EquipmentLogic::GetUpgradeParameterAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index2) != 0)
		{
			DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentGradeNames), Index2),
				Index,
				AdjustedScreenY,
				24);

			if (EquipmentLogic::GetUpgradeParameterAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index2) > 0)
			{
				DrawingContextLogic::SetColor(Runtime, Context, Palette::Green);
				const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

				const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::PlusSign));
				DrawingContextLogic::DrawString(Runtime,
					Context,
					Runtime.FinishText(Runtime.AppendNumber(Builder,
						EquipmentLogic::GetUpgradeParameterAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index2))),
					Index,
					AdjustedScreenY,
					20);
			}
			else
			{
				DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
				const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

				const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(L""));
				DrawingContextLogic::DrawString(Runtime,
					Context,
					Runtime.FinishText(Runtime.AppendNumber(Builder,
						EquipmentLogic::GetUpgradeParameterAt(Runtime, ItemCellLogic::Item(Runtime, Self), Index2))),
					Index,
					AdjustedScreenY,
					20);
			}

			Index = IntMath::Add(Index, 44);
		}
	}
}

void AppraisalPreviewLogic::ShowItem(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemCellLogic::SetItem(Runtime, Self, Equipment);
	const GameValue Price = Runtime.Field(Self, FieldId::AppraisalPreviewPrice);
	GaugeSegmentLogic::SetDigits(Runtime, Price, Runtime.NumberText(EquipmentLogic::IdentifyCost(Runtime, Equipment)));
}

void ItemPreviewCellLogic::BuildItemPreviewCell(Engine& Runtime,
	GameValue Self,
	GameValue Equipment,
	GameValue CellX,
	GameValue CellY,
	GameValue CellWidth,
	GameValue CellHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	FramedItemCellLogic::BuildFramedItemCell(Runtime, Self, Equipment, CellX, CellY);
	WidgetLogic::ResizeTo(Runtime, Self, CellWidth, CellHeight);
}

void ItemPreviewCellLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemCellLogic::Item(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue Item = ItemCellLogic::Item(Runtime, Self);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	EquipmentLogic::DrawEquipmentGrade(Runtime, Item, Context, ScreenX, ScreenY, WidgetLogic::Width(Runtime, Self));
}

void TradePreviewLogic::BuildTradePreview(
	Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	FramedItemCellLogic::BuildFramedItemCell(Runtime, Self, Equipment, 8, 28);
	const GameValue SellPrice = EquipmentLogic::SellPrice(Runtime, Equipment);
	Runtime.Field(Self, FieldId::TradePreviewPrice) = GaugeSegmentLogic::BuildNumericGauge(Runtime,
		SellPrice,
		36,
		LayoutRules::TradePreviewBuildNumericGaugeOriginX,
		IntMath::Add(48, Runtime.FontHeight(Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont))));
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, AnimatedSprite, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJbXma)));
	Runtime.Field(Self, FieldId::TradePreviewCoin) = AnimatedSprite;
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::TradePreviewCoin), 5);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::TradePreviewCoin),
		LayoutRules::TradePreviewBuildMoveToTargetX,
		LayoutRules::TradePreviewBuildMoveToTargetY);
	AnimationClipLogic::LoadSheets(
		Runtime, AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::TradePreviewCoin)));
}

void TradePreviewLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::IsEmpty(Runtime, ItemCellLogic::Item(Runtime, Self)) != 0)
	{
		return;
	}

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	EquipmentLogic::DrawIcon(Runtime, ItemCellLogic::Item(Runtime, Self), Context, ScreenX, ScreenY);
	const GameValue Item = ItemCellLogic::Item(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::TradePreviewDrawScreenXOffset);
	EquipmentLogic::DrawName(
		Runtime, Item, Context, AdjustedScreenX, IntMath::Add(ScreenY, LayoutRules::TradePreviewDrawScreenYOffset));
	const GameValue Item2 = ItemCellLogic::Item(Runtime, Self);
	const GameValue AdjustedScreenX2 = IntMath::Add(ScreenX, LayoutRules::TradePreviewDrawScreenXOffset);
	const GameValue AdjustedScreenY = IntMath::Add(ScreenY, LayoutRules::TradePreviewDrawScreenYOffsetStep2);
	EquipmentLogic::DrawEquipmentComparison(
		Runtime, Item2, Context, AdjustedScreenX2, AdjustedScreenY, Runtime.Field(Self, FieldId::TradePreviewBuying));
	Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::TradePreviewCoin), Context);
	GaugeSegmentLogic::Draw(Runtime, Runtime.Field(Self, FieldId::TradePreviewPrice), Context);
}

void TradePreviewLogic::SetBuying(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TradePreviewBuying) = Enabled;
}

void TradePreviewLogic::SetGambling(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TradePreviewGambling) = 1;
}

void TradePreviewLogic::ShowItem(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemCellLogic::SetItem(Runtime, Self, Equipment);

	if (Runtime.Field(Self, FieldId::TradePreviewBuying) == 0)
	{
		const GameValue Price = Runtime.Field(Self, FieldId::TradePreviewPrice);
		GaugeSegmentLogic::SetDigits(Runtime, Price, Runtime.NumberText(EquipmentLogic::SellPrice(Runtime, Equipment)));
		return;
	}

	const GameValue Price2 = Runtime.Field(Self, FieldId::TradePreviewPrice);

	GameValue DisplayPrice = 0;

	if (Runtime.Field(Self, FieldId::TradePreviewGambling) != 0)
	{
		DisplayPrice = IntMath::Multiply(EquipmentLogic::BuyPrice(Runtime, Equipment), Rewards::GamblePriceMultiplier);
	}
	else
	{
		DisplayPrice = EquipmentLogic::BuyPrice(Runtime, Equipment);
	}

	GaugeSegmentLogic::SetDigits(Runtime, Price2, Runtime.NumberText(DisplayPrice));
}

void ItemIconLogic::BuildItemIcon(
	Engine& Runtime, GameValue Self, GameValue Equipment, GameValue IconX, GameValue IconY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::ItemIconEquipment) = Equipment;
	WidgetLogic::ResizeTo(Runtime, Self, IconX, IconY);
}

void ItemIconLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Equipment = Runtime.Field(Self, FieldId::ItemIconEquipment);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	EquipmentLogic::DrawEquipmentBaseStats(
		Runtime, Equipment, Context, ScreenX, ScreenY, WidgetLogic::Width(Runtime, Self));
}

void ItemIconLogic::SetEquipment(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ItemIconEquipment) = Equipment;
}

void GoldDisplayLogic::BuildGoldDisplay(
	Engine& Runtime, GameValue Self, GameValue GoldAmount, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	Runtime.Field(Self, FieldId::GoldDisplayDigits) = GaugeSegmentLogic::BuildNumericGauge(
		Runtime, GoldAmount, 36, IntMath::Add(OriginX, LayoutRules::GoldDisplayBuildDigitsOffset), OriginY);
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, AnimatedSprite, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJbXma)));
	Runtime.Field(Self, FieldId::GoldDisplayCoin) = AnimatedSprite;
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::GoldDisplayCoin), 5);
	const GameValue Coin = Runtime.Field(Self, FieldId::GoldDisplayCoin);
	const GameValue AdjustedValue = IntMath::Add(OriginX, LayoutRules::GoldDisplayBuildValueOffset);
	WidgetLogic::MoveTo(
		Runtime, Coin, AdjustedValue, IntMath::Subtract(OriginY, LayoutRules::GoldDisplayBuildOriginYInset));
	AnimationClipLogic::LoadSheets(
		Runtime, AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::GoldDisplayCoin)));
}

GameValue GoldDisplayLogic::Digits(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::GoldDisplayDigits);
}

void GoldDisplayLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::GoldDisplayCoin), Context);
	GaugeSegmentLogic::Draw(Runtime, Runtime.Field(Self, FieldId::GoldDisplayDigits), Context);
}

void GoldDisplayLogic::SetAmount(Engine& Runtime, GameValue Self, GameValue Amount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Digits = Runtime.Field(Self, FieldId::GoldDisplayDigits);
	GaugeSegmentLogic::SetDigits(Runtime, Digits, Runtime.NumberText(Amount));
}

void EquipmentSlotLogic::BuildEquipmentSlot(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::EquipmentSlotEquipment) = Equipment;
}

void EquipmentSlotLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Equipment = Runtime.Field(Self, FieldId::EquipmentSlotEquipment);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	EquipmentLogic::DrawEquipmentIndex(Runtime, Equipment, Context, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
}

GameValue EquipmentSlotLogic::GetEquipment(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EquipmentSlotEquipment);
}

void EquipmentSlotLogic::SetEquipment(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EquipmentSlotEquipment) = Equipment;
}

void StatSymbolsLogic::BuildStatSymbols(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Quotient = Runtime.Divide(
		Runtime.BitmapWidth(Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsWord)), 13);
	const GameValue Index = Runtime.Divide(
		Runtime.BitmapHeight(Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsWord)), 13);
	Runtime.Field(Self, FieldId::StatSymbolsGlyphRegions) =
		Runtime.Matrix(Kind::ArrayOfShort, {IntMath::Multiply(Quotient, Index), 2});

	for (GameValue GlyphRegionIndex = 0;
		GlyphRegionIndex < Runtime.Length(Runtime.Field(Self, FieldId::StatSymbolsGlyphRegions));
		GlyphRegionIndex = IntMath::Add(GlyphRegionIndex, 1))
	{
		const GameValue GlyphRegion =
			Runtime.At(Runtime.Field(Self, FieldId::StatSymbolsGlyphRegions), GlyphRegionIndex);
		Runtime.At(GlyphRegion, 0) = int16_t(int16_t(IntMath::Multiply(
			Runtime.Remainder(GlyphRegionIndex, Quotient), LayoutRules::StatSymbolsBuildSlotSpacing)));
		const GameValue GlyphRegion2 =
			Runtime.At(Runtime.Field(Self, FieldId::StatSymbolsGlyphRegions), GlyphRegionIndex);
		Runtime.At(GlyphRegion2, 1) = int16_t(int16_t(
			IntMath::Multiply(Runtime.Divide(GlyphRegionIndex, Quotient), LayoutRules::StatSymbolsBuildSlotSpacing)));
	}
}

void StatSymbolsLogic::DrawStatSymbol(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue SymbolCode)
{
	Frame Scope(Runtime, Kind::StatSymbols, __FUNCTION__);

	const GameValue SpriteIndex = SymbolCode;
	const GameValue DrawY = Y;
	const GameValue DrawX = X;
	const GameValue DrawingSurface = Context;
	const GameValue StatSymbols = Runtime.Static(Kind::StatSymbols, Shared::StatSymbolsInstance);
	const GameValue Word = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsWord);
	const GameValue GlyphRegion =
		Runtime.At(Runtime.At(Runtime.Field(StatSymbols, FieldId::StatSymbolsGlyphRegions), DrawX), 0);
	Behavior::DrawingContextDrawRegion(Runtime,
		DrawingSurface,
		Word,
		GlyphRegion,
		Runtime.At(Runtime.At(Runtime.Field(StatSymbols, FieldId::StatSymbolsGlyphRegions), DrawX), 1),
		LayoutRules::StatSymbolsDrawStatSymbolDrawRegionWidth,
		LayoutRules::StatSymbolsDrawStatSymbolDrawRegionHeight,
		0,
		DrawY,
		SpriteIndex,
		0);
}

void StatSymbolsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StatSymbols, __FUNCTION__);

	const GameValue StatSymbols = Runtime.New(Kind::StatSymbols);
	StatSymbolsLogic::BuildStatSymbols(Runtime, StatSymbols);
	Runtime.Static(Kind::StatSymbols, Shared::StatSymbolsInstance) = StatSymbols;
}

void ProgressDataLogic::AdvanceChapter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DifficultyStages = Runtime.Field(Self, FieldId::ProgressDataDifficultyStages);
	const GameValue NextStage = IntMath::Add(Runtime.At(DifficultyStages, SaveGameLogic::GetDifficulty(Runtime)), 1);
	const GameValue DifficultyStages2 = Runtime.Field(Self, FieldId::ProgressDataDifficultyStages);
	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	Runtime.At(DifficultyStages2, Difficulty) = int8_t(NextStage);
}

void ProgressDataLogic::BuildProgressData(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ProgressDataChapters) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::ProgressDataChapters);
	Runtime.Field(Self, FieldId::ProgressDataDifficultyStages) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::ProgressDataDifficultyStages);
	Runtime.Field(Self, FieldId::ProgressDataStageValues) = Runtime.Matrix(
		Kind::ArrayOfByte, {3, Runtime.Length(Runtime.Static(Kind::StageName, Shared::StageNameStageLabels))});
	Runtime.Field(Self, FieldId::ProgressDataCompletionFlags) = Runtime.Matrix(Kind::ArrayOfBool, {3, 13});
}

GameValue ProgressDataLogic::Chapter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Chapters = Runtime.Field(Self, FieldId::ProgressDataChapters);
	return Runtime.At(Chapters, SaveGameLogic::GetDifficulty(Runtime));
}

GameValue ProgressDataLogic::DifficultyProgress(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DifficultyStages = Runtime.Field(Self, FieldId::ProgressDataDifficultyStages);
	return Runtime.At(DifficultyStages, SaveGameLogic::GetDifficulty(Runtime));
}

void ProgressDataLogic::ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue Chapters = Runtime.Field(Self, FieldId::ProgressDataChapters);
		Runtime.At(Chapters, Index) = int8_t(Runtime.ReadByte(DataInputStream));
		const GameValue DifficultyStages = Runtime.Field(Self, FieldId::ProgressDataDifficultyStages);
		Runtime.At(DifficultyStages, Index) = int8_t(Runtime.ReadByte(DataInputStream));

		for (GameValue ChapterIndex = 0;
			ChapterIndex < Runtime.Length(Runtime.Static(Kind::StageName, Shared::StageNameStageLabels));
			ChapterIndex = IntMath::Add(ChapterIndex, 1))
		{
			const GameValue StageValue = Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageValues), Index);
			Runtime.At(StageValue, ChapterIndex) = int8_t(Runtime.ReadByte(DataInputStream));
		}

		for (GameValue CompletionFlagIndex = 0;
			CompletionFlagIndex < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataCompletionFlags));
			CompletionFlagIndex = IntMath::Add(CompletionFlagIndex, 1))
		{
			const GameValue CompletionFlag =
				Runtime.At(Runtime.Field(Self, FieldId::ProgressDataCompletionFlags), Index);
			Runtime.At(CompletionFlag, CompletionFlagIndex) = int8_t(Runtime.ReadBoolean(DataInputStream));
		}
	}
}

void ProgressDataLogic::RecordCompletion(Engine& Runtime, GameValue Self, GameValue Index, GameValue StageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StageValues = Runtime.Field(Self, FieldId::ProgressDataStageValues);
	const GameValue CompletionByDifficulty = Runtime.At(StageValues, SaveGameLogic::GetDifficulty(Runtime));
	const GameValue StageValues2 = Runtime.Field(Self, FieldId::ProgressDataStageValues);
	const GameValue DifficultyEntry =
		Runtime.At(Runtime.At(StageValues2, SaveGameLogic::GetDifficulty(Runtime)), Index);
	Runtime.At(CompletionByDifficulty, Index) =
		int8_t(std::max<GameValue>(DifficultyEntry, IntMath::Add(StageIndex, 1)));
}

void ProgressDataLogic::SetChapter(Engine& Runtime, GameValue Self, GameValue ChapterIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Chapters = Runtime.Field(Self, FieldId::ProgressDataChapters);
	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	Runtime.At(Chapters, Difficulty) = int8_t(ChapterIndex);
}

GameValue ProgressDataLogic::StageProgress(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StageValues = Runtime.Field(Self, FieldId::ProgressDataStageValues);
	return Runtime.At(Runtime.At(StageValues, SaveGameLogic::GetDifficulty(Runtime)), Index);
}

void ProgressDataLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		Runtime.WriteByte(DataOutputStream, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataChapters), Index));
		Runtime.WriteByte(
			DataOutputStream, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataDifficultyStages), Index));

		for (GameValue ChapterIndex = 0;
			ChapterIndex < Runtime.Length(Runtime.Static(Kind::StageName, Shared::StageNameStageLabels));
			ChapterIndex = IntMath::Add(ChapterIndex, 1))
		{
			Runtime.WriteByte(DataOutputStream,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageValues), Index), ChapterIndex));
		}

		for (GameValue CompletionFlagIndex = 0;
			CompletionFlagIndex < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataCompletionFlags));
			CompletionFlagIndex = IntMath::Add(CompletionFlagIndex, 1))
		{
			Runtime.WriteBoolean(DataOutputStream,
				Runtime.At(
					Runtime.At(Runtime.Field(Self, FieldId::ProgressDataCompletionFlags), Index), CompletionFlagIndex));
		}
	}
}

void HeroSkillLogic::AssignSkillDefinition(Engine& Runtime, GameValue Self, GameValue SkillIndex, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroSkillSkillIndex) = SkillIndex;
	Runtime.Field(Self, FieldId::HeroSkillLevel) = 0;
}

GameValue HeroSkillLogic::Description(Engine& Runtime, GameValue Skill)
{
	Frame Scope(Runtime, Skill, __FUNCTION__);
	const GameValue DefinitionIndex = Runtime.Field(Skill, FieldId::HeroSkillSkillIndex);

	if (DefinitionIndex < 0)
	{
		return Runtime.Intern(L"");
	}

	const GameValue Definition =
		Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions), DefinitionIndex);
	const Wide Pattern = Runtime.ToString(Runtime.Field(Definition, FieldId::SkillDefinitionDescription));
	const GameValue Effective = HeroSkillLogic::EffectiveLevel(Runtime, Skill);
	const GameValue FirstLevel = std::max<GameValue>(1, Effective);
	const GameValue LastLevel = Effective > 0 && Effective < 23 ? Effective + 1 : FirstLevel;
	Wide Description;

	for (GameValue Rank = FirstLevel; Rank <= LastLevel; ++Rank)
	{
		if (Rank != FirstLevel)
		{
			Description += GameText::EmptyField;
		}

		for (size_t Offset = 0; Offset < Pattern.size(); ++Offset)
		{
			const wchar_t Symbol = Pattern[Offset];

			if (Symbol == L'|' && Offset + 1 < Pattern.size() &&
				(Pattern[Offset + 1] == L'0' || Pattern[Offset + 1] == L'1'))
			{
				const int Channel = Pattern[++Offset] - L'0';
				Description += std::to_wstring(HeroSkillLogic::LookupGrowth(Runtime, Skill, Channel, Rank));
			}
			else
			{
				Description += Symbol;
			}
		}
	}

	return Runtime.String(Description);
}

GameValue HeroSkillLogic::DrawDescription(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemBackground),
		0,
		0,
		LayoutRules::HeroSkillDrawDescriptionDrawRegionWidth,
		LayoutRules::HeroSkillDrawDescriptionDrawRegionHeight,
		0,
		OriginX,
		OriginY,
		20);
	const GameValue SkillIcons = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsSkillIcons);
	const GameValue Product = IntMath::Multiply(
		Runtime.Field(Self, FieldId::HeroSkillSkillIndex), LayoutRules::HeroSkillDrawDescriptionSlotSpacing);
	const GameValue Level2 = Runtime.Field(Self, FieldId::HeroSkillLevel) <= 0 ? 20 : 0;
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		SkillIcons,
		Product,
		Level2,
		LayoutRules::HeroSkillDrawDescriptionDrawRegionWidth,
		LayoutRules::HeroSkillDrawDescriptionDrawRegionHeight,
		0,
		OriginX,
		OriginY,
		0);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, HeroSkillLogic::Name(Runtime, Self));

	GameValue Text2 = 0;

	if (Runtime.Field(Self, FieldId::HeroSkillLevel) > 0)
	{
		const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

		const GameValue Builder2 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::LevelInfix));
		const GameValue Builder3 = Runtime.AppendNumber(Builder2, Runtime.Field(Self, FieldId::HeroSkillLevel));
		const GameValue Builder4 = Runtime.AppendNumber(
			Runtime.AppendText(Builder3, Runtime.Intern(GameText::FractionDivider)), CombatRules::LearnedSkillCap);

		GameValue Text = 0;

		if (HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)) > 0)
		{
			const GameValue TextBuilder3 = Runtime.New(Kind::StringBuffer);

			const GameValue Builder5 = Runtime.AppendText(TextBuilder3, Runtime.Intern(GameText::PlusSign));
			Text = Runtime.FinishText(Runtime.AppendNumber(
				Builder5, HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime))));
		}
		else
		{
			Text = Runtime.Intern(L"");
		}

		Text2 = Runtime.FinishText(Runtime.AppendText(Builder4, Text));
	}
	else
	{
		Text2 = Runtime.Intern(GameText::HeroSkillDrawContent2Line1);
	}

	const GameValue Text3 = Runtime.FinishText(Runtime.AppendText(Builder, Text2));
	const GameValue DescriptionLeft = IntMath::Add(OriginX, LayoutRules::HeroSkillDrawDescriptionOriginXOffset);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text3,
		DescriptionLeft,
		IntMath::Add(OriginY, LayoutRules::HeroSkillDrawDescriptionOriginYOffset),
		6,
		Palette::Copper,
		Palette::Parchment);
	GameValue Index = IntMath::Add(OriginY, LayoutRules::HeroSkillDrawDescriptionOriginYOffsetStep2);
	DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);
	const GameValue SkillDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	const GameValue EffectText =
		Runtime.Field(Runtime.At(SkillDefinitions, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
			FieldId::SkillDefinitionEffectText);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		EffectText,
		IntMath::Add(OriginX, LayoutRules::HeroSkillDrawDescriptionOriginXOffsetStep2),
		Index,
		20);
	const GameValue Level = HeroStatsLogic::Level(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (Level >= HeroSkillLogic::RequiredLevel(Runtime, Self))
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
	}

	const GameValue TextBuilder4 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder6 = Runtime.AppendText(TextBuilder4, Runtime.Intern(GameText::HeroSkillDrawContent3Line1));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.FinishText(Runtime.AppendNumber(Builder6, HeroSkillLogic::RequiredLevel(Runtime, Self))),
		OriginX,
		Index,
		20);
	const GameValue SkillDefinitions2 = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	const GameValue Prerequisite =
		Runtime.Field(Runtime.At(SkillDefinitions2, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
			FieldId::SkillDefinitionPrerequisite);
	const GameValue RequiredSkill = Prerequisite;

	if (Prerequisite >= 0)
	{
		Index = IntMath::Add(Index, 22);
		const GameValue SkillDefinitions3 = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
		const GameValue PrerequisiteLevel =
			Runtime.Field(Runtime.At(SkillDefinitions3, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
				FieldId::SkillDefinitionPrerequisiteLevel);
		const GameValue SkillValues = Runtime.Static(Kind::HeroSkill, Shared::HeroSkillSkillValues);

		if (Runtime.Field(SaveGameLogic::ReadSlotSkill(Runtime,
							  IntMath::Subtract(RequiredSkill,
								  Runtime.At(SkillValues,
									  HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime))))),
				FieldId::HeroSkillLevel) >= PrerequisiteLevel)
		{
			DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);
		}
		else
		{
			DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
		}

		const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

		const GameValue Builder2 =
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::HeroSkillDrawContent3Line2));
		const GameValue Builder3 = Runtime.AppendText(Builder2,
			Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions), RequiredSkill),
				FieldId::SkillDefinitionName));
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.FinishText(Runtime.AppendNumber(
				Runtime.AppendText(Builder3, Runtime.Intern(GameText::LevelPrefix)), PrerequisiteLevel)),
			OriginX,
			Index,
			20);
	}

	return IntMath::Add(Index, 22);
}

void HeroSkillLogic::DrawSkillIcon(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsItemBackground),
		0,
		0,
		LayoutRules::HeroSkillDrawSkillIconDrawRegionWidth,
		LayoutRules::HeroSkillDrawSkillIconDrawRegionHeight,
		0,
		X,
		Y,
		20);

	if (Runtime.Field(Self, FieldId::HeroSkillSkillIndex) < 0)
	{
		return;
	}

	const GameValue SkillIcons = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsSkillIcons);
	const GameValue Product = IntMath::Multiply(
		Runtime.Field(Self, FieldId::HeroSkillSkillIndex), LayoutRules::HeroSkillDrawSkillIconSlotSpacing);
	const GameValue Level = Runtime.Field(Self, FieldId::HeroSkillLevel) <= 0 ? 20 : 0;
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		SkillIcons,
		Product,
		Level,
		LayoutRules::HeroSkillDrawSkillIconDrawRegionWidth,
		LayoutRules::HeroSkillDrawSkillIconDrawRegionHeight,
		0,
		X,
		Y,
		0);
}

void HeroSkillLogic::DrawSkillLevel(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, HeroSkillLogic::Name(Runtime, Self));

	GameValue Text2 = 0;

	if (Runtime.Field(Self, FieldId::HeroSkillLevel) > 0)
	{
		const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

		const GameValue Builder2 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::LevelInfix));
		const GameValue Builder3 = Runtime.AppendNumber(Builder2, Runtime.Field(Self, FieldId::HeroSkillLevel));
		const GameValue Builder4 = Runtime.AppendNumber(
			Runtime.AppendText(Builder3, Runtime.Intern(GameText::FractionDivider)), CombatRules::LearnedSkillCap);

		GameValue Text = 0;

		if (HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)) > 0)
		{
			const GameValue TextBuilder3 = Runtime.New(Kind::StringBuffer);

			const GameValue Builder5 = Runtime.AppendText(TextBuilder3, Runtime.Intern(GameText::PlusSign));
			Text = Runtime.FinishText(Runtime.AppendNumber(
				Builder5, HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime))));
		}
		else
		{
			Text = Runtime.Intern(L"");
		}

		Text2 = Runtime.FinishText(Runtime.AppendText(Builder4, Text));
	}
	else
	{
		Text2 = Runtime.Intern(GameText::HeroSkillDrawContent2Line1);
	}

	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.FinishText(Runtime.AppendText(Builder, Text2)),
		X,
		Y,
		6,
		Palette::Copper,
		Palette::Parchment);
}

void HeroSkillLogic::DrawSkillRequirements(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);
	const GameValue SkillDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	const GameValue EffectText =
		Runtime.Field(Runtime.At(SkillDefinitions, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
			FieldId::SkillDefinitionEffectText);
	DrawingContextLogic::DrawString(
		Runtime, Context, EffectText, IntMath::Add(X, LayoutRules::HeroSkillDrawSkillRequirementsXOffset), Y, 6);
	const GameValue Level = HeroStatsLogic::Level(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (Level >= HeroSkillLogic::RequiredLevel(Runtime, Self))
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
	}

	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::HeroSkillDrawContent3Line1));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.FinishText(Runtime.AppendNumber(Builder, HeroSkillLogic::RequiredLevel(Runtime, Self))),
		X,
		Y,
		6);
	const GameValue SkillDefinitions2 = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	const GameValue Prerequisite =
		Runtime.Field(Runtime.At(SkillDefinitions2, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
			FieldId::SkillDefinitionPrerequisite);
	const GameValue RequiredSkill = Prerequisite;

	if (Prerequisite < 0)
	{
		return;
	}

	const GameValue SkillDefinitions3 = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	const GameValue PrerequisiteLevel =
		Runtime.Field(Runtime.At(SkillDefinitions3, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
			FieldId::SkillDefinitionPrerequisiteLevel);
	const GameValue SkillValues = Runtime.Static(Kind::HeroSkill, Shared::HeroSkillSkillValues);

	if (Runtime.Field(
			SaveGameLogic::ReadSlotSkill(Runtime,
				IntMath::Subtract(RequiredSkill,
					Runtime.At(SkillValues, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime))))),
			FieldId::HeroSkillLevel) >= PrerequisiteLevel)
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, Palette::WarningRed);
	}

	const GameValue TextBuilder2 = Runtime.New(Kind::StringBuffer);

	const GameValue Builder2 = Runtime.AppendText(TextBuilder2, Runtime.Intern(GameText::HeroSkillDrawContent3Line2));
	const GameValue Builder3 = Runtime.AppendText(Builder2,
		Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions), RequiredSkill),
			FieldId::SkillDefinitionName));
	const GameValue Text = Runtime.FinishText(
		Runtime.AppendNumber(Runtime.AppendText(Builder3, Runtime.Intern(GameText::LevelPrefix)), PrerequisiteLevel));
	DrawingContextLogic::DrawString(
		Runtime, Context, Text, X, IntMath::Add(Y, LayoutRules::HeroSkillDrawSkillRequirementsYOffset), 6);
}

GameValue HeroSkillLogic::EffectiveLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroSkillLevel) == 0)
	{
		return 0;
	}

	const GameValue Level = Runtime.Field(Self, FieldId::HeroSkillLevel);
	return IntMath::Add(Level, HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)));
}

GameValue HeroSkillLogic::GetLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroSkillLevel);
}

GameValue HeroSkillLogic::GetSkillIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroSkillSkillIndex);
}

bool HeroSkillLogic::HasCostFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	return Runtime.Field(Runtime.At(SkillDefinitions, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
		FieldId::SkillDefinitionCostFlag);
}

bool HeroSkillLogic::HasShortcutFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	return Runtime.Field(Runtime.At(SkillDefinitions, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
		FieldId::SkillDefinitionShortcutFlag);
}

void HeroSkillLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroSkill, __FUNCTION__);

	const GameValue GrowthTable = Runtime.Array(Kind::ArrayOfObject, 30);
	Runtime.FillRows(GrowthTable, 0, Kind::ArrayOfByte, GameTables::HeroSkillGrowthTable);
	Runtime.Static(Kind::HeroSkill, Shared::HeroSkillGrowthTable) = GrowthTable;
	const GameValue SkillNames = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(SkillNames,
		0,
		{Runtime.Intern(GameText::HeroSkillInitializeLine1),
			Runtime.Intern(GameText::HeroSkillInitializeLine2),
			Runtime.Intern(GameText::HeroSkillInitializeLine3)});
	Runtime.Static(Kind::HeroSkill, Shared::HeroSkillSkillNames) = SkillNames;
	const GameValue HeroSkill = Runtime.New(Kind::HeroSkill);
	HeroSkillLogic::AssignSkillDefinition(Runtime, HeroSkill, -1, 0);
	Runtime.Static(Kind::HeroSkill, Shared::EmptyHeroSkill) = HeroSkill;
	Runtime.Static(Kind::HeroSkill, Shared::HeroSkillSkillValues) =
		Runtime.CopyRow(Kind::ArrayOfInt, GameTables::SkillClassOffsets);
}

GameValue HeroSkillLogic::LookupGrowth(Engine& Runtime, GameValue Self, GameValue EffectColumn, GameValue SkillLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillGrowths = Runtime.Static(Kind::GameData, Shared::GameDataSkillGrowths);
	const GameValue GrowthTable = Runtime.Static(Kind::HeroSkill, Shared::HeroSkillGrowthTable);
	const GameValue SkillIndex = Runtime.Field(Self, FieldId::HeroSkillSkillIndex);
	const GameValue Curve = Runtime.At(Runtime.At(GrowthTable, SkillIndex), EffectColumn);
	const GameValue Values = Runtime.Field(Runtime.At(SkillGrowths, Curve), FieldId::SkillGrowthValues);
	// Stacked equipment bonuses can exceed the last level present in a skill's original table.
	return Runtime.At(Values, std::min(SkillLevel, Runtime.Length(Values) - 1));
}

GameValue HeroSkillLogic::Name(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroSkillSkillIndex) >= 0)
	{
		const GameValue SkillDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
		return Runtime.Field(Runtime.At(SkillDefinitions, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
			FieldId::SkillDefinitionName);
	}

	return Runtime.Intern(L"");
}

GameValue HeroSkillLogic::Prerequisite(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	return Runtime.Field(Runtime.At(SkillDefinitions, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
		FieldId::SkillDefinitionPrerequisite);
}

GameValue HeroSkillLogic::PrerequisiteLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	return Runtime.Field(Runtime.At(SkillDefinitions, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
		FieldId::SkillDefinitionPrerequisiteLevel);
}

void HeroSkillLogic::ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroSkillLevel) = Runtime.ReadByte(DataInputStream);
}

GameValue HeroSkillLogic::RequiredLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions);
	return Runtime.Field(Runtime.At(SkillDefinitions, Runtime.Field(Self, FieldId::HeroSkillSkillIndex)),
		FieldId::SkillDefinitionRequiredLevel);
}

GameValue HeroSkillLogic::ScaledSkillValue(Engine& Runtime, GameValue Skill)
{
	Frame Scope(Runtime, Skill, __FUNCTION__);
	const GameValue Index = Runtime.Field(Skill, FieldId::HeroSkillSkillIndex);
	const GameValue Definition = Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataSkillDefinitions), Index);
	const GameValue FlatCost = Runtime.Field(Definition, FieldId::SkillDefinitionBaseValue);
	const GameValue PerRank = std::max<GameValue>(0, Runtime.Field(Definition, FieldId::SkillDefinitionGrowth));
	const GameValue Rank = Runtime.Field(Skill, FieldId::HeroSkillLevel);
	return (FlatCost + PerRank * Rank) * CombatUnits::BasisPoints;
}

void HeroSkillLogic::SetLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroSkillLevel) = 1;
}

void HeroSkillLogic::Upgrade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroSkillLevel) = IntMath::Add(Runtime.Field(Self, FieldId::HeroSkillLevel), 1);
}

GameValue HeroSkillLogic::ValueAtLevel(Engine& Runtime, GameValue Self, GameValue ParameterIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroSkillLogic::LookupGrowth(Runtime, Self, ParameterIndex, HeroSkillLogic::EffectiveLevel(Runtime, Self));
}

void HeroSkillLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::HeroSkillLevel));
}

void WarehouseDataLogic::BuildWarehouseData(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WarehouseDataRecordIndex) = 0;
}

void WarehouseDataLogic::ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::WarehouseDataRecordIndex) = Runtime.ReadByte(DataInputStream);
}

GameValue WarehouseDataLogic::ToString(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::WarehouseDataToStringLine1));
	return Runtime.FinishText(Runtime.AppendNumber(Builder, Runtime.Field(Self, FieldId::WarehouseDataRecordIndex)));
}

void WarehouseDataLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::WarehouseDataRecordIndex));
}

void BagTabLogic::BuildBagTab(
	Engine& Runtime, GameValue Self, GameValue BagPage, GameValue TabIndex, GameValue TabStyle)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::BagTabPage) = BagPage;
	WidgetLogic::MoveTo(Runtime, Self, TabIndex, 0);
}

void BagTabLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Page = Runtime.Field(Self, FieldId::BagTabPage);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	BagPageLogic::Draw(Runtime, Page, Context, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
}

GameValue BagTabLogic::Page(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BagTabPage);
}
