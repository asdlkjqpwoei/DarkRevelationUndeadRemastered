#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void EnemyPattern0Logic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::EnemyPattern0, __FUNCTION__);

	Runtime.Static(Kind::EnemyPattern0, Shared::EnemyPattern0MeleeReach) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::EnemyPattern0MeleeReach);
}

void EnemyPattern0Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 2)
			{
				if ((EnemyActorLogic::IsBossRank(Runtime, Self) == 0) &&
					(EnemyActorLogic::IsEliteRank(Runtime, Self) == 0))
				{
					return;
				}

				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern0Action2HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			const GameValue ReachByVariant = Runtime.Static(Kind::EnemyPattern0, Shared::EnemyPattern0MeleeReach);
			const GameValue Reach = Runtime.At(ReachByVariant, EnemyActorLogic::GetAnimationVariant(Runtime, Self));
			const bool FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2;
			const GameValue AttackOffsetX = FacingLeft ? IntMath::Subtract(0, Reach) : Reach;
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), AttackOffsetX);
			const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation = IntMath::Add(
				BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern0Action2ElevationOffset);
			const GameValue LaneRadius = EnemyActorLogic::HitOffsetY(Runtime, Self);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Self,
				HitX,
				HitY,
				HitElevation,
				Reach,
				LaneRadius,
				AttackRules::EnemyPattern0Action2VerticalRadius,
				EnemyActorLogic::AttackPower(Runtime, Self),
				0,
				0,
				0,
				0,
				0,
				AttackRules::EnemyPattern0Action2Knockback,
				0,
				AttackRules::EnemyPattern0Action2ReactionTicks,
				0);
			EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);

			if ((EnemyActorLogic::IsBossRank(Runtime, Self) == 0) && (EnemyActorLogic::IsEliteRank(Runtime, Self) == 0))
			{
				return;
			}

			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue BossOrb = Runtime.New(Kind::BossOrb);
			const GameValue OrbX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), AttackOffsetX);
			const GameValue OrbY = Behavior::WidgetScreenY(Runtime, Self);
			BossOrbLogic::SpawnBossOrb(
				Runtime, BossOrb, Self, OrbX, OrbY, AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, BossOrb);
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern0Logic::SpawnEnemyPattern0(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue DefinitionIndex,
	GameValue AnimationVariant,
	GameValue,
	GameValue RankIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnRankedEnemy(Runtime, Self, Combat, DefinitionIndex, AnimationVariant, RankIndex);
}

bool EnemyPattern12Logic::OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::EnemyPattern12DamageReceived) = 1;
	return EnemyActorLogic::OnDamage(Runtime, Self, Attacker, Damage);
}

void EnemyPattern12Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 1)
			{
				if (EnemyActorLogic::IsBossRank(Runtime, Self) != 0 || EnemyActorLogic::IsEliteRank(Runtime, Self) != 0)
				{
					BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern12Action2HitFlashTicks);
					const GameValue EffectLayer =
						CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
					const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
					const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
					const GameValue AdjustedScreenX =
						IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
					const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
					EnemySpawnLogic::SpawnEnemySpawn(Runtime,
						EnemySpawn,
						Self,
						AdjustedScreenX,
						IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
					Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
					Runtime.Field(Self, FieldId::EnemyPattern12AttackStep) = 1;
				}

				Runtime.Field(Self, FieldId::EnemyPattern12DamageReceived) = 0;
				return;
			}

			if (FrameIndex < 3 || FrameIndex > 6)
			{
				if (FrameIndex != 7)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::EnemyPattern12AttackStep) > 0)
				{
					Runtime.Field(Self, FieldId::EnemyPattern12AttackStep) =
						IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyPattern12AttackStep), 1);
					const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2 ? 0 : 2;
					BattleSpriteLogic::ChangeTransform(Runtime, Self, Transform, 0);
					AnimatedSpriteLogic::SeekFrame(Runtime, Self, 2);
				}

				Runtime.Field(Self, FieldId::EnemyPattern12DamageReceived) = 0;
				return;
			}

			if (FrameIndex == 3 &&
				(EnemyActorLogic::IsBossRank(Runtime, Self) != 0 || EnemyActorLogic::IsEliteRank(Runtime, Self) != 0))
			{
				CombatantLogic::ApplyKnockback(Runtime,
					Self,
					AttackRules::EnemyPattern12PushSpeed,
					BattleSpriteLogic::FacingAngle(Runtime, Self),
					AttackRules::EnemyPattern12PushDeceleration);
			}

			if (Runtime.Field(Self, FieldId::EnemyPattern12DamageReceived) != 0)
			{
				return;
			}

			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::EnemyPattern12Action2FacingOffset
				: AttackRules::EnemyPattern12Action2FacingOffset;
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation = IntMath::Add(
				BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern12Action2ElevationOffset);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Self,
				HitX,
				HitY,
				HitElevation,
				AttackRules::EnemyPattern12Action2HalfWidth,
				AttackRules::EnemyPattern12Action2LaneRadius,
				AttackRules::EnemyPattern12Action2VerticalRadius,
				EnemyActorLogic::AttackPower(Runtime, Self),
				0,
				0,
				0,
				0,
				0,
				AttackRules::EnemyPattern12Action2Knockback,
				AttackRules::EnemyPattern12Action2LaunchSpeed,
				AttackRules::EnemyPattern12Action2ReactionTicks,
				0);
			EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern12Logic::SpawnEnemyPattern12(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue DefinitionIndex,
	GameValue AnimationVariant,
	GameValue,
	GameValue RankIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnRankedEnemy(Runtime, Self, Combat, DefinitionIndex, AnimationVariant, RankIndex);
}

