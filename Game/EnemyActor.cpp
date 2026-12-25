#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void EnemyActorLogic::AddFlameSprite(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EnemyActorRank) != 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::EnemyActorRank) = 1;

	if (Runtime.Field(Self, FieldId::EnemyActorFlameSprite) == 0)
	{
		const GameValue EnemyLayer = CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue FlameSprite = Runtime.New(Kind::FlameSprite);
		FlameSpriteLogic::SpawnFlameSprite(Runtime, FlameSprite, Self, 2);
		Runtime.Field(Self, FieldId::EnemyActorFlameSprite) = FlameSprite;
		Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, FlameSprite);
	}

	CombatantLogic::RestoreHealth(Runtime, Self);
}

GameValue EnemyActorLogic::AttackOffsetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0)
	{
		const GameValue AttackOffsets = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorAttackOffsets);
		return Runtime.At(Runtime.At(Runtime.At(AttackOffsets, EnemyActorLogic::DefinitionIndex(Runtime, Self)), 0), 0);
	}

	const GameValue AttackOffsets2 = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorAttackOffsets);
	return IntMath::Subtract(
		0, Runtime.At(Runtime.At(Runtime.At(AttackOffsets2, EnemyActorLogic::DefinitionIndex(Runtime, Self)), 0), 0));
}

GameValue EnemyActorLogic::AttackOffsetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AttackOffsets = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorAttackOffsets);
	return Runtime.At(Runtime.At(Runtime.At(AttackOffsets, EnemyActorLogic::DefinitionIndex(Runtime, Self)), 0), 1);
}

GameValue EnemyActorLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorAttackPower);
}

GameValue EnemyActorLogic::BaseResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorResistance);
}

GameValue EnemyActorLogic::BuildFirstPath(
	Engine& Runtime, GameValue StartValue, GameValue EndValue, GameValue StartIndex, GameValue PathLength)
{
	Frame Scope(Runtime, Kind::EnemyActor, __FUNCTION__);

	const GameValue GrowthByLevel =
		Runtime.Array(Kind::ArrayOfLong, IntMath::Add(IntMath::Subtract(PathLength, StartIndex), 1));
	GameValue PathValue = StartValue;

	for (GameValue LevelIndex = 0; LevelIndex <= PathLength; LevelIndex = IntMath::Add(LevelIndex, 1))
	{
		if (LevelIndex < 60)
		{
			const GameValue ScaledTicks = LongMath::Multiply(EndValue, LevelIndex);
			PathValue = LongMath::Add(PathValue,
				Runtime.Divide(ScaledTicks,
					Runtime.At(Runtime.Static(Kind::EnemyActor, Shared::EnemyActorPathDurations), 0),
					true));
		}
		else
		{
			if (LevelIndex > 60 && LevelIndex < 120)
			{
				const GameValue ScaledTicks = LongMath::Multiply(EndValue, LevelIndex);
				PathValue = LongMath::Add(PathValue,
					Runtime.Divide(ScaledTicks,
						Runtime.At(Runtime.Static(Kind::EnemyActor, Shared::EnemyActorPathDurations), 1),
						true));
			}
			else
			{
				const GameValue ScaledTicks = LongMath::Multiply(EndValue, LevelIndex);
				PathValue = LongMath::Add(PathValue,
					Runtime.Divide(ScaledTicks,
						Runtime.At(Runtime.Static(Kind::EnemyActor, Shared::EnemyActorPathDurations), 2),
						true));
			}
		}

		if (LevelIndex >= StartIndex && LevelIndex <= PathLength)
		{
			Runtime.At(GrowthByLevel, IntMath::Subtract(LevelIndex, StartIndex)) = PathValue;
		}
	}

	return GrowthByLevel;
}

GameValue EnemyActorLogic::BuildSecondPath(
	Engine& Runtime, GameValue StartValue, GameValue EndValue, GameValue StartIndex, GameValue PathLength)
{
	Frame Scope(Runtime, Kind::EnemyActor, __FUNCTION__);

	const GameValue GrowthByLevel =
		Runtime.Array(Kind::ArrayOfLong, IntMath::Add(IntMath::Subtract(PathLength, StartIndex), 1));
	GameValue PathValue = StartValue;

	for (GameValue LevelIndex = 0; LevelIndex <= PathLength; LevelIndex = IntMath::Add(LevelIndex, 1))
	{
		PathValue = LongMath::Add(
			PathValue, Runtime.Divide(LongMath::Multiply(EndValue, LevelIndex), CombatRules::SecondPathDivisor, true));

		if ((LevelIndex >= StartIndex) && (LevelIndex <= PathLength))
		{
			Runtime.At(GrowthByLevel, IntMath::Subtract(LevelIndex, StartIndex)) = PathValue;
		}
	}

	return GrowthByLevel;
}

GameValue EnemyActorLogic::BuildThirdPath(
	Engine& Runtime, GameValue StartValue, GameValue EndValue, GameValue StartIndex, GameValue PathLength)
{
	Frame Scope(Runtime, Kind::EnemyActor, __FUNCTION__);

	const GameValue GrowthByLevel =
		Runtime.Array(Kind::ArrayOfLong, IntMath::Add(IntMath::Subtract(PathLength, StartIndex), 1));
	GameValue PathValue = StartValue;

	for (GameValue LevelIndex = 0; LevelIndex <= PathLength; LevelIndex = IntMath::Add(LevelIndex, 1))
	{
		PathValue = LongMath::Add(
			PathValue, Runtime.Divide(LongMath::Multiply(EndValue, LevelIndex), CombatRules::ThirdPathDivisor, true));

		if ((LevelIndex >= StartIndex) && (LevelIndex <= PathLength))
		{
			Runtime.At(GrowthByLevel, IntMath::Subtract(LevelIndex, StartIndex)) = PathValue;
		}
	}

	return GrowthByLevel;
}

GameValue EnemyActorLogic::CalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Damage = CombatantLogic::CalculateDamage(Runtime, Self, Hit);

	if ((Runtime.Field(Hit, FieldId::HitTestDamageRoll) > 0) && (EnemyActorLogic::EnemyType(Runtime, Self) == 0))
	{
		Damage = GameRandomLogic::ScaleLong(Runtime,
			IntMath::Add(CombatUnits::BasisPoints, Runtime.Field(Hit, FieldId::HitTestDamageRoll)),
			CombatUnits::BasisPoints,
			Damage);
	}

	if ((Runtime.Field(Hit, FieldId::HitTestDamageModifier) > 0) && (EnemyActorLogic::EnemyType(Runtime, Self) == 1))
	{
		Damage = GameRandomLogic::ScaleLong(Runtime,
			IntMath::Add(CombatUnits::BasisPoints, Runtime.Field(Hit, FieldId::HitTestDamageModifier)),
			CombatUnits::BasisPoints,
			Damage);
	}

	return GameRandomLogic::ScaleLong(Runtime,
		GameRandomLogic::NextInRange(Runtime, CombatRules::EnemyDamagePercentMin, CombatRules::EnemyDamagePercentMax),
		100,
		Damage);
}

bool EnemyActorLogic::CanBeHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanBeHit(Runtime, Self) == 0)
	{
		return false;
	}

	if (Behavior::BattleSpriteIsDrawEnabled(Runtime, Self) == 0)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::EnemyActorUpdatePhase) == -2)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::EnemyActorStageFlag) != 0;
}