void EnemyPattern15Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue TeleportX = 0;

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 0)
			{
				if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
				{
					return;
				}

				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue BossDeath = Runtime.New(Kind::BossDeath);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				BossDeathLogic::SpawnBossRemains(
					Runtime, BossDeath, Self, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, BossDeath);
				WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern15Action2HitFlashTicks);
				BattleSpriteLogic::SetRemainingTicks(
					Runtime, Self, AttackRules::EnemyPattern15Action2NewRemainingTicks);
				return;
			}

			if (FrameIndex == 1)
			{
				if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
				{
					return;
				}

				const GameValue ScreenX = Behavior::WidgetScreenX(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
				const GameValue ScreenY = Behavior::WidgetScreenY(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));

				if (GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern15Action2ExclusiveMax) == 0)
				{
					TeleportX = IntMath::Add(ScreenX,
						IntMath::Add(AttackRules::EnemyPattern15TeleportDistance,
							GameRandomLogic::NextInRange(Runtime,
								RandomRanges::EnemyPattern15Action2TotalMinimum,
								RandomRanges::EnemyPattern15Action2TotalMaximum)));
				}
				else
				{
					TeleportX = IntMath::Subtract(ScreenX,
						IntMath::Add(AttackRules::EnemyPattern15TeleportDistance,
							GameRandomLogic::NextInRange(Runtime,
								RandomRanges::EnemyPattern15Action2TotalMinimum,
								RandomRanges::EnemyPattern15Action2TotalMaximum)));
				}

				WidgetLogic::MoveTo(Runtime, Self, TeleportX, ScreenY);
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue BossDeath = Runtime.New(Kind::BossDeath);
				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
				BossDeathLogic::SpawnBossRemains(
					Runtime, BossDeath, Self, WidgetScreenX2, Behavior::WidgetScreenY(Runtime, Self));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, BossDeath);
				WidgetLogic::SetDrawEnabled(Runtime, Self, 1);

				if (Behavior::WidgetScreenX(Runtime, Self) == ScreenX)
				{
					return;
				}

				if (Behavior::WidgetScreenX(Runtime, Self) > ScreenX)
				{
					BattleSpriteLogic::ChangeTransform(Runtime, Self, 2, 0);
					return;
				}

				BattleSpriteLogic::ChangeTransform(Runtime, Self, 0, 0);
				return;
			}

			if (FrameIndex != 2)
			{
				if (FrameIndex != 3)
				{
					return;
				}

				const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
					? -AttackRules::EnemyPattern15Action2FacingOffset
					: AttackRules::EnemyPattern15Action2FacingOffset;
				const GameValue HitTest = Runtime.New(Kind::HitTest);
				const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
				const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue HitElevation = IntMath::Add(
					BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern15Action2ElevationOffset);
				const GameValue HitOffsetY = EnemyActorLogic::HitOffsetY(Runtime, Self);
				HitTestLogic::DefineHitVolume(Runtime,
					HitTest,
					Self,
					HitX,
					HitY,
					HitElevation,
					AttackRules::EnemyPattern15Action2HalfWidth,
					HitOffsetY,
					AttackRules::EnemyPattern15Action2VerticalRadius,
					EnemyActorLogic::AttackPower(Runtime, Self),
					0,
					0,
					0,
					0,
					0,
					AttackRules::EnemyPattern15Action2Knockback,
					0,
					AttackRules::EnemyPattern15Action2ReactionTicks,
					0);
				EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);
				return;
			}

			if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
			{
				return;
			}

			BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern15Action2HitFlashTicksStep2);
			const GameValue EffectLayer =
				CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
			const GameValue WidgetScreenX3 = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue AdjustedScreenX =
				IntMath::Add(WidgetScreenX3, EnemyActorLogic::AttackOffsetX(Runtime, Self));
			const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
			EnemySpawnLogic::SpawnEnemySpawn(Runtime,
				EnemySpawn,
				Self,
				AdjustedScreenX,
				IntMath::Add(WidgetScreenY2, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
			Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern15Logic::SpawnEnemyPattern15(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue DefinitionIndex,
	GameValue AnimationVariant,
	GameValue,
	GameValue RankIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnRankedEnemy(Runtime, Self, Combat, DefinitionIndex, AnimationVariant, RankIndex);
}

GameValue EnemyPattern18Logic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern18FireResistance;
}

GameValue EnemyPattern18Logic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern18IceResistance;
}

GameValue EnemyPattern18Logic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern18LightningResistance;
}

void EnemyPattern18Logic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 6:
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
			return;
		}
		default:
		{
			EnemyActorLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

bool EnemyPattern18Logic::OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::OnDamage(Runtime, Self, Attacker, Damage);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern18OnDamageHitFlashTicks);
			break;
		}
		case 5:
		{
			BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern18OnDamageHitFlashTicks);
			break;
		}
		default:
		{
			break;
		}
	}

	CombatantLogic::SpawnHitEffect(Runtime, Attacker);
	return false;
}

void EnemyPattern18Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 1)
			{
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern18Action2HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::EnemyPattern18Action2FacingOffset
				: AttackRules::EnemyPattern18Action2FacingOffset;
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation = IntMath::Add(
				BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern18Action2ElevationOffset);
			const GameValue HitOffsetY = EnemyActorLogic::HitOffsetY(Runtime, Self);
			const GameValue AttackPower = EnemyActorLogic::AttackPower(Runtime, Self);
			const GameValue FireDamage = Behavior::CombatantFireDamage(Runtime, Self);
			const GameValue IceDamage = Behavior::CombatantIceDamage(Runtime, Self);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Self,
				HitX,
				HitY,
				HitElevation,
				AttackRules::EnemyPattern18Action2HalfWidth,
				HitOffsetY,
				AttackRules::EnemyPattern18Action2VerticalRadius,
				AttackPower,
				FireDamage,
				IceDamage,
				Behavior::CombatantLightningDamage(Runtime, Self),
				0,
				0,
				AttackRules::EnemyPattern18Action2Knockback,
				0,
				AttackRules::EnemyPattern18Action2ReactionTicks,
				0);
			EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern18Action5HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex != 2)
			{
				return;
			}

			for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
			{
				const GameValue ScreenX = Behavior::WidgetScreenX(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern18Action5ScreenXMinimum,
						RandomRanges::EnemyPattern18Action5ScreenXMaximum));
				const GameValue ScreenY = Behavior::WidgetScreenY(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
				const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern18Action5ScreenYMinimum,
						RandomRanges::EnemyPattern18Action5ScreenYMaximum));
				const GameValue ShadowProjectile = Runtime.New(Kind::ShadowProjectile);
				const GameValue Facing =
					AdjustedScreenX > Behavior::WidgetScreenX(Runtime,
										  CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)))
					? 2
					: 0;
				ShadowProjectileLogic::SpawnShadowProjectile(
					Runtime, ShadowProjectile, Self, AdjustedScreenX, AdjustedScreenY, Facing);
				BattleSpriteLogic::SetHitFlashTicks(Runtime,
					ShadowProjectile,
					IntMath::Add(Timing::ShadowProjectileInitialDelayTicks,
						IntMath::Multiply(Index, Timing::ShadowProjectileSpacingTicks)));
				BattleSpriteLogic::SetRemainingTicks(Runtime,
					ShadowProjectile,
					IntMath::Add(Timing::ShadowProjectileInitialDelayTicks,
						IntMath::Multiply(Index, Timing::ShadowProjectileSpacingTicks)));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), ShadowProjectile);

				for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue RockEffect = Runtime.New(Kind::RockEffect);
					const GameValue AdjustedScreenX2 = IntMath::Add(AdjustedScreenX,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::EnemyPattern18Action5ScreenXMinimumStep2,
							RandomRanges::EnemyPattern18Action5ScreenXMaximumStep2));
					const GameValue AdjustedScreenY2 = IntMath::Add(AdjustedScreenY,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::EnemyPattern18Action5ScreenYMinimum,
							RandomRanges::EnemyPattern18Action5ScreenYMaximum));
					const GameValue RockOffsetX =
						GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern18Action5ExclusiveMax);
					const GameValue RockStartTick = GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern18Action5Minimum,
						RandomRanges::EnemyPattern18Action5Maximum);
					RockEffectLogic::SpawnRockEffect(Runtime,
						RockEffect,
						Self,
						AdjustedScreenX2,
						AdjustedScreenY2,
						RockOffsetX,
						RockStartTick,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::EnemyPattern18Action5ScreenXMinimumStep3,
							RandomRanges::EnemyPattern18Action5ScreenXMaximumStep3));
					BattleSpriteLogic::SetHitFlashTicks(
						Runtime, RockEffect, IntMath::Multiply(Index, Timing::EnemyPattern18RockEffectSpacingTicks));
					Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), RockEffect);
				}
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern18Logic::SpawnEnemyPattern18(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnEnemy(Runtime, Self, Combat, 18, AnimationVariant, 3, 0);
}

void EnemyPattern18Logic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanStartAttack(Runtime, Self) == 0)
	{
		return;
	}

	if (GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern18StartAttackExclusiveMax) == 0)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
}

GameValue EnemyPattern19Logic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern19FireResistance;
}

GameValue EnemyPattern19Logic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern19IceResistance;
}

GameValue EnemyPattern19Logic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern19LightningResistance;
}

void EnemyPattern19Logic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 6:
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
			return;
		}
		default:
		{
			EnemyActorLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

void EnemyPattern19Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 1)
			{
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern19Action2HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex != 4)
			{
				return;
			}

			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::EnemyPattern19Action2FacingOffset
				: AttackRules::EnemyPattern19Action2FacingOffset;
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation = IntMath::Add(
				BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern19Action2ElevationOffset);
			const GameValue HitOffsetY = EnemyActorLogic::HitOffsetY(Runtime, Self);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Self,
				HitX,
				HitY,
				HitElevation,
				AttackRules::EnemyPattern19Action2HalfWidth,
				HitOffsetY,
				AttackRules::EnemyPattern19Action2VerticalRadius,
				EnemyActorLogic::AttackPower(Runtime, Self),
				0,
				0,
				0,
				0,
				0,
				AttackRules::EnemyPattern19Action2Knockback,
				0,
				AttackRules::EnemyPattern19Action2ReactionTicks,
				0);
			EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);

			for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
			{
				const GameValue BossBolt = Runtime.New(Kind::BossBolt);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern19Action2ScreenYMinimum,
						RandomRanges::EnemyPattern19Action2ScreenYMaximum));
				BossBoltLogic::SpawnBossBolt(Runtime,
					BossBolt,
					Self,
					ScreenX,
					AdjustedScreenY,
					AnimatedSpriteLogic::GetTransform(Runtime, Self));
				BattleSpriteLogic::SetHitFlashTicks(
					Runtime, BossBolt, IntMath::Multiply(Index, Timing::BossBoltSpacingTicks));
				BattleSpriteLogic::SetRemainingTicks(
					Runtime, BossBolt, IntMath::Multiply(Index, Timing::BossBoltSpacingTicks));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossBolt);
			}

			return;
		}
		case 5:
		{
			if (FrameIndex != 3)
			{
				return;
			}

			const GameValue Hero = CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			HeroActorLogic::UpdateAnimation(Runtime,
				Hero,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::EnemyPattern19Action5Minimum, RandomRanges::EnemyPattern19Action5Maximum));
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern19Logic::SpawnEnemyPattern19(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnEnemy(Runtime, Self, Combat, 19, AnimationVariant, 3, 0);
}