bool EnemyActorLogic::CanBeKnockedBack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EnemyActorRank) == 0)
	{
		return true;
	}

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 0)
	{
		return true;
	}

	return AnimatedSpriteLogic::GetAction(Runtime, Self) == 1;
}

bool EnemyActorLogic::CanMove(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanMove(Runtime, Self) == 0)
	{
		return false;
	}

	return CombatantLogic::GetFreezeTicks(Runtime, Self) <= 0;
}

void EnemyActorLogic::ChooseDirection(Engine& Runtime, GameValue Self, GameValue MovementPhase)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EnemyActorUpdatePhase) = MovementPhase;

	switch (int(MovementPhase))
	{
		case 0:
		{
			const GameValue DirectionChoices = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
			const GameValue RankEntry =
				Runtime.At(Runtime.At(DirectionChoices, Runtime.Field(Self, FieldId::EnemyActorRank)), 0);
			const GameValue DirectionChoices2 = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
			Runtime.Field(Self, FieldId::EnemyActorDirection) = GameRandomLogic::NextInRange(Runtime,
				RankEntry,
				Runtime.At(Runtime.At(DirectionChoices2, Runtime.Field(Self, FieldId::EnemyActorRank)), 1));
			return;
		}
		case 1:
		{
			if (GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) < CombatRules::RandomDirectionChance)
			{
				const GameValue DirectionParameter = EnemyActorLogic::DirectionParameter(Runtime, Self, 0);
				const GameValue HorizontalRange = GameRandomLogic::NextInRange(
					Runtime, DirectionParameter, EnemyActorLogic::DirectionParameter(Runtime, Self, 1));
				const GameValue DirectionParameter2 = EnemyActorLogic::DirectionParameter(Runtime, Self, 2);
				const GameValue RandomOffset = GameRandomLogic::NextInRange(
					Runtime, DirectionParameter2, EnemyActorLogic::DirectionParameter(Runtime, Self, 3));
				GameValue ScreenX = Behavior::WidgetScreenX(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
				GameValue ScreenY = Behavior::WidgetScreenY(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));

				if (Behavior::WidgetScreenX(Runtime, Self) == ScreenX &&
					Behavior::WidgetScreenY(Runtime, Self) == ScreenY)
				{
					ScreenX = IntMath::Add(ScreenX,
						GameRandomLogic::NextInRange(Runtime, IntMath::Subtract(0, HorizontalRange), HorizontalRange));
					ScreenY = IntMath::Add(ScreenY,
						GameRandomLogic::NextInRange(Runtime, IntMath::Subtract(0, RandomOffset), RandomOffset));
				}
				else
				{
					if (Behavior::WidgetScreenX(Runtime, Self) != ScreenX)
					{
						if (Behavior::WidgetScreenX(Runtime, Self) > ScreenX)
						{
							ScreenX = IntMath::Subtract(ScreenX, GameRandomLogic::NextBelow(Runtime, HorizontalRange));
						}
						else
						{
							ScreenX = IntMath::Add(ScreenX, GameRandomLogic::NextBelow(Runtime, HorizontalRange));
						}
					}

					if (Behavior::WidgetScreenY(Runtime, Self) != ScreenY)
					{
						if (Behavior::WidgetScreenY(Runtime, Self) > ScreenY)
						{
							ScreenY = IntMath::Subtract(ScreenY, GameRandomLogic::NextBelow(Runtime, RandomOffset));
						}
						else
						{
							ScreenY = IntMath::Add(ScreenY, GameRandomLogic::NextBelow(Runtime, RandomOffset));
						}
					}
				}

				EnemyActorLogic::SetTargetPosition(Runtime, Self, ScreenX, ScreenY);
			}
			else
			{
				const GameValue DestinationX = GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyActorChooseDirectionMinimum,
					IntMath::Subtract(WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
						AttackRules::EnemyActorChooseDirectionWidthInset));
				const GameValue RandomOffset = GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyActorChooseDirectionMinimum,
					IntMath::Subtract(WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
						AttackRules::EnemyActorChooseDirectionHeightInset));
				EnemyActorLogic::SetTargetPosition(Runtime, Self, DestinationX, RandomOffset);
			}

			const GameValue DirectionChoices = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
			const GameValue RankEntry =
				Runtime.At(Runtime.At(DirectionChoices, Runtime.Field(Self, FieldId::EnemyActorRank)), 0);
			const GameValue DirectionChoices2 = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
			Runtime.Field(Self, FieldId::EnemyActorDirection) = GameRandomLogic::NextInRange(Runtime,
				RankEntry,
				Runtime.At(Runtime.At(DirectionChoices2, Runtime.Field(Self, FieldId::EnemyActorRank)), 1));
			return;
		}
		case 2:
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(
				Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));

			if (Behavior::WidgetScreenX(Runtime, Self) > ScreenX)
			{
				BattleSpriteLogic::FaceDirection(Runtime, Self, 2);
			}
			else
			{
				BattleSpriteLogic::FaceDirection(Runtime, Self, 0);
			}

			Behavior::CombatantStartAttack(Runtime, Self);
			const GameValue DirectionChoices = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
			const GameValue RankEntry =
				Runtime.At(Runtime.At(DirectionChoices, Runtime.Field(Self, FieldId::EnemyActorRank)), 0);
			const GameValue DirectionChoices2 = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
			Runtime.Field(Self, FieldId::EnemyActorDirection) = GameRandomLogic::NextInRange(Runtime,
				RankEntry,
				Runtime.At(Runtime.At(DirectionChoices2, Runtime.Field(Self, FieldId::EnemyActorRank)), 1));
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyActorLogic::ChooseNextAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FirstActionRoll = GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent);
	const GameValue ScreenX =
		Behavior::WidgetScreenX(Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
	const GameValue ScreenY =
		Behavior::WidgetScreenY(Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
	const GameValue MathAbs = Runtime.AbsoluteInt(IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Self), ScreenX));

	GameValue WithinAttackLane = 0;

	if (MathAbs <= EnemyActorLogic::DirectionParameter(Runtime, Self, 4))
	{
		WithinAttackLane = Runtime.AbsoluteInt(IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Self), ScreenY)) <=
			EnemyActorLogic::DirectionParameter(Runtime, Self, 5);
	}
	else
	{
		WithinAttackLane = 0;
	}

	const GameValue ActionChances = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorActionChances);

	if (FirstActionRoll >= Runtime.At(ActionChances, Runtime.Field(Self, FieldId::EnemyActorRank)))
	{
		const GameValue SecondActionRoll = GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent);
		const GameValue DirectionChances = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChances);

		if (SecondActionRoll < Runtime.At(DirectionChances, Runtime.Field(Self, FieldId::EnemyActorRank)))
		{
			EnemyActorLogic::ChooseDirection(Runtime, Self, 1);
			return;
		}

		EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
		return;
	}

	if (WithinAttackLane != 0)
	{
		EnemyActorLogic::ChooseDirection(Runtime, Self, 2);
		return;
	}

	const GameValue ThirdActionRoll = GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent);
	const GameValue DirectionChances2 = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChances);

	if (ThirdActionRoll < Runtime.At(DirectionChances2, Runtime.Field(Self, FieldId::EnemyActorRank)))
	{
		EnemyActorLogic::ChooseDirection(Runtime, Self, 1);
		return;
	}

	EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
}

GameValue EnemyActorLogic::DefinitionIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Encounters = Runtime.Static(Kind::GameData, Shared::GameDataEncounters);
	return Runtime.Field(Runtime.At(Encounters, Runtime.Field(Self, FieldId::EnemyActorEncounterIndex)),
		FieldId::EncounterDefinitionEnemyIndex);
}