void EnemyPattern19Logic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanStartAttack(Runtime, Self) == 0)
	{
		return;
	}

	if (GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern19StartAttackExclusiveMax) == 0)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
}

GameValue EnemyPattern20Logic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern20FireResistance;
}

GameValue EnemyPattern20Logic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern20IceResistance;
}

GameValue EnemyPattern20Logic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern20LightningResistance;
}

void EnemyPattern20Logic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			return;
		}
		default:
		{
			EnemyActorLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

void EnemyPattern20Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 1)
			{
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern20Action2HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex != 4)
			{
				return;
			}

			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::EnemyPattern20Action2FacingOffset
				: AttackRules::EnemyPattern20Action2FacingOffset;
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation = IntMath::Add(
				BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern20Action2ElevationOffset);
			const GameValue HitOffsetY = EnemyActorLogic::HitOffsetY(Runtime, Self);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Self,
				HitX,
				HitY,
				HitElevation,
				AttackRules::EnemyPattern20Action2HalfWidth,
				HitOffsetY,
				AttackRules::EnemyPattern20Action2VerticalRadius,
				LongMath::ShiftLeft(EnemyActorLogic::AttackPower(Runtime, Self), 1),
				0,
				0,
				0,
				0,
				0,
				AttackRules::EnemyPattern20Action2Knockback,
				AttackRules::EnemyPattern20Action2LaunchSpeed,
				AttackRules::EnemyPattern20Action2ReactionTicks,
				0);
			EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);
			return;
		}
		case 5:
		{
			if (FrameIndex < 5)
			{
				return;
			}

			if (FrameIndex > 12)
			{
				return;
			}

			SceneLogic::StartShake(
				Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::EnemyPattern20Action5, 1);
			const GameValue AdjustedFrameIndex = IntMath::Subtract(FrameIndex, 4);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue StrikeOffsetX = Runtime.Remainder(AdjustedFrameIndex, 2) == 0
				? IntMath::Multiply(IntMath::Subtract(0, AdjustedFrameIndex), AttackRules::EnemyPattern20StrikeSpacing)
				: IntMath::Multiply(AdjustedFrameIndex, AttackRules::EnemyPattern20StrikeSpacing);
			const GameValue AdjustedScreenX = IntMath::Add(ScreenX, StrikeOffsetX);
			const GameValue StrikeTop = IntMath::Subtract(
				Behavior::WidgetScreenY(Runtime, Self), AttackRules::EnemyPattern20Action5ScreenYInset);
			const GameValue StrikeY = IntMath::Add(StrikeTop,
				GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern20Action5DifferenceExclusiveMax));
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue BossStrike = Runtime.New(Kind::BossStrike);
			const GameValue StrikeFacing =
				GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern20Action5ExclusiveMax) == 0 ? 2 : 0;
			BossStrikeLogic::SpawnBossStrike(Runtime, BossStrike, Self, AdjustedScreenX, StrikeY, StrikeFacing);
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, BossStrike);
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern20Logic::SpawnEnemyPattern20(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnEnemy(Runtime, Self, Combat, 20, AnimationVariant, 3, 0);
}

void EnemyPattern20Logic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanStartAttack(Runtime, Self) == 0)
	{
		return;
	}

	if (GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern20StartAttackExclusiveMax) == 0)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
}

GameValue EnemyPattern21Logic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern21FireResistance;
}

GameValue EnemyPattern21Logic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern21IceResistance;
}

GameValue EnemyPattern21Logic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern21LightningResistance;
}

void EnemyPattern21Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex != 17)
			{
				return;
			}

			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0 ? 74 : -74;
			const GameValue AdjustedScreenX = IntMath::Add(ScreenX, Transform);

			for (GameValue Index = 0; Index < 24; Index = IntMath::Add(Index, 1))
			{
				const GameValue AdjustedScreenX2 = IntMath::Add(AdjustedScreenX,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern21Action2ScreenXMinimum,
						RandomRanges::EnemyPattern21Action2ScreenXMaximum));
				const GameValue VolleyY = GameRandomLogic::NextBelow(
					Runtime, WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)));
				const GameValue BossVolley = Runtime.New(Kind::BossVolley);
				BossVolleyLogic::SpawnBossVolley(Runtime,
					BossVolley,
					Self,
					AdjustedScreenX2,
					VolleyY,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern21Action2ScreenXMinimumStep2,
						RandomRanges::EnemyPattern21Action2ScreenXMaximumStep2));
				BattleSpriteLogic::SetHitFlashTicks(Runtime, BossVolley, Index);
				BattleSpriteLogic::SetRemainingTicks(Runtime, BossVolley, Index);
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossVolley);
			}

			return;
		}
		case 5:
		{
			if (FrameIndex != 23)
			{
				return;
			}

			const GameValue BossShot = Runtime.New(Kind::BossShot);
			BossShotLogic::SpawnBossShot(Runtime, BossShot, Self, 2);
			Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossShot);
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern21Logic::SpawnEnemyPattern21(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnEnemy(Runtime, Self, Combat, 21, AnimationVariant, 3, 0);
}