void EnemyActorLogic::Despawn(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
	const GameValue MonsterSpawn = Runtime.New(Kind::MonsterSpawn);
	MonsterSpawnLogic::SpawnMonsterSpawn(Runtime, MonsterSpawn, Self);
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup, MonsterSpawn);
	WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
	WidgetLogic::SetVisible(Runtime, Self, 0);
}

GameValue EnemyActorLogic::DirectionParameter(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DirectionParameters = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionParameters);
	const GameValue Encounters = Runtime.Static(Kind::GameData, Shared::GameDataEncounters);
	return Runtime.At(Runtime.At(DirectionParameters,
						  Runtime.Field(Runtime.At(Encounters, Runtime.Field(Self, FieldId::EnemyActorEncounterIndex)),
							  FieldId::EncounterDefinitionDirectionIndex)),
		Index);
}

GameValue EnemyActorLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Encounters = Runtime.Static(Kind::GameData, Shared::GameDataEncounters);
	return Runtime.Field(Runtime.At(Encounters, Runtime.Field(Self, FieldId::EnemyActorEncounterIndex)),
		FieldId::EncounterDefinitionName);
}

void EnemyActorLogic::DrawAt(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TransformMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleSpriteIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	if (AnimatedSpriteLogic::GetClip(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue Clip = AnimatedSpriteLogic::GetClip(Runtime, Self);
	const GameValue Product = IntMath::Multiply(Runtime.Field(Self, FieldId::EnemyActorAnimationVariant), 5);
	const GameValue AdjustedProduct = IntMath::Add(Product, AnimatedSpriteLogic::GetAction(Runtime, Self));
	Scope.SetAnchor({Self,
		AdjustedProduct,
		TransformMode,
		X + Runtime.Field(Context, FieldId::DrawingContextOffsetX),
		Y + Runtime.Field(Context, FieldId::DrawingContextOffsetY)});
	const GameValue FrameIndex = AnimatedSpriteLogic::GetFrame(Runtime, Self);
	AnimationClipLogic::DrawFrame(Runtime, Clip, Context, AdjustedProduct, FrameIndex, X, Y, TransformMode);

	if (AdjustedProduct == Product)
	{
		Runtime.RecordPose(Self,
			{Clip,
				int(FrameIndex),
				int(Runtime.Field(Self, FieldId::AnimatedSpriteElapsedTicks)),
				int(AnimationClipLogic::HoldTicks(Runtime, Clip, AdjustedProduct, FrameIndex))});
	}
}

GameValue EnemyActorLogic::EnemyType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Enemies = Runtime.Static(Kind::GameData, Shared::GameDataEnemies);
	return Runtime.Field(
		Runtime.At(Enemies, EnemyActorLogic::DefinitionIndex(Runtime, Self)), FieldId::EnemyDefinitionEnemyType);
}

GameValue EnemyActorLogic::EvasionAgainstLevel(Engine& Runtime, GameValue Self, GameValue AttackerLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LevelDifference = IntMath::Subtract(AttackerLevel,
		std::min<GameValue>(Behavior::CombatantGetLevel(Runtime, Self), CombatRules::EnemyEvasionLevelLimit));

	if (LevelDifference < 0)
	{
		return IntMath::Subtract(
			CombatRules::EnemyBaseEvasion, IntMath::Multiply(LevelDifference, CombatRules::EnemyEvasionPerLevel));
	}

	return CombatRules::EnemyBaseEvasion;
}

GameValue EnemyActorLogic::Experience(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SaveGameLogic::ExperienceForLevel(Runtime, Behavior::CombatantGetLevel(Runtime, Self));
}

GameValue EnemyActorLogic::GetAnimationVariant(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorAnimationVariant);
}

GameValue EnemyActorLogic::GetEncounterIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorEncounterIndex);
}

GameValue EnemyActorLogic::GetPortrait(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorPortrait);
}

GameValue EnemyActorLogic::GetRank(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorRank);
}

GameValue EnemyActorLogic::HitHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Enemies = Runtime.Static(Kind::GameData, Shared::GameDataEnemies);
	return Runtime.Field(
		Runtime.At(Enemies, EnemyActorLogic::DefinitionIndex(Runtime, Self)), FieldId::EnemyDefinitionHitHeight);
}

GameValue EnemyActorLogic::HitOffsetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Enemies = Runtime.Static(Kind::GameData, Shared::GameDataEnemies);
	return Runtime.Field(
		Runtime.At(Enemies, EnemyActorLogic::DefinitionIndex(Runtime, Self)), FieldId::EnemyDefinitionHitOffsetX);
}

GameValue EnemyActorLogic::HitOffsetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Enemies = Runtime.Static(Kind::GameData, Shared::GameDataEnemies);
	return Runtime.Field(
		Runtime.At(Enemies, EnemyActorLogic::DefinitionIndex(Runtime, Self)), FieldId::EnemyDefinitionHitOffsetY);
}

void EnemyActorLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::EnemyActor, __FUNCTION__);

	const GameValue AttackOffsets = Runtime.Array(Kind::ArrayOfObject, 12);
	const GameValue AttackOffsetsRow0 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(AttackOffsetsRow0, 0) = Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyAttackOffsets0);
	Runtime.At(AttackOffsets, 0) = AttackOffsetsRow0;
	const GameValue AttackOffsetsRow1 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(AttackOffsetsRow1, 0) = Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyAttackOffsets1);
	Runtime.At(AttackOffsets, 1) = AttackOffsetsRow1;
	const GameValue AttackOffsetsRow2 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(AttackOffsetsRow2, 0) = Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyAttackOffsets2);
	Runtime.At(AttackOffsets, 2) = AttackOffsetsRow2;
	const GameValue AttackOffsetsRow3 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(AttackOffsetsRow3, 0) = Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyAttackOffsets3);
	Runtime.At(AttackOffsets, 3) = AttackOffsetsRow3;
	const GameValue AttackOffsetsRow4 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(AttackOffsetsRow4, 0) = Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyAttackOffsets4);
	Runtime.At(AttackOffsets, 4) = AttackOffsetsRow4;
	const GameValue AttackOffsetsRow5 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(AttackOffsetsRow5, 0) = Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyAttackOffsets5);
	Runtime.At(AttackOffsets, 5) = AttackOffsetsRow5;
	const GameValue AttackOffsetsRow6 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(AttackOffsetsRow6, 0) = Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyAttackOffsets6);
	Runtime.At(AttackOffsets, 6) = AttackOffsetsRow6;
	const GameValue AttackOffsetsRow7 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(AttackOffsetsRow7, 0) = Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyAttackOffsets7);
	Runtime.At(AttackOffsets, 7) = AttackOffsetsRow7;
	const GameValue AttackOffsetsRow8 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.FillRows(AttackOffsetsRow8, 0, Kind::ArrayOfInt, GameTables::EnemyAttackOffsets8);
	Runtime.At(AttackOffsets, 8) = AttackOffsetsRow8;
	const GameValue AttackOffsetsRow9 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.FillRows(AttackOffsetsRow9, 0, Kind::ArrayOfInt, GameTables::EnemyAttackOffsets9);
	Runtime.At(AttackOffsets, 9) = AttackOffsetsRow9;
	const GameValue AttackOffsetsRow10 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.FillRows(AttackOffsetsRow10, 0, Kind::ArrayOfInt, GameTables::EnemyAttackOffsets10);
	Runtime.At(AttackOffsets, 10) = AttackOffsetsRow10;
	const GameValue AttackOffsetsRow11 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.FillRows(AttackOffsetsRow11, 0, Kind::ArrayOfInt, GameTables::EnemyAttackOffsets11);
	Runtime.At(AttackOffsets, 11) = AttackOffsetsRow11;
	Runtime.Static(Kind::EnemyActor, Shared::EnemyActorAttackOffsets) = AttackOffsets;
	const GameValue DirectionParameters = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.FillRows(DirectionParameters, 0, Kind::ArrayOfShort, GameTables::EnemyActorDirectionParameters);
	Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionParameters) = DirectionParameters;
	const GameValue DirectionChoices = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.FillRows(DirectionChoices, 0, Kind::ArrayOfByte, GameTables::EnemyActorDirectionChoices);
	Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices) = DirectionChoices;
	Runtime.Static(Kind::EnemyActor, Shared::EnemyActorActionChances) =
		Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyActorActionChances);
	Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChances) =
		Runtime.CopyRow(Kind::ArrayOfInt, GameTables::EnemyActorDirectionChances);
	Runtime.Static(Kind::EnemyActor, Shared::EnemyActorPathDurations) =
		Runtime.CopyRow(Kind::ArrayOfLong, GameTables::EnemyActorPathDurations);
}

bool EnemyActorLogic::IsBossRank(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorRank) >= 2;
}

bool EnemyActorLogic::IsEarlyEncounter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorEncounterIndex) <= 17;
}

bool EnemyActorLogic::IsEliteRank(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorRank) == 1;
}

bool EnemyActorLogic::IsNormalEnemy(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorRank) == 0;
}

bool EnemyActorLogic::IsNormalOrIdle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EnemyActorRank) == 0)
	{
		return true;
	}

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 0)
	{
		return true;
	}

	return AnimatedSpriteLogic::GetAction(Runtime, Self) == 1;
}

void EnemyActorLogic::LoadEnemyStats(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EnemyActorStartingHealth) = Runtime.Divide(
		Runtime.Field(Self, FieldId::EnemyActorStartingHealth), CombatRules::ReducedEnemyStartingHealthDivisor, true);
	CombatantLogic::SetHealth(Runtime, Self, Runtime.Field(Self, FieldId::EnemyActorStartingHealth));
	Runtime.Field(Self, FieldId::EnemyActorAttackPower) = Runtime.Divide(
		Runtime.Field(Self, FieldId::EnemyActorAttackPower), CombatRules::ReducedEnemyAttackPowerDivisor, true);
}

GameValue EnemyActorLogic::MaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EnemyActorRank) == 1)
	{
		return LongMath::Multiply(Runtime.Field(Self, FieldId::EnemyActorStartingHealth), 3);
	}

	return Runtime.Field(Self, FieldId::EnemyActorStartingHealth);
}

GameValue EnemyActorLogic::MovementLimitX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Subtract(WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
		AttackRules::EnemyActorMovementLimitXWidthInset);
}

GameValue EnemyActorLogic::MovementLimitY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Subtract(WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
		AttackRules::EnemyActorMovementLimitYHeightInset);
}

GameValue EnemyActorLogic::MovementMinimumX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 12;
}

GameValue EnemyActorLogic::MovementMinimumY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 2;
}

GameValue EnemyActorLogic::NameOffsetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Enemies = Runtime.Static(Kind::GameData, Shared::GameDataEnemies);
	const GameValue NameOffsetX = Runtime.Field(
		Runtime.At(Enemies, EnemyActorLogic::DefinitionIndex(Runtime, Self)), FieldId::EnemyDefinitionNameOffsetX);

	if (AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0)
	{
		return NameOffsetX;
	}

	return IntMath::Subtract(0, NameOffsetX);
}

GameValue EnemyActorLogic::NameOffsetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Enemies = Runtime.Static(Kind::GameData, Shared::GameDataEnemies);
	return Runtime.Field(
		Runtime.At(Enemies, EnemyActorLogic::DefinitionIndex(Runtime, Self)), FieldId::EnemyDefinitionNameOffsetY);
}

void EnemyActorLogic::OnActionComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int UpdatePhase = int(Runtime.Field(Self, FieldId::EnemyActorUpdatePhase));

	if (UpdatePhase == 0 || UpdatePhase == 1 || UpdatePhase == 2)
	{
		const GameValue ActionDelay =
			Runtime.Field(Self, FieldId::EnemyActorRank) >= 2 ? Timing::BossActionDelay : Timing::NormalActionDelay;
		Runtime.Field(Self, FieldId::EnemyActorActionStep) = ActionDelay;
		EnemyActorLogic::ChooseDirection(Runtime, Self, 3);

		if (Runtime.Field(Self, FieldId::EnemyActorRank) >= 2)
		{
			const GameValue CopyEnemies =
				CombatLogic::CopyEnemies(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));

			for (GameValue Index = 0; Index < Runtime.Length(CopyEnemies); Index = IntMath::Add(Index, 1))
			{
				const GameValue Element = Runtime.At(CopyEnemies, Index);
				Runtime.Check(Element, Kind::EnemyActor);

				if (Element != Self)
				{
					Runtime.Field(Element, FieldId::EnemyActorSpawnIndex) = 0;
					CombatantLogic::SetHealth(Runtime, Element, 0);
					EnemyActorLogic::OnActionComplete(Runtime, Element);
				}
			}

			if (Runtime.Field(Self, FieldId::EnemyActorFlameSprite) != 0)
			{
				const GameValue EnemyLayer =
					CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				WidgetGroupLogic::RemoveChild(Runtime, EnemyLayer, Runtime.Field(Self, FieldId::EnemyActorFlameSprite));
			}

			CombatLogic::BeginDefeat(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		}

		if (ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)) == 60)
		{
			if (Runtime.Field(Self, FieldId::EnemyActorEncounterIndex) == 21)
			{
				const GameValue Arena = CombatLogic::GetArena(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue SummonSprite = Runtime.New(Kind::SummonSprite);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				SummonSpriteLogic::SpawnSummonSprite(
					Runtime, SummonSprite, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
				BattlefieldLogic::AddChild(Runtime, Arena, SummonSprite);
			}
		}
		else
		{
			if (ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)) == 70)
			{
				if (Runtime.Field(Self, FieldId::EnemyActorEncounterIndex) == 22)
				{
					const GameValue Arena = CombatLogic::GetArena(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
					const GameValue SummonSprite = Runtime.New(Kind::SummonSprite);
					const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
					SummonSpriteLogic::SpawnSummonSprite(
						Runtime, SummonSprite, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
					BattlefieldLogic::AddChild(Runtime, Arena, SummonSprite);
				}
			}
			else
			{
				if ((ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)) == 81) &&
					(Runtime.Field(Self, FieldId::EnemyActorEncounterIndex) == 23))
				{
					const GameValue Arena = CombatLogic::GetArena(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
					const GameValue SummonSprite = Runtime.New(Kind::SummonSprite);
					const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
					SummonSpriteLogic::SpawnSummonSprite(
						Runtime, SummonSprite, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
					BattlefieldLogic::AddChild(Runtime, Arena, SummonSprite);
				}
			}
		}

		if (Runtime.Field(Self, FieldId::EnemyActorEncounterIndex) != 23)
		{
			return;
		}

		const GameValue Arena2 = CombatLogic::GetArena(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue SummonSprite2 = Runtime.New(Kind::SummonSprite);
		const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
		SummonSpriteLogic::SpawnSummonSprite(
			Runtime, SummonSprite2, WidgetScreenX2, Behavior::WidgetScreenY(Runtime, Self));
		BattlefieldLogic::AddChild(Runtime, Arena2, SummonSprite2);
		return;
	}
	else if (UpdatePhase == 4)
	{
		if (Runtime.Field(Self, FieldId::EnemyActorRank) != 0)
		{
			return;
		}

		if (Runtime.Field(Self, FieldId::EnemyActorSpawnIndex) > 0)
		{
			return;
		}

		WidgetLogic::SetVisible(Runtime, Self, 0);
		return;
	}

	return;
}

void EnemyActorLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 2 || ActionId == 5)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
		EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
		return;
	}
	else
	{
		CombatantLogic::OnActionFinished(Runtime, Self);
		return;
	}
}