void EnemyPattern21Logic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanStartAttack(Runtime, Self) == 0)
	{
		return;
	}

	if (GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern21StartAttackExclusiveMax) == 0)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
}

GameValue EnemyPattern22Logic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern22FireResistance;
}

GameValue EnemyPattern22Logic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern22IceResistance;
}

GameValue EnemyPattern22Logic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern22LightningResistance;
}

void EnemyPattern22Logic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 6:
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
			return;
		}
		default:
		{
			EnemyActorLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

bool EnemyPattern22Logic::OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::OnDamage(Runtime, Self, Attacker, Damage);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern22OnDamageHitFlashTicks);
			break;
		}
		case 5:
		{
			BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern22OnDamageHitFlashTicks);
			break;
		}
		default:
		{
			break;
		}
	}

	CombatantLogic::SpawnHitEffect(Runtime, Attacker);
	return false;
}

void EnemyPattern22Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue TeleportX = 0;

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 3)
			{
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern22Action2HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex == 4)
			{
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue BossDeath = Runtime.New(Kind::BossDeath);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				BossDeathLogic::SpawnBossRemains(
					Runtime, BossDeath, Self, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, BossDeath);
				WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
				BattleSpriteLogic::SetHitFlashTicks(
					Runtime, Self, AttackRules::EnemyPattern22Action2HitFlashTicksStep2);
				BattleSpriteLogic::SetRemainingTicks(
					Runtime, Self, AttackRules::EnemyPattern22Action2NewRemainingTicks);
				return;
			}

			if (FrameIndex != 5)
			{
				if (FrameIndex != 7)
				{
					if (FrameIndex != 10)
					{
						return;
					}

					if (Runtime.Field(Self, FieldId::EnemyPattern22AttackStep) <= 0)
					{
						return;
					}

					Runtime.Field(Self, FieldId::EnemyPattern22AttackStep) =
						IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyPattern22AttackStep), 1);
					AnimatedSpriteLogic::SeekFrame(Runtime, Self, 4);
					return;
				}

				const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
					? -AttackRules::EnemyPattern22Action2FacingOffset
					: AttackRules::EnemyPattern22Action2FacingOffset;
				const GameValue HitTest = Runtime.New(Kind::HitTest);
				const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
				const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue HitElevation = IntMath::Add(
					BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern22Action2ElevationOffset);
				const GameValue HitOffsetY = EnemyActorLogic::HitOffsetY(Runtime, Self);
				HitTestLogic::DefineHitVolume(Runtime,
					HitTest,
					Self,
					HitX,
					HitY,
					HitElevation,
					AttackRules::EnemyPattern22Action2HalfWidth,
					HitOffsetY,
					AttackRules::EnemyPattern22Action2VerticalRadius,
					EnemyActorLogic::AttackPower(Runtime, Self),
					0,
					0,
					0,
					0,
					0,
					AttackRules::EnemyPattern22Action2Knockback,
					0,
					AttackRules::EnemyPattern22Action2ReactionTicks,
					0);
				EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);
				return;
			}

			const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(
				Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
			const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(
				Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));

			if (GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern22Action2ExclusiveMax) == 0)
			{
				TeleportX = IntMath::Add(WidgetScreenX2,
					IntMath::Add(AttackRules::EnemyPattern22TeleportDistance,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::EnemyPattern22Action2TotalMinimum,
							RandomRanges::EnemyPattern22Action2TotalMaximum)));
			}
			else
			{
				TeleportX = IntMath::Subtract(WidgetScreenX2,
					IntMath::Add(AttackRules::EnemyPattern22TeleportDistance,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::EnemyPattern22Action2TotalMinimum,
							RandomRanges::EnemyPattern22Action2TotalMaximum)));
			}

			WidgetLogic::MoveTo(Runtime, Self, TeleportX, WidgetScreenY2);
			const GameValue ParentGroup2 = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue BossDeath2 = Runtime.New(Kind::BossDeath);
			const GameValue WidgetScreenX3 = Behavior::WidgetScreenX(Runtime, Self);
			BossDeathLogic::SpawnBossRemains(
				Runtime, BossDeath2, Self, WidgetScreenX3, Behavior::WidgetScreenY(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup2, BossDeath2);
			WidgetLogic::SetDrawEnabled(Runtime, Self, 1);

			if (Behavior::WidgetScreenX(Runtime, Self) == WidgetScreenX2)
			{
				return;
			}

			if (Behavior::WidgetScreenX(Runtime, Self) > WidgetScreenX2)
			{
				BattleSpriteLogic::ChangeTransform(Runtime, Self, 2, 0);
				return;
			}

			BattleSpriteLogic::ChangeTransform(Runtime, Self, 0, 0);
			return;
		}
		case 5:
		{
			if (FrameIndex != 9)
			{
				return;
			}

			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::EnemyPattern22Action5FacingOffset
				: AttackRules::EnemyPattern22Action5FacingOffset;

			for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
			{
				const GameValue BossSpark = Runtime.New(Kind::BossSpark);
				const GameValue EffectX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue Transform2 = AnimatedSpriteLogic::GetTransform(Runtime, Self);
				const GameValue FacingAngle = BattleSpriteLogic::FacingAngle(Runtime, Self);
				BossSparkLogic::SpawnBossSpark(Runtime,
					BossSpark,
					Self,
					EffectX,
					ScreenY,
					Transform2,
					IntMath::Add(FacingAngle,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::EnemyPattern22Action5ScreenYMinimum,
							RandomRanges::EnemyPattern22Action5ScreenYMaximum)));
				BattleSpriteLogic::SetHitFlashTicks(
					Runtime, BossSpark, IntMath::Multiply(Index, Timing::BossSparkSpacingTicks));
				BattleSpriteLogic::SetRemainingTicks(
					Runtime, BossSpark, IntMath::Multiply(Index, Timing::BossSparkSpacingTicks));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossSpark);
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern22Logic::SpawnEnemyPattern22(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnEnemy(Runtime, Self, Combat, 22, AnimationVariant, 3, 0);
	Runtime.Field(Self, FieldId::EnemyPattern22AttackStep) = 0;
}