bool EnemyActorLogic::OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Attacker);
	BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyActorOnDamageHitFlashTicks);
	SceneLogic::StartShake(Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::EnemyActorOnDamage, 1);
	return true;
}

void EnemyActorLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);

	if (Runtime.Field(Self, FieldId::EnemyActorFlameSprite) == 0)
	{
		return;
	}

	const GameValue EnemyLayer = CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
	WidgetGroupLogic::RemoveChild(Runtime, EnemyLayer, Runtime.Field(Self, FieldId::EnemyActorFlameSprite));
}

void EnemyActorLogic::OnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::OnMove(Runtime, Self, DeltaX, DeltaY);

	if (Runtime.Field(Self, FieldId::EnemyActorFlameSprite) == 0)
	{
		return;
	}

	WidgetLogic::MoveTo(Runtime, Runtime.Field(Self, FieldId::EnemyActorFlameSprite), DeltaX, DeltaY);
}

void EnemyActorLogic::ProcessHit(Engine& Runtime, GameValue Self, GameValue HitTest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::ResolveHit(
		Runtime, Self, HitTest, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
}

GameValue EnemyActorLogic::ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::ShowEnemyHealth(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self), Self);
	CombatLogic::IncrementCombo(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
	return CombatantLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
}

GameValue EnemyActorLogic::RollGold(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MinimumGold =
		IntMath::Multiply(Behavior::CombatantGetLevel(Runtime, Self), Rewards::GoldPerLevelMin);
	const GameValue MaximumGold =
		IntMath::Multiply(Behavior::CombatantGetLevel(Runtime, Self), Rewards::GoldPerLevelMax);
	return GameRandomLogic::NextInRange(Runtime, MinimumGold, MaximumGold);
}

void EnemyActorLogic::SetCombatStats(Engine& Runtime,
	GameValue Self,
	GameValue EnemyLevel,
	GameValue StartingHealth,
	GameValue AttackPower,
	GameValue DefenseRating)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SetLevel(Runtime, Self, EnemyLevel);
	Runtime.Field(Self, FieldId::EnemyActorStartingHealth) = StartingHealth;
	Runtime.Field(Self, FieldId::EnemyActorAttackPower) = AttackPower;
	Runtime.Field(Self, FieldId::EnemyActorResistance) = CombatantLogic::CalculateReduction(Runtime, DefenseRating);
	CombatantLogic::RestoreHealth(Runtime, Self);
}

void EnemyActorLogic::SetFrame(Engine& Runtime, GameValue Self, GameValue FrameIndex, GameValue TargetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EnemyActorLogic::CanMove(Runtime, Self) == 0)
	{
		return;
	}

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 0)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 1);
	}

	if (Behavior::WidgetScreenX(Runtime, Self) != FrameIndex)
	{
		if (Behavior::WidgetScreenX(Runtime, Self) > FrameIndex)
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue LargerDimension = std::max<GameValue>(
				IntMath::Subtract(ScreenX, BattleSpriteLogic::GetMoveSpeed(Runtime, Self)), FrameIndex);
			WidgetLogic::MoveTo(Runtime, Self, LargerDimension, Behavior::WidgetScreenY(Runtime, Self));
			BattleSpriteLogic::FaceDirection(Runtime, Self, 2);
		}
		else
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue SmallerDimension =
				std::min<GameValue>(IntMath::Add(ScreenX, BattleSpriteLogic::GetMoveSpeed(Runtime, Self)), FrameIndex);
			WidgetLogic::MoveTo(Runtime, Self, SmallerDimension, Behavior::WidgetScreenY(Runtime, Self));
			BattleSpriteLogic::FaceDirection(Runtime, Self, 0);
		}
	}

	if (Behavior::WidgetScreenY(Runtime, Self) != TargetY)
	{
		if (Behavior::WidgetScreenY(Runtime, Self) > TargetY)
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			WidgetLogic::MoveTo(Runtime,
				Self,
				ScreenX,
				std::max<GameValue>(
					IntMath::Subtract(ScreenY, BattleSpriteLogic::GetMoveSpeed(Runtime, Self)), TargetY));
		}
		else
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			WidgetLogic::MoveTo(Runtime,
				Self,
				ScreenX,
				std::min<GameValue>(IntMath::Add(ScreenY, BattleSpriteLogic::GetMoveSpeed(Runtime, Self)), TargetY));
		}
	}

	if (Behavior::WidgetScreenX(Runtime, Self) != FrameIndex)
	{
		return;
	}

	if (Behavior::WidgetScreenY(Runtime, Self) != TargetY)
	{
		return;
	}

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) != 1)
	{
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
}

void EnemyActorLogic::SetSpawnIndex(Engine& Runtime, GameValue Self, GameValue NewSpawnIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EnemyActorSpawnIndex) = NewSpawnIndex;
}

void EnemyActorLogic::SetStageFlag(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EnemyActorStageFlag) = Enabled;
}

void EnemyActorLogic::SetTargetPosition(Engine& Runtime, GameValue Self, GameValue DestinationX, GameValue DestinationY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TargetX = Runtime.Field(Self, FieldId::EnemyActorTargetX);
	const GameValue RemainingTargetX =
		IntMath::Subtract(TargetX, AttackRules::EnemyActorSetTargetPositionRemainingTargetXInset);
	const GameValue Clamp = GameRandomLogic::Clamp(Runtime,
		DestinationX,
		RemainingTargetX,
		IntMath::Add(TargetX, AttackRules::EnemyActorSetTargetPositionClampOffset));
	const GameValue Clamp2 = GameRandomLogic::Clamp(Runtime,
		Clamp,
		10,
		IntMath::Subtract(WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
			AttackRules::EnemyActorSetTargetPositionWidthInset));
	const GameValue Clamp3 = GameRandomLogic::Clamp(
		Runtime, DestinationY, 0, WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)));
	Runtime.Field(Self, FieldId::EnemyActorTargetX) = Clamp2;
	Runtime.Field(Self, FieldId::EnemyActorTargetY) = Clamp3;
}

void EnemyActorLogic::SpawnEnemy(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue DefinitionIndex,
	GameValue,
	GameValue RankIndex,
	GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnRankedEnemy(Runtime, Self, Combat, DefinitionIndex, 0, RankIndex);
}