void EnemyPattern22Logic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanStartAttack(Runtime, Self) == 0)
	{
		return;
	}

	if (GameRandomLogic::NextBelow(Runtime, RandomRanges::EnemyPattern22StartAttackExclusiveMax) == 0)
	{
		Runtime.Field(Self, FieldId::EnemyPattern22AttackStep) = AttackRules::EnemyPattern22RepeatCount;
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
}

GameValue EnemyPattern23Logic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern23FireResistance;
}

GameValue EnemyPattern23Logic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern23IceResistance;
}

GameValue EnemyPattern23Logic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return EnemyResistances::EnemyPattern23LightningResistance;
}

void EnemyPattern23Logic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 6:
		{
			Runtime.Field(Self, FieldId::EnemyPattern23ActionCount) = GameRandomLogic::NextInRange(Runtime,
				RandomRanges::EnemyPattern23Action6EndActionCountMinimum,
				RandomRanges::EnemyPattern23Action6EndActionCountMaximum);
			const GameValue ScreenX = Behavior::WidgetScreenX(
				Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
			const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
				GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyPattern23Action6EndScreenXMinimum,
					RandomRanges::EnemyPattern23Action6EndScreenXMaximum));
			WidgetLogic::MoveTo(Runtime,
				Self,
				AdjustedScreenX,
				GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyPattern23Action6EndScreenXMinimumStep2,
					IntMath::Subtract(WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
						AttackRules::EnemyPattern23Action6EndHeightInset)));
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 7);
			return;
		}
		case 7:
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			EnemyActorLogic::ChooseDirection(Runtime, Self, 0);
			return;
		}
		default:
		{
			EnemyActorLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

bool EnemyPattern23Logic::OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Attacker);
	BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern23OnDamageHitFlashTicks);
	Runtime.Field(Self, FieldId::EnemyPattern23DamageReceived) = 1;
	return true;
}

void EnemyPattern23Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 1)
			{
				Runtime.Field(Self, FieldId::EnemyPattern23AttackStep) = GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyPattern23Action2AttackStepMinimum,
					RandomRanges::EnemyPattern23Action2AttackStepMaximum);
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern23Action2HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex == 3)
			{
				Runtime.Field(Self, FieldId::EnemyPattern23DamageReceived) = 0;
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue ScreenX2 = Behavior::WidgetScreenX(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
				const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));

				if (Behavior::WidgetScreenX(Runtime, Self) == ScreenX2)
				{
					return;
				}

				if (Behavior::WidgetScreenX(Runtime, Self) > ScreenX2)
				{
					BattleSpriteLogic::ChangeTransform(Runtime, Self, 2, 0);
				}
				else
				{
					BattleSpriteLogic::ChangeTransform(Runtime, Self, 0, 0);
				}

				CombatantLogic::ApplyKnockback(Runtime,
					Self,
					AttackRules::EnemyPattern23RecoilSpeed,
					GameRandomLogic::DirectionDegrees(Runtime, ScreenX, ScreenY, ScreenX2, WidgetScreenY2),
					AttackRules::EnemyPattern23RecoilDeceleration);
				return;
			}

			if (FrameIndex < 4 || FrameIndex > 6)
			{
				if (FrameIndex != 7)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::EnemyPattern23AttackStep) <= 0)
				{
					return;
				}

				Runtime.Field(Self, FieldId::EnemyPattern23AttackStep) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyPattern23AttackStep), 1);
				AnimatedSpriteLogic::SeekFrame(Runtime, Self, 2);
				return;
			}

			if (Runtime.Field(Self, FieldId::EnemyPattern23DamageReceived) != 0)
			{
				return;
			}

			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::EnemyPattern23Action2FacingOffset
				: AttackRules::EnemyPattern23Action2FacingOffset;
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue WidgetScreenY3 = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation = IntMath::Add(
				BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern23Action2ElevationOffset);
			const GameValue HitOffsetY = EnemyActorLogic::HitOffsetY(Runtime, Self);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Self,
				HitX,
				WidgetScreenY3,
				HitElevation,
				AttackRules::EnemyPattern23Action2HalfWidth,
				HitOffsetY,
				AttackRules::EnemyPattern23Action2VerticalRadius,
				EnemyActorLogic::AttackPower(Runtime, Self),
				0,
				0,
				0,
				0,
				0,
				AttackRules::EnemyPattern23Action2Knockback,
				AttackRules::EnemyPattern23Action2LaunchSpeed,
				AttackRules::EnemyPattern23Action2ReactionTicks,
				0);
			EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);
			return;
		}
		case 5:
		{
			if (FrameIndex != 12)
			{
				return;
			}

			const GameValue ScreenX = Behavior::WidgetScreenX(
				Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
			const GameValue ScreenY = Behavior::WidgetScreenY(
				Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
			const GameValue BossFlameTrail = Runtime.New(Kind::BossFlameTrail);
			const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
				GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyPattern23Action5ScreenXMinimum,
					RandomRanges::EnemyPattern23Action5ScreenXMaximum));
			BossFlameTrailLogic::SpawnBossFlameTrail(Runtime,
				BossFlameTrail,
				Self,
				AdjustedScreenX,
				ScreenY,
				GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyPattern23Action5ScreenXMinimumStep2,
					RandomRanges::EnemyPattern23Action5ScreenXMaximumStep2));
			Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossFlameTrail);
			return;
		}
		case 7:
		{
			if (FrameIndex == 1)
			{
				const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2 ? 0 : 2;
				BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
			}

			if (FrameIndex != 8)
			{
				if (FrameIndex != 10)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::EnemyPattern23ActionCount) <= 0)
				{
					return;
				}

				Runtime.Field(Self, FieldId::EnemyPattern23ActionCount) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyPattern23ActionCount), 1);
				const GameValue ScreenX = Behavior::WidgetScreenX(
					Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern23Action7ScreenXMinimum,
						RandomRanges::EnemyPattern23Action7ScreenXMaximum));
				WidgetLogic::MoveTo(Runtime,
					Self,
					AdjustedScreenX,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern23Action7ScreenXMinimumStep2,
						IntMath::Subtract(WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
							AttackRules::EnemyPattern23Action7HeightInset)));
				AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
				return;
			}

			const GameValue ScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue HitElevation = IntMath::Add(
				BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern23Action7ElevationOffset);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Self,
				ScreenX2,
				HitY,
				HitElevation,
				AttackRules::EnemyPattern23Action7HalfWidth,
				AttackRules::EnemyPattern23Action7LaneRadius,
				AttackRules::EnemyPattern23Action7VerticalRadius,
				EnemyActorLogic::AttackPower(Runtime, Self),
				0,
				0,
				0,
				0,
				0,
				AttackRules::EnemyPattern23Action7Knockback,
				AttackRules::EnemyPattern23Action7LaunchSpeed,
				AttackRules::EnemyPattern23Action7ReactionTicks,
				0);
			EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);
			const GameValue EnemyLayer =
				CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			const GameValue BlastProjectile = Runtime.New(Kind::BlastProjectile);
			const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
			BlastProjectileLogic::SpawnBlastProjectile(
				Runtime, BlastProjectile, Self, WidgetScreenX2, Behavior::WidgetScreenY(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, BlastProjectile);
			SceneLogic::StartShake(
				Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::EnemyPattern23Action7, 1);

			for (GameValue Index = 0; Index < 8; Index = IntMath::Add(Index, 1))
			{
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue RockEffect = Runtime.New(Kind::RockEffect);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX2,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern23Action7ScreenXMinimumStep3,
						RandomRanges::EnemyPattern23Action7ScreenXMaximumStep2));
				const GameValue AdjustedScreenY = IntMath::Add(HitY,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern23Action7ScreenYMinimum,
						RandomRanges::EnemyPattern23Action7ScreenYMaximum));
				RockEffectLogic::SpawnRockEffect(Runtime,
					RockEffect,
					Self,
					AdjustedScreenX,
					AdjustedScreenY,
					0,
					0,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern23Action7ScreenXMinimumStep4,
						RandomRanges::EnemyPattern23Action7ScreenXMaximumStep3));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, RockEffect);
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern23Logic::SpawnEnemyPattern23(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnEnemy(Runtime, Self, Combat, 23, AnimationVariant, 3, 0);
}