GameValue EnemyActorLogic::SpawnForType(Engine& Runtime, GameValue Battle, GameValue Type, GameValue Variant)
{
	Frame Scope(Runtime, Kind::EnemyActor, __FUNCTION__);

	struct EnemyTemplate
	{
		Kind::Index ActorType;
		void (*Spawn)(Engine&, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue);
		int Appearance;
		int Rank;
	};

	static constexpr EnemyTemplate Encounters[] = {
		{Kind::EnemyPattern0,
			EnemyPattern0Logic::SpawnEnemyPattern0,
			EnemyRoster::Encounter0Appearance,
			EnemyRoster::Encounter0Rank},
		{Kind::EnemyPattern0,
			EnemyPattern0Logic::SpawnEnemyPattern0,
			EnemyRoster::Encounter1Appearance,
			EnemyRoster::Encounter1Rank},
		{Kind::EnemyPattern0,
			EnemyPattern0Logic::SpawnEnemyPattern0,
			EnemyRoster::Encounter2Appearance,
			EnemyRoster::Encounter2Rank},
		{Kind::EnemyPattern3,
			EnemyPattern3Logic::SpawnEnemyPattern3,
			EnemyRoster::Encounter3Appearance,
			EnemyRoster::Encounter3Rank},
		{Kind::EnemyPattern3,
			EnemyPattern3Logic::SpawnEnemyPattern3,
			EnemyRoster::Encounter4Appearance,
			EnemyRoster::Encounter4Rank},
		{Kind::EnemyPattern3,
			EnemyPattern3Logic::SpawnEnemyPattern3,
			EnemyRoster::Encounter5Appearance,
			EnemyRoster::Encounter5Rank},
		{Kind::EnemyPattern6,
			EnemyPattern6Logic::SpawnEnemyPattern6,
			EnemyRoster::Encounter6Appearance,
			EnemyRoster::Encounter6Rank},
		{Kind::EnemyPattern6,
			EnemyPattern6Logic::SpawnEnemyPattern6,
			EnemyRoster::Encounter7Appearance,
			EnemyRoster::Encounter7Rank},
		{Kind::EnemyPattern6,
			EnemyPattern6Logic::SpawnEnemyPattern6,
			EnemyRoster::Encounter8Appearance,
			EnemyRoster::Encounter8Rank},
		{Kind::EnemyPattern9,
			EnemyPattern9Logic::SpawnEnemyPattern9,
			EnemyRoster::Encounter9Appearance,
			EnemyRoster::Encounter9Rank},
		{Kind::EnemyPattern9,
			EnemyPattern9Logic::SpawnEnemyPattern9,
			EnemyRoster::Encounter10Appearance,
			EnemyRoster::Encounter10Rank},
		{Kind::EnemyPattern9,
			EnemyPattern9Logic::SpawnEnemyPattern9,
			EnemyRoster::Encounter11Appearance,
			EnemyRoster::Encounter11Rank},
		{Kind::EnemyPattern12,
			EnemyPattern12Logic::SpawnEnemyPattern12,
			EnemyRoster::Encounter12Appearance,
			EnemyRoster::Encounter12Rank},
		{Kind::EnemyPattern12,
			EnemyPattern12Logic::SpawnEnemyPattern12,
			EnemyRoster::Encounter13Appearance,
			EnemyRoster::Encounter13Rank},
		{Kind::EnemyPattern12,
			EnemyPattern12Logic::SpawnEnemyPattern12,
			EnemyRoster::Encounter14Appearance,
			EnemyRoster::Encounter14Rank},
		{Kind::EnemyPattern15,
			EnemyPattern15Logic::SpawnEnemyPattern15,
			EnemyRoster::Encounter15Appearance,
			EnemyRoster::Encounter15Rank},
		{Kind::EnemyPattern15,
			EnemyPattern15Logic::SpawnEnemyPattern15,
			EnemyRoster::Encounter16Appearance,
			EnemyRoster::Encounter16Rank},
		{Kind::EnemyPattern15,
			EnemyPattern15Logic::SpawnEnemyPattern15,
			EnemyRoster::Encounter17Appearance,
			EnemyRoster::Encounter17Rank},
		{Kind::None, nullptr, 0, 0},
		{Kind::None, nullptr, 0, 0},
		{Kind::None, nullptr, 0, 0},
		{Kind::None, nullptr, 0, 0},
		{Kind::None, nullptr, 0, 0},
		{Kind::None, nullptr, 0, 0},
		{Kind::EnemyPattern0,
			EnemyPattern0Logic::SpawnEnemyPattern0,
			EnemyRoster::Encounter24Appearance,
			EnemyRoster::Encounter24Rank},
		{Kind::EnemyPattern3,
			EnemyPattern3Logic::SpawnEnemyPattern3,
			EnemyRoster::Encounter25Appearance,
			EnemyRoster::Encounter25Rank},
		{Kind::EnemyPattern9,
			EnemyPattern9Logic::SpawnEnemyPattern9,
			EnemyRoster::Encounter26Appearance,
			EnemyRoster::Encounter26Rank},
		{Kind::EnemyPattern12,
			EnemyPattern12Logic::SpawnEnemyPattern12,
			EnemyRoster::Encounter27Appearance,
			EnemyRoster::Encounter27Rank},
		{Kind::EnemyPattern0,
			EnemyPattern0Logic::SpawnEnemyPattern0,
			EnemyRoster::Encounter28Appearance,
			EnemyRoster::Encounter28Rank},
		{Kind::EnemyPattern6,
			EnemyPattern6Logic::SpawnEnemyPattern6,
			EnemyRoster::Encounter29Appearance,
			EnemyRoster::Encounter29Rank},
		{Kind::EnemyPattern6,
			EnemyPattern6Logic::SpawnEnemyPattern6,
			EnemyRoster::Encounter30Appearance,
			EnemyRoster::Encounter30Rank},
		{Kind::EnemyPattern3,
			EnemyPattern3Logic::SpawnEnemyPattern3,
			EnemyRoster::Encounter31Appearance,
			EnemyRoster::Encounter31Rank},
		{Kind::EnemyPattern12,
			EnemyPattern12Logic::SpawnEnemyPattern12,
			EnemyRoster::Encounter32Appearance,
			EnemyRoster::Encounter32Rank},
		{Kind::EnemyPattern15,
			EnemyPattern15Logic::SpawnEnemyPattern15,
			EnemyRoster::Encounter33Appearance,
			EnemyRoster::Encounter33Rank},
		{Kind::EnemyPattern12,
			EnemyPattern12Logic::SpawnEnemyPattern12,
			EnemyRoster::Encounter34Appearance,
			EnemyRoster::Encounter34Rank},
		{Kind::EnemyPattern9,
			EnemyPattern9Logic::SpawnEnemyPattern9,
			EnemyRoster::Encounter35Appearance,
			EnemyRoster::Encounter35Rank},
		{Kind::EnemyPattern9,
			EnemyPattern9Logic::SpawnEnemyPattern9,
			EnemyRoster::Encounter36Appearance,
			EnemyRoster::Encounter36Rank},
		{Kind::EnemyPattern0,
			EnemyPattern0Logic::SpawnEnemyPattern0,
			EnemyRoster::Encounter37Appearance,
			EnemyRoster::Encounter37Rank},
		{Kind::EnemyPattern15,
			EnemyPattern15Logic::SpawnEnemyPattern15,
			EnemyRoster::Encounter38Appearance,
			EnemyRoster::Encounter38Rank},
		{Kind::EnemyPattern12,
			EnemyPattern12Logic::SpawnEnemyPattern12,
			EnemyRoster::Encounter39Appearance,
			EnemyRoster::Encounter39Rank},
		{Kind::EnemyPattern6,
			EnemyPattern6Logic::SpawnEnemyPattern6,
			EnemyRoster::Encounter40Appearance,
			EnemyRoster::Encounter40Rank},
		{Kind::EnemyPattern15,
			EnemyPattern15Logic::SpawnEnemyPattern15,
			EnemyRoster::Encounter41Appearance,
			EnemyRoster::Encounter41Rank},
		{Kind::EnemyPattern0,
			EnemyPattern0Logic::SpawnEnemyPattern0,
			EnemyRoster::Encounter42Appearance,
			EnemyRoster::Encounter42Rank},
	};
	// Bosses own their animation setup. Ordinary and elite encounters share constructors.
	switch (int(Type))
	{
		case 18:
		{
			const GameValue Boss = Runtime.New(Kind::EnemyPattern18);
			EnemyPattern18Logic::SpawnEnemyPattern18(Runtime, Boss, Battle, Variant);
			return Boss;
		}
		case 19:
		{
			const GameValue Boss = Runtime.New(Kind::EnemyPattern19);
			EnemyPattern19Logic::SpawnEnemyPattern19(Runtime, Boss, Battle, Variant);
			return Boss;
		}
		case 20:
		{
			const GameValue Boss = Runtime.New(Kind::EnemyPattern20);
			EnemyPattern20Logic::SpawnEnemyPattern20(Runtime, Boss, Battle, Variant);
			return Boss;
		}
		case 21:
		{
			const GameValue Boss = Runtime.New(Kind::EnemyPattern21);
			EnemyPattern21Logic::SpawnEnemyPattern21(Runtime, Boss, Battle, Variant);
			return Boss;
		}
		case 22:
		{
			const GameValue Boss = Runtime.New(Kind::EnemyPattern22);
			EnemyPattern22Logic::SpawnEnemyPattern22(Runtime, Boss, Battle, Variant);
			return Boss;
		}
		case 23:
		{
			const GameValue Boss = Runtime.New(Kind::EnemyPattern23);
			EnemyPattern23Logic::SpawnEnemyPattern23(Runtime, Boss, Battle, Variant);
			return Boss;
		}
		default:
		{
			break;
		}
	}

	if (Type >= 0 && Type < GameValue(std::size(Encounters)))
	{
		const EnemyTemplate& Entry = Encounters[Type];
		const GameValue Enemy = Runtime.New(Entry.ActorType);
		Entry.Spawn(Runtime, Enemy, Battle, Type, Entry.Appearance, Variant, Entry.Rank);
		return Enemy;
	}

	const GameValue Fallback = Runtime.New(Kind::EnemyActor);
	SpawnEnemy(Runtime, Fallback, Battle, Type, Variant, 0, 0);
	return Fallback;
}