void EnemyPattern23Logic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanStartAttack(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue ActionRoll = GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent);

	if (ActionRoll < CombatRules::BossOpeningChance)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	if (ActionRoll < CombatRules::BossSecondActionThreshold)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 6);
}

void EnemyPattern3Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 0)
			{
				if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
				{
					return;
				}

				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern3Action2HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex == 1)
			{
				CombatantLogic::ApplyKnockback(Runtime,
					Self,
					AttackRules::EnemyPattern3PushSpeed,
					BattleSpriteLogic::FacingAngle(Runtime, Self),
					AttackRules::EnemyPattern3PushDeceleration);
				return;
			}

			if (FrameIndex != 2)
			{
				if (FrameIndex != 5)
				{
					return;
				}

				if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::EnemyPattern3AttackStep) <= 0)
				{
					return;
				}

				AnimatedSpriteLogic::SeekFrame(Runtime, Self, 1);
				Runtime.Field(Self, FieldId::EnemyPattern3AttackStep) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyPattern3AttackStep), 1);
				return;
			}

			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::EnemyPattern3Action2FacingOffset
				: AttackRules::EnemyPattern3Action2FacingOffset;
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation = IntMath::Add(
				BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::EnemyPattern3Action2ElevationOffset);
			const GameValue HitOffsetY = EnemyActorLogic::HitOffsetY(Runtime, Self);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Self,
				HitX,
				HitY,
				HitElevation,
				AttackRules::EnemyPattern3Action2HalfWidth,
				HitOffsetY,
				AttackRules::EnemyPattern3Action2VerticalRadius,
				EnemyActorLogic::AttackPower(Runtime, Self),
				0,
				0,
				0,
				0,
				0,
				AttackRules::EnemyPattern3Action2Knockback,
				0,
				AttackRules::EnemyPattern3Action2ReactionTicks,
				0);
			EnemyActorLogic::ProcessHit(Runtime, Self, HitTest);
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern3Logic::SpawnEnemyPattern3(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue DefinitionIndex,
	GameValue AnimationVariant,
	GameValue,
	GameValue RankIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnRankedEnemy(Runtime, Self, Combat, DefinitionIndex, AnimationVariant, RankIndex);
}