void EnemyActorLogic::SpawnRankedEnemy(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue Index, GameValue AnimationVariant, GameValue RankIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Enemies = Runtime.Static(Kind::GameData, Shared::GameDataEnemies);
	Runtime.SetSpriteMotion(Self, SpriteMotion::Rigid);
	CombatantLogic::InitializeCombatantState(Runtime,
		Self,
		Combat,
		Runtime.Field(Runtime.At(Enemies,
						  Runtime.Field(Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEncounters), Index),
							  FieldId::EncounterDefinitionEnemyIndex)),
			FieldId::EnemyDefinitionResourceName));
	Runtime.Field(Self, FieldId::EnemyActorUpdatePhase) = -2;
	Runtime.Field(Self, FieldId::EnemyActorStageFlag) = 1;
	Behavior::BattleSpriteSetMoveSpeed(
		Runtime, Self, IntMath::Add(CombatRules::EnemyBaseMoveSpeed, SaveGameLogic::GetDifficulty(Runtime)));
	Runtime.Field(Self, FieldId::EnemyActorRank) = RankIndex;
	Runtime.Field(Self, FieldId::EnemyActorEncounterIndex) = Index;
	Runtime.Field(Self, FieldId::EnemyActorAnimationVariant) = AnimationVariant;
	const GameValue DirectionChoices = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
	const GameValue RankEntry =
		Runtime.At(Runtime.At(DirectionChoices, Runtime.Field(Self, FieldId::EnemyActorRank)), 0);
	const GameValue DirectionChoices2 = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
	Runtime.Field(Self, FieldId::EnemyActorDirection) = GameRandomLogic::NextInRange(
		Runtime, RankEntry, Runtime.At(Runtime.At(DirectionChoices2, Runtime.Field(Self, FieldId::EnemyActorRank)), 1));
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameResource::MonsterPortraitPrefix));
	const GameValue Encounters = Runtime.Static(Kind::GameData, Shared::GameDataEncounters);
	const GameValue Builder2 = Runtime.AppendNumber(Builder,
		Runtime.Field(Runtime.At(Encounters, Runtime.Field(Self, FieldId::EnemyActorEncounterIndex)),
			FieldId::EncounterDefinitionEnemyIndex));
	Runtime.Field(Self, FieldId::EnemyActorPortrait) = AssetLoaderLogic::LoadImageResource(
		Runtime, Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameResource::PngExtension))));
	WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
}