void EnemyPattern3Logic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::StartAttack(Runtime, Self);

	if ((EnemyActorLogic::IsBossRank(Runtime, Self) == 0) && (EnemyActorLogic::IsEliteRank(Runtime, Self) == 0))
	{
		return;
	}

	Runtime.Field(Self, FieldId::EnemyPattern3AttackStep) = GameRandomLogic::NextInRange(Runtime,
		RandomRanges::EnemyPattern3StartAttackAttackStepMinimum,
		RandomRanges::EnemyPattern3StartAttackAttackStepMaximum);
}

void EnemyPattern6Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 1)
			{
				if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
				{
					return;
				}

				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				return;
			}

			if (FrameIndex != 12 && FrameIndex != 13)
			{
				return;
			}

			if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
			{
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue OrbProjectile = Runtime.New(Kind::OrbProjectile);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern6Action2ScreenYMinimum,
						RandomRanges::EnemyPattern6Action2ScreenYMaximum));
				const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self);
				OrbProjectileLogic::SpawnOrbProjectile(Runtime,
					OrbProjectile,
					Self,
					ScreenX,
					AdjustedScreenY,
					AttackRules::EnemyOrbElevation,
					Transform,
					BattleSpriteLogic::FacingAngle(Runtime, Self));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, OrbProjectile);
				return;
			}

			Runtime.Static(Kind::ChainedOrb, Shared::ChainedOrbChainActive) = 1;

			for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
			{
				const GameValue ChainedOrb = Runtime.New(Kind::ChainedOrb);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::EnemyPattern6Action2ScreenYMinimum,
						RandomRanges::EnemyPattern6Action2ScreenYMaximum));
				const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self);
				const GameValue FirstOrbAngle = IntMath::Subtract(
					BattleSpriteLogic::FacingAngle(Runtime, Self), AttackRules::EnemyOrbSpreadDegrees);
				ChainedOrbLogic::SpawnChainedOrb(Runtime,
					ChainedOrb,
					Self,
					ScreenX,
					AdjustedScreenY,
					AttackRules::EnemyOrbElevation,
					Transform,
					IntMath::Add(FirstOrbAngle, IntMath::Multiply(Index, AttackRules::EnemyOrbSpreadDegrees)));
				BattleSpriteLogic::SetHitFlashTicks(Runtime, ChainedOrb, Index);
				BattleSpriteLogic::SetRemainingTicks(Runtime, ChainedOrb, Index);
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), ChainedOrb);
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern6Logic::SpawnEnemyPattern6(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue DefinitionIndex,
	GameValue AnimationVariant,
	GameValue,
	GameValue RankIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnRankedEnemy(Runtime, Self, Combat, DefinitionIndex, AnimationVariant, RankIndex);
}

void EnemyPattern9Logic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 0)
			{
				if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
				{
					return;
				}

				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::EnemyPattern9Action2HitFlashTicks);
				const GameValue EffectLayer =
					CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				const GameValue EnemySpawn = Runtime.New(Kind::EnemySpawn);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX, EnemyActorLogic::AttackOffsetX(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				EnemySpawnLogic::SpawnEnemySpawn(Runtime,
					EnemySpawn,
					Self,
					AdjustedScreenX,
					IntMath::Add(ScreenY, EnemyActorLogic::AttackOffsetY(Runtime, Self)));
				Behavior::WidgetGroupAddChild(Runtime, EffectLayer, EnemySpawn);
				Runtime.Field(Self, FieldId::EnemyPattern9AttackStep) = GameRandomLogic::NextInRange(Runtime,
					RandomRanges::EnemyPattern9Action2AttackStepMinimum,
					RandomRanges::EnemyPattern9Action2AttackStepMaximum);
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			if (EnemyActorLogic::IsBossRank(Runtime, Self) == 0 && EnemyActorLogic::IsEliteRank(Runtime, Self) == 0)
			{
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue EnemyArrow = Runtime.New(Kind::EnemyArrow);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self);
				EnemyArrowLogic::SpawnEnemyArrow(Runtime,
					EnemyArrow,
					Self,
					ScreenX,
					ScreenY,
					Transform,
					AttackRules::EnemyArrowSpeed,
					EnemyActorLogic::AttackPower(Runtime, Self));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, EnemyArrow);
				return;
			}

			const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(
				Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));

			if (WidgetScreenX2 > Behavior::WidgetScreenX(Runtime, Self))
			{
				BattleSpriteLogic::ChangeTransform(Runtime, Self, 0, 0);
			}
			else
			{
				BattleSpriteLogic::ChangeTransform(Runtime, Self, 2, 0);
			}

			const GameValue ParentGroup2 = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue EnemyArrow2 = Runtime.New(Kind::EnemyArrow);
			const GameValue WidgetScreenX3 = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue Transform2 = AnimatedSpriteLogic::GetTransform(Runtime, Self);
			EnemyArrowLogic::SpawnEnemyArrow(Runtime,
				EnemyArrow2,
				Self,
				WidgetScreenX3,
				WidgetScreenY2,
				Transform2,
				AttackRules::AimedEnemyArrowSpeed,
				EnemyActorLogic::AttackPower(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup2, EnemyArrow2);

			if (Runtime.Field(Self, FieldId::EnemyPattern9AttackStep) <= 0)
			{
				return;
			}

			AnimatedSpriteLogic::SeekFrame(Runtime, Self, 2);
			Runtime.Field(Self, FieldId::EnemyPattern9AttackStep) =
				IntMath::Subtract(Runtime.Field(Self, FieldId::EnemyPattern9AttackStep), 1);
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnemyPattern9Logic::SpawnEnemyPattern9(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue DefinitionIndex,
	GameValue AnimationVariant,
	GameValue,
	GameValue RankIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::SpawnRankedEnemy(Runtime, Self, Combat, DefinitionIndex, AnimationVariant, RankIndex);
}