void EnemyActorLogic::UpdateActor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int UpdatePhase = int(Runtime.Field(Self, FieldId::EnemyActorUpdatePhase));

	if (UpdatePhase == 0 || UpdatePhase == 1 || UpdatePhase == 2)
	{
		if (Runtime.Field(Self, FieldId::EnemyActorStageFlag) == 0)
		{
			return;
		}

		if (LongMath::Compare(HeroActorLogic::CurrentHealth(
								  Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self))),
				0) <= 0)
		{
			return;
		}

		if (LongMath::Compare(Behavior::CombatantHealth(Runtime, Self), 0) <= 0)
		{
			return;
		}

		if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
		{
			return;
		}

		if (Behavior::CombatantCanAct(Runtime, Self) == 0)
		{
			return;
		}

		switch (int(Runtime.Field(Self, FieldId::EnemyActorUpdatePhase)))
		{
			case 0:
			{
				if (Runtime.Field(Self, FieldId::EnemyActorDirection) <= 0)
				{
					EnemyActorLogic::ChooseNextAction(Runtime, Self);
					return;
				}

				Runtime.Field(Self, FieldId::EnemyActorDirection) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyActorDirection), 1);
				return;
			}
			case 1:
			{
				if (Runtime.Field(Self, FieldId::EnemyActorDirection) <= 0)
				{
					Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
					const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
					EnemyActorLogic::SetTargetPosition(Runtime, Self, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
					EnemyActorLogic::ChooseNextAction(Runtime, Self);
					return;
				}

				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);

				if (WidgetScreenX2 == Runtime.Field(Self, FieldId::EnemyActorTargetX))
				{
					const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

					if (ScreenY == Runtime.Field(Self, FieldId::EnemyActorTargetY))
					{
						EnemyActorLogic::ChooseNextAction(Runtime, Self);
						Runtime.Field(Self, FieldId::EnemyActorDirection) =
							IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyActorDirection), 1);
						return;
					}
				}

				const GameValue TargetX = Runtime.Field(Self, FieldId::EnemyActorTargetX);
				EnemyActorLogic::SetFrame(Runtime, Self, TargetX, Runtime.Field(Self, FieldId::EnemyActorTargetY));
				Runtime.Field(Self, FieldId::EnemyActorDirection) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyActorDirection), 1);
				return;
			}
			default:
			{
				if (AnimatedSpriteLogic::IsLastFrame(Runtime, Self) == 0)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::EnemyActorDirection) > 0)
				{
					Runtime.Field(Self, FieldId::EnemyActorDirection) =
						IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyActorDirection), 1);
					return;
				}

				if (GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) < CombatRules::AlternateBehaviorChance)
				{
					EnemyActorLogic::ChooseDirection(Runtime, Self, 1);
					return;
				}

				EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
				return;
			}
		}
	}
	else
	{
		switch (UpdatePhase)
		{
			case -2:
			{
				Runtime.Field(Self, FieldId::EnemyActorUpdatePhase) = -1;

				if (Runtime.Field(Self, FieldId::EnemyActorRank) < 2)
				{
					return;
				}

				const int ChapterIndex = int(ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

				if (ChapterIndex == 11 || ChapterIndex == 12 || ChapterIndex == 13 || ChapterIndex == 14 ||
					ChapterIndex == 15)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 4)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}
				else if (ChapterIndex == 23 || ChapterIndex == 24)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 5)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}
				else if (ChapterIndex == 27)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 6)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}
				else if (ChapterIndex == 31 || ChapterIndex == 32 || ChapterIndex == 33)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 9)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}
				else if (ChapterIndex == 46 || ChapterIndex == 47 || ChapterIndex == 48)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 13)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}
				else if (ChapterIndex == 52 || ChapterIndex == 53)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 14)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}
				else if (ChapterIndex == 57 || ChapterIndex == 58 || ChapterIndex == 59)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 17)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}
				else if (ChapterIndex == 66 || ChapterIndex == 67 || ChapterIndex == 68 || ChapterIndex == 69)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 21)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}
				else if (ChapterIndex == 77 || ChapterIndex == 78 || ChapterIndex == 79 || ChapterIndex == 80)
				{
					if (CombatLogic::GetStageIndex(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 24)
					{
						return;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
					QuestDialogueLogic::BuildQuestDialogue(Runtime,
						QuestDialogue,
						ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
					return;
				}

				return;
			}
			case -1:
			{
				if (LongMath::Compare(Behavior::CombatantHealth(Runtime, Self), 0) <= 0)
				{
					WidgetLogic::SetVisible(Runtime, Self, 0);
					return;
				}

				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue MonsterSpawn = Runtime.New(Kind::MonsterSpawn);
				MonsterSpawnLogic::SpawnMonsterSpawn(Runtime, MonsterSpawn, Self);
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, MonsterSpawn);
				WidgetLogic::SetDrawEnabled(Runtime, Self, 1);
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
				EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
				const GameValue DirectionChoices = Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
				const GameValue RankEntry =
					Runtime.At(Runtime.At(DirectionChoices, Runtime.Field(Self, FieldId::EnemyActorRank)), 0);
				const GameValue DirectionChoices2 =
					Runtime.Static(Kind::EnemyActor, Shared::EnemyActorDirectionChoices);
				const GameValue NewDirection = GameRandomLogic::NextInRange(Runtime,
					RankEntry,
					Runtime.At(Runtime.At(DirectionChoices2, Runtime.Field(Self, FieldId::EnemyActorRank)), 1));
				Runtime.Field(Self, FieldId::EnemyActorDirection) = NewDirection;
				Runtime.Field(Self, FieldId::EnemyActorDirection) = NewDirection;

				if (Runtime.Field(Self, FieldId::EnemyActorEncounterIndex) < 24)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::EnemyActorFlameSprite) != 0)
				{
					return;
				}

				const GameValue EnemyLayer =
					CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue FlameSprite = Runtime.New(Kind::FlameSprite);
				FlameSpriteLogic::SpawnFlameSprite(Runtime, FlameSprite, Self, 3);
				Runtime.Field(Self, FieldId::EnemyActorFlameSprite) = FlameSprite;
				Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, FlameSprite);
				return;
			}
			case 3:
			{
				if (Runtime.Field(Self, FieldId::EnemyActorActionStep) <= 0)
				{
					WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
					CombatLogic::GrantDefeatRewards(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self), Self);

					if (Runtime.Field(Self, FieldId::EnemyActorRank) >= 2)
					{
						WidgetLogic::SetVisible(Runtime, Self, 0);
						Behavior::CombatCheckChapterDialogue(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
					}
					else
					{
						if (Runtime.Field(Self, FieldId::EnemyActorSpawnIndex) > 0 &&
							Runtime.Field(Self, FieldId::EnemyActorRank) == 0)
						{
							EnemyActorLogic::ChooseDirection(Runtime, Self, 4);
						}
						else
						{
							WidgetLogic::SetVisible(Runtime, Self, 0);
						}

						Behavior::CombatOnEnemyDefeated(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self), Self);
					}

					const GameValue HeroRecord = SaveGameLogic::ReadHeroRecord(Runtime);
					HeroRecordLogic::SetRecordValue(
						Runtime, HeroRecord, Runtime.Field(Self, FieldId::EnemyActorEncounterIndex));
					return;
				}

				Runtime.Field(Self, FieldId::EnemyActorActionStep) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyActorActionStep), 1);

				if (Runtime.Field(Self, FieldId::EnemyActorRank) < 2)
				{
					if (Runtime.Remainder(Runtime.Field(Self, FieldId::EnemyActorActionStep), 2) == 1)
					{
						WidgetLogic::SetDrawEnabled(Runtime, Self, 1);
						return;
					}

					WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
					return;
				}

				if (Runtime.Field(Self, FieldId::EnemyActorActionStep) <= 6)
				{
					return;
				}

				if (Runtime.Remainder(Runtime.Field(Self, FieldId::EnemyActorActionStep), 2) != 1)
				{
					WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
					return;
				}

				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue HitOffsetX = EnemyActorLogic::HitOffsetX(Runtime, Self);
				const GameValue HitHeight = EnemyActorLogic::HitHeight(Runtime, Self);
				const GameValue BossDeath = Runtime.New(Kind::BossDeath);
				const GameValue AdjustedScreenX = IntMath::Add(
					ScreenX, GameRandomLogic::NextInRange(Runtime, IntMath::Subtract(0, HitOffsetX), HitOffsetX));
				const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyActorUpdateActorScreenYMinimum,
						RandomRanges::EnemyActorUpdateActorScreenYMaximum));
				BossDeathLogic::SpawnBossDeath(Runtime,
					BossDeath,
					Self,
					AdjustedScreenX,
					AdjustedScreenY,
					GameRandomLogic::NextInRange(Runtime, 0, IntMath::ShiftLeft(HitHeight, 1)));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossDeath);
				return;
			}
			case 4:
			{
				Runtime.Field(Self, FieldId::EnemyActorSpawnIndex) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyActorSpawnIndex), 1);
				const GameValue DestinationX = GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyActorUpdateActorMinimum,
					IntMath::Subtract(WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
						AttackRules::EnemyActorUpdateActorWidthInset));
				WidgetLogic::MoveTo(Runtime,
					Self,
					DestinationX,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyActorUpdateActorMinimumStep2,
						IntMath::Subtract(WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
							AttackRules::EnemyActorUpdateActorHeightInset)));
				EnemyActorLogic::ChooseDirection(Runtime, Self, -1);
				CombatantLogic::RestoreHealth(Runtime, Self);
				CombatantLogic::StopMotion(Runtime, Self);
				BattleSpriteLogic::SetElevation(Runtime, Self, 0);
				CombatantLogic::ResetMotion(Runtime, Self);
				return;
			}
			default:
			{
				return;
			}
		}
	}
}

bool EnemyActorLogic::UsesEarlyEncounterRules(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EnemyActorEncounterIndex) <= 17;
}
