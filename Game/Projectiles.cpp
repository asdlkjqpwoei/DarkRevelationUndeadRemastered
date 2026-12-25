#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void BlastProjectileLogic::SpawnBlastProjectile(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetBZMAXXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 1);
}

void BossBoltLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

bool BossBoltLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	AttackEffectLogic::ClearActive(Runtime, Self);
	return true;
}

void BossBoltLogic::SpawnBossBolt(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBoss5Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
}

void BossBoltLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetScreenX(Runtime, Self) >= 0)
	{
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);

		if (ScreenX <= WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)) &&
			Behavior::WidgetScreenY(Runtime, Self) >= -12)
		{
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

			if (ScreenY <= IntMath::Add(WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
							   LayoutRules::BossBoltTickHeightOffset))
			{
				BattleSpriteLogic::Tick(Runtime, Self);
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue SmokeEffect = Runtime.New(Kind::SmokeEffect);
				const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(WidgetScreenX2,
					GameRandomLogic::NextInRange(
						Runtime, RandomRanges::BossBoltTickScreenXMinimum, RandomRanges::BossBoltTickScreenXMaximum));
				const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
				SmokeEffectLogic::SpawnImpactSmoke(Runtime,
					SmokeEffect,
					Source,
					AdjustedScreenX,
					IntMath::Add(WidgetScreenY2,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::BossBoltTickScreenXMinimum,
							RandomRanges::BossBoltTickScreenXMaximum)));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SmokeEffect);
				const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
					? -AttackRules::BossBoltTickFacingOffset
					: AttackRules::BossBoltTickFacingOffset;
				WidgetLogic::MoveBy(Runtime, Self, FacingOffsetX, 0);
				const GameValue HitTest = Runtime.New(Kind::HitTest);
				const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
				const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue HitElevation = IntMath::Add(
					BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::BossBoltTickElevationOffset);
				HitTestLogic::DefineHitVolume(Runtime,
					HitTest,
					Source2,
					HitX,
					HitY,
					HitElevation,
					AttackRules::BossBoltTickHalfWidth,
					AttackRules::BossBoltTickLaneRadius,
					AttackRules::BossBoltTickVerticalRadius,
					0,
					0,
					LongMath::ShiftRight(
						Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)), 1),
					0,
					0,
					0,
					AttackRules::BossBoltTickKnockback,
					AttackRules::BossBoltTickLaunchSpeed,
					AttackRules::BossBoltTickReactionTicks,
					0);
				Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
				return;
			}
		}
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void BossFlameLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 5)
	{
		return;
	}

	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 8), 0);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source, Kind::HeroActor);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = IntMath::Add(
		BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::BossFlameOnFrameChangedElevationOffset);
	const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source2, Kind::HeroActor);
	AreaAttackLogic::ResolveHits(Runtime,
		Self,
		HeroActorLogic::BuildElementalHit(Runtime,
			Source,
			ScreenX,
			ScreenY,
			HitElevation,
			AttackRules::BossFlameOnFrameChangedHalfWidth,
			AttackRules::BossFlameOnFrameChangedLaneRadius,
			AttackRules::BossFlameOnFrameChangedVerticalRadius,
			0,
			0,
			CombatantLogic::ScaleByPercent(Runtime, Source2, ValueAtLevel),
			0,
			AttackRules::BossFlameOnFrameChangedLaunchSpeed,
			AttackRules::BossFlameOnFrameChangedReactionTicks,
			0));

	if (Runtime.Field(Self, FieldId::BossFlameFlameStep) <= 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::BossFlameFlameStep) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::BossFlameFlameStep), 1);
	const GameValue BossFlame = Runtime.New(Kind::BossFlame);
	const GameValue Source3 = ActorEffectLogic::GetSource(Runtime, Self);
	BossFlameLogic::SpawnBossFlame(Runtime, BossFlame, Source3, Runtime.Field(Self, FieldId::BossFlameFlameStep));
	Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossFlame);
}

bool BossFlameLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return false;
}

void BossFlameLogic::SpawnBossFlame(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue RemainingStrikes)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBoss63Xma));
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Combatant);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::BossFlameSpawnScreenXMinimum, RandomRanges::BossFlameSpawnScreenXMaximum));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Combatant);
	WidgetLogic::MoveTo(Runtime,
		Self,
		AdjustedScreenX,
		IntMath::Add(ScreenY,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::BossFlameSpawnScreenXMinimumStep2,
				RandomRanges::BossFlameSpawnScreenXMaximumStep2)));
	Runtime.Field(Self, FieldId::BossFlameFlameStep) = RemainingStrikes;
}

void BossFlameTrailLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 14)
	{
		return;
	}

	SceneLogic::StartShake(
		Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::BossFlameTrailOnFrameChanged, 1);

	if (Runtime.Field(Self, FieldId::BossFlameTrailTrailIndex) > 0)
	{
		Runtime.Field(Self, FieldId::BossFlameTrailTrailIndex) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::BossFlameTrailTrailIndex), 1);
		const GameValue ScreenX = Behavior::WidgetScreenX(
			Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
		const GameValue ScreenY = Behavior::WidgetScreenY(
			Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
		const GameValue BossFlameTrail = Runtime.New(Kind::BossFlameTrail);
		const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
		const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::BossFlameTrailOnFrameChangedScreenXMinimum,
				RandomRanges::BossFlameTrailOnFrameChangedScreenXMaximum));
		BossFlameTrailLogic::SpawnBossFlameTrail(Runtime,
			BossFlameTrail,
			Source,
			AdjustedScreenX,
			ScreenY,
			Runtime.Field(Self, FieldId::BossFlameTrailTrailIndex));
		Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossFlameTrail);

		for (GameValue Index = 0; Index < 8; Index = IntMath::Add(Index, 1))
		{
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue SmokeEffect = Runtime.New(Kind::SmokeEffect);
			const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
			const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue AdjustedScreenX2 = IntMath::Add(WidgetScreenX2,
				GameRandomLogic::NextInRange(Runtime,
					RandomRanges::BossFlameTrailOnFrameChangedScreenXMinimum,
					RandomRanges::BossFlameTrailOnFrameChangedScreenXMaximum));
			const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue AdjustedScreenY = IntMath::Add(WidgetScreenY2,
				GameRandomLogic::NextInRange(Runtime,
					RandomRanges::BossFlameTrailOnFrameChangedScreenYMinimum,
					RandomRanges::BossFlameTrailOnFrameChangedScreenYMaximum));
			SmokeEffectLogic::SpawnGroundSmoke(Runtime,
				SmokeEffect,
				Source2,
				AdjustedScreenX2,
				AdjustedScreenY,
				LayoutRules::BossFlameTrailOnFrameChangedSpawnGroundSmokeOriginX,
				GameRandomLogic::NextBelow(Runtime, RandomRanges::BossFlameTrailOnFrameChangedScreenXExclusiveMax));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SmokeEffect);
		}
	}

	const GameValue HitTest = Runtime.New(Kind::HitTest);
	const GameValue Source3 = ActorEffectLogic::GetSource(Runtime, Self);
	const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = IntMath::Add(
		BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::BossFlameTrailOnFrameChangedElevationOffset);
	HitTestLogic::DefineHitVolume(Runtime,
		HitTest,
		Source3,
		HitX,
		HitY,
		HitElevation,
		AttackRules::BossFlameTrailOnFrameChangedHalfWidth,
		AttackRules::BossFlameTrailOnFrameChangedLaneRadius,
		AttackRules::BossFlameTrailOnFrameChangedVerticalRadius,
		0,
		0,
		0,
		LongMath::ShiftRight(Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)), 1),
		0,
		0,
		AttackRules::BossFlameTrailOnFrameChangedKnockback,
		0,
		AttackRules::BossFlameTrailOnFrameChangedReactionTicks,
		0);
	Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
}

bool BossFlameTrailLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return true;
}

void BossFlameTrailLogic::SpawnBossFlameTrail(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue TrailIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBoss62aXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	Runtime.Field(Self, FieldId::BossFlameTrailTrailIndex) = TrailIndex;
}

void BossOrbLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

bool BossOrbLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	AttackEffectLogic::ClearActive(Runtime, Self);
	return true;
}

void BossOrbLogic::SpawnBossOrb(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBoss5Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
}

void BossOrbLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetScreenX(Runtime, Self) >= 0)
	{
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);

		if (ScreenX <= WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)) &&
			Behavior::WidgetScreenY(Runtime, Self) >= 0)
		{
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

			if (ScreenY <= WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)))
			{
				BattleSpriteLogic::Tick(Runtime, Self);
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue SmokeEffect = Runtime.New(Kind::SmokeEffect);
				const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(WidgetScreenX2,
					GameRandomLogic::NextInRange(
						Runtime, RandomRanges::BossOrbTickScreenXMinimum, RandomRanges::BossOrbTickScreenXMaximum));
				const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
				SmokeEffectLogic::SpawnImpactSmoke(Runtime,
					SmokeEffect,
					Source,
					AdjustedScreenX,
					IntMath::Add(WidgetScreenY2,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::BossOrbTickScreenXMinimum,
							RandomRanges::BossOrbTickScreenXMaximum)));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SmokeEffect);
				const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
					? -AttackRules::BossOrbTickFacingOffset
					: AttackRules::BossOrbTickFacingOffset;
				WidgetLogic::MoveBy(Runtime, Self, FacingOffsetX, 0);
				const GameValue HitTest = Runtime.New(Kind::HitTest);
				const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
				const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue HitElevation = IntMath::Add(
					BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::BossOrbTickElevationOffset);
				HitTestLogic::DefineHitVolume(Runtime,
					HitTest,
					Source2,
					HitX,
					HitY,
					HitElevation,
					AttackRules::BossOrbTickHalfWidth,
					AttackRules::BossOrbTickLaneRadius,
					AttackRules::BossOrbTickVerticalRadius,
					Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)),
					0,
					0,
					0,
					0,
					0,
					AttackRules::BossOrbTickKnockback,
					AttackRules::BossOrbTickLaunchSpeed,
					AttackRules::BossOrbTickReactionTicks,
					0);
				Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
				return;
			}
		}
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void BossShotLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY);
	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, LayoutRules::BossShotDrawScreenXInset);
	DrawingContextLogic::FillArc(Runtime,
		Context,
		AdjustedScreenX,
		IntMath::Subtract(ScreenY, LayoutRules::BossShotDrawScreenYInset),
		LayoutRules::BossShotShadowWidth,
		LayoutRules::BossShotShadowHeight);
	BattleSpriteLogic::Draw(Runtime, Self, Context);
}

void BossShotLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::OnActionFinished(Runtime, Self);

	if (Runtime.Field(Self, FieldId::BossShotShotStep) <= 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::BossShotShotStep) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::BossShotShotStep), 1);
	const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
	const GameValue BossShot = Runtime.New(Kind::BossShot);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	BossShotLogic::SpawnBossShot(Runtime, BossShot, Source, Runtime.Field(Self, FieldId::BossShotShotStep));
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup, BossShot);
}

void BossShotLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 15)
	{
		return;
	}

	GameValue Total = 0;

	if (AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0)
	{
		Total = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::BossShotOnFrameChangedTotalOffset);
	}
	else
	{
		Total =
			IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::BossShotOnFrameChangedTotalInset);
	}

	const GameValue HitTest = Runtime.New(Kind::HitTest);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
	HitTestLogic::DefineHitVolume(Runtime,
		HitTest,
		Source,
		Total,
		HitY,
		HitElevation,
		AttackRules::BossShotOnFrameChangedHalfWidth,
		AttackRules::BossShotOnFrameChangedLaneRadius,
		AttackRules::BossShotOnFrameChangedVerticalRadius,
		0,
		Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)),
		0,
		0,
		0,
		0,
		AttackRules::BossShotOnFrameChangedKnockback,
		0,
		AttackRules::BossShotOnFrameChangedReactionTicks,
		0);
	Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
}

bool BossShotLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::BossShotOnHitHitFlashTicks);
	return true;
}

void BossShotLogic::SpawnBossShot(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue ShotStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBoss4Xma));
	const GameValue ScreenX =
		Behavior::WidgetScreenX(Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
	const GameValue ScreenY =
		Behavior::WidgetScreenY(Runtime, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
	const GameValue SpawnSide = GameRandomLogic::NextBelow(Runtime, RandomRanges::BossShotSpawnExclusiveMax) == 0;

	if (SpawnSide != 0)
	{
		const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, LayoutRules::BossShotSpawnScreenXInset);
		WidgetLogic::MoveTo(Runtime,
			Self,
			AdjustedScreenX,
			IntMath::Add(ScreenY,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::BossShotSpawnScreenXMinimum, RandomRanges::BossShotSpawnScreenXMaximum)));
	}
	else
	{
		const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::BossShotSpawnScreenXOffset);
		WidgetLogic::MoveTo(Runtime,
			Self,
			AdjustedScreenX,
			IntMath::Add(ScreenY,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::BossShotSpawnScreenXMinimum, RandomRanges::BossShotSpawnScreenXMaximum)));
	}

	BattleSpriteLogic::SetElevation(Runtime,
		Self,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::BossShotSpawnElevationMinimum, RandomRanges::BossShotSpawnElevationMaximum));
	const GameValue Facing = SpawnSide != 0 ? 0 : 2;
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	Runtime.Field(Self, FieldId::BossShotShotStep) = ShotStep;
}

void BossSparkLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

bool BossSparkLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return true;
}

void BossSparkLogic::SpawnBossSpark(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Facing,
	GameValue OriginX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBoss5Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	Runtime.Field(Self, FieldId::BossSparkOriginX) = OriginX;
	Runtime.Field(Self, FieldId::BossSparkOriginY) = 0;
	Runtime.Field(Self, FieldId::BossSparkTargetX) = SpawnX;
	Runtime.Field(Self, FieldId::BossSparkTargetY) = SpawnY;
}

void BossSparkLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetScreenX(Runtime, Self) >= 0)
	{
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);

		if (ScreenX <= WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)) &&
			Behavior::WidgetScreenY(Runtime, Self) >= 0)
		{
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

			if (ScreenY <= WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self)))
			{
				BattleSpriteLogic::Tick(Runtime, Self);
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue SmokeEffect = Runtime.New(Kind::SmokeEffect);
				const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(WidgetScreenX2,
					GameRandomLogic::NextInRange(
						Runtime, RandomRanges::BossSparkTickScreenXMinimum, RandomRanges::BossSparkTickScreenXMaximum));
				const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
				SmokeEffectLogic::SpawnImpactSmoke(Runtime,
					SmokeEffect,
					Source,
					AdjustedScreenX,
					IntMath::Add(WidgetScreenY2,
						GameRandomLogic::NextInRange(Runtime,
							RandomRanges::BossSparkTickScreenXMinimum,
							RandomRanges::BossSparkTickScreenXMaximum)));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SmokeEffect);
				const GameValue TargetX = Runtime.Field(Self, FieldId::BossSparkTargetX);
				const GameValue OriginY = Runtime.Field(Self, FieldId::BossSparkOriginY);
				const GameValue AdjustedTargetX = IntMath::Add(TargetX,
					IntMath::ShiftRight(
						IntMath::Multiply(
							OriginY, GameRandomLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::BossSparkOriginX))),
						10));
				const GameValue TargetY = Runtime.Field(Self, FieldId::BossSparkTargetY);
				const GameValue OriginY2 = Runtime.Field(Self, FieldId::BossSparkOriginY);
				WidgetLogic::MoveTo(Runtime,
					Self,
					AdjustedTargetX,
					IntMath::Add(TargetY,
						IntMath::ShiftRight(
							IntMath::Multiply(OriginY2,
								GameRandomLogic::Sine(Runtime, Runtime.Field(Self, FieldId::BossSparkOriginX))),
							10)));
				Runtime.Field(Self, FieldId::BossSparkOriginY) = IntMath::Add(
					Runtime.Field(Self, FieldId::BossSparkOriginY), LayoutRules::BossSparkTickOriginYOffset);
				const GameValue HitTest = Runtime.New(Kind::HitTest);
				const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
				const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue HitElevation = IntMath::Add(
					BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::BossSparkTickElevationOffset);
				HitTestLogic::DefineHitVolume(Runtime,
					HitTest,
					Source2,
					HitX,
					HitY,
					HitElevation,
					AttackRules::BossSparkTickHalfWidth,
					AttackRules::BossSparkTickLaneRadius,
					AttackRules::BossSparkTickVerticalRadius,
					LongMath::ShiftRight(
						Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)), 1),
					0,
					0,
					0,
					0,
					0,
					AttackRules::BossSparkTickKnockback,
					AttackRules::BossSparkTickLaunchSpeed,
					AttackRules::BossSparkTickReactionTicks,
					0);
				Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
				return;
			}
		}
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void BossStrikeLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			BossStrikeLogic::StartAction(Runtime, Self, 1);
			return;
		}
		case 1:
		{
			BossStrikeLogic::StartAction(Runtime, Self, 2);
			return;
		}
		default:
		{
			ActorEffectLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

void BossStrikeLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) != 1)
	{
		return;
	}

	const GameValue ActorEffect = Runtime.New(Kind::ActorEffect);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	const GameValue Text = Runtime.Intern(GameResource::AssetEffectBoss3Xma);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
		GameRandomLogic::NextInRange(Runtime,
			RandomRanges::BossStrikeOnFrameChangedScreenXMinimum,
			RandomRanges::BossStrikeOnFrameChangedScreenXMaximum));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
		GameRandomLogic::NextInRange(Runtime,
			RandomRanges::BossStrikeOnFrameChangedScreenYMinimum,
			RandomRanges::BossStrikeOnFrameChangedScreenYMaximum));
	ActorEffectLogic::SpawnActorEffect(Runtime,
		ActorEffect,
		Source,
		Text,
		AdjustedScreenX,
		AdjustedScreenY,
		8,
		3,
		AnimatedSpriteLogic::GetTransform(Runtime, ActorEffectLogic::GetSource(Runtime, Self)));
	Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), ActorEffect);
	const GameValue HitTest = Runtime.New(Kind::HitTest);
	const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
	const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
	HitTestLogic::DefineHitVolume(Runtime,
		HitTest,
		Source2,
		HitX,
		HitY,
		HitElevation,
		AttackRules::BossStrikeOnFrameChangedHalfWidth,
		AttackRules::BossStrikeOnFrameChangedLaneRadius,
		AttackRules::BossStrikeOnFrameChangedVerticalRadius,
		0,
		LongMath::ShiftRight(Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)), 1),
		0,
		0,
		0,
		0,
		AttackRules::BossStrikeOnFrameChangedKnockback,
		0,
		AttackRules::BossStrikeOnFrameChangedReactionTicks,
		0);
	Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
}

void BossStrikeLogic::SpawnBossStrike(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBoss3Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
}

void BossStrikeLogic::StartAction(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::StartAction(Runtime, Self, Action);

	if (Action != 1)
	{
		return;
	}

	BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::BossStrikeStartActionHitFlashTicks);
}

void BossVolleyLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) != 1)
	{
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		Scope.FollowWidget(Self, Context, ScreenX, ScreenY);
		DrawingContextLogic::SetColor(Runtime, Context, 0);
		const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, LayoutRules::BossVolleyDrawScreenXInset);
		DrawingContextLogic::FillArc(Runtime,
			Context,
			AdjustedScreenX,
			IntMath::Subtract(ScreenY, LayoutRules::BossVolleyDrawScreenYInset),
			LayoutRules::BossVolleyShadowWidth,
			LayoutRules::BossVolleyShadowHeight);
	}

	BattleSpriteLogic::Draw(Runtime, Self, Context);
}

void BossVolleyLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 1)
	{
		ActorEffectLogic::OnActionFinished(Runtime, Self);
		return;
	}

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

void BossVolleyLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) != 1)
	{
		return;
	}

	if (FrameIndex != 2)
	{
		return;
	}

	const GameValue HitTest = Runtime.New(Kind::HitTest);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
	HitTestLogic::DefineHitVolume(Runtime,
		HitTest,
		Source,
		HitX,
		HitY,
		HitElevation,
		AttackRules::BossVolleyOnFrameChangedHalfWidth,
		AttackRules::BossVolleyOnFrameChangedLaneRadius,
		AttackRules::BossVolleyOnFrameChangedVerticalRadius,
		0,
		LongMath::ShiftRight(Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)), 1),
		0,
		0,
		0,
		0,
		AttackRules::BossVolleyOnFrameChangedKnockback,
		AttackRules::BossVolleyOnFrameChangedLaunchSpeed,
		AttackRules::BossVolleyOnFrameChangedReactionTicks,
		0);
	Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
}

bool BossVolleyLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::BossVolleyOnHitHitFlashTicks);
	return true;
}

void BossVolleyLogic::SpawnBossVolley(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBoss401Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::SetElevation(Runtime, Self, Elevation);
	Runtime.Field(Self, FieldId::BossVolleyShotIndex) = GameRandomLogic::NextInRange(
		Runtime, RandomRanges::BossVolleySpawnShotIndexMinimum, RandomRanges::BossVolleySpawnShotIndexMaximum);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
}

void BossVolleyLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) != 0)
	{
		return;
	}

	if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
	{
		const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
		BattleSpriteLogic::SetElevation(Runtime,
			Self,
			GameRandomLogic::Maximum(
				Runtime, 0, IntMath::Subtract(SpriteElevation, Runtime.Field(Self, FieldId::BossVolleyShotIndex))));
		Runtime.Field(Self, FieldId::BossVolleyShotIndex) =
			IntMath::Add(Runtime.Field(Self, FieldId::BossVolleyShotIndex), 1);
		return;
	}

	SceneLogic::StartShake(Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::BossVolleyTick, 1);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 1);
}

void ChainedOrbLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ChainedOrb, __FUNCTION__);

	Runtime.Static(Kind::ChainedOrb, Shared::ChainedOrbChainActive) = 1;
}

bool ChainedOrbLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Static(Kind::ChainedOrb, Shared::ChainedOrbChainActive) = 0;
	return OrbProjectileLogic::OnHit(Runtime, Self, Target, Damage);
}

void ChainedOrbLogic::ResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Static(Kind::ChainedOrb, Shared::ChainedOrbChainActive) == 0)
	{
		return;
	}

	EnemyProjectileLogic::ResolveHits(Runtime, Self, HitTest);
}

void ChainedOrbLogic::SpawnChainedOrb(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Elevation,
	GameValue Facing,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	OrbProjectileLogic::SpawnOrbProjectile(Runtime, Self, Combatant, SpawnX, SpawnY, Elevation, Facing, Direction);
	OrbProjectileLogic::SetMoveSpeed(Runtime, Self, AttackRules::ChainedOrbSpeed);
}

void EnemyArrowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY);
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, LayoutRules::EnemyArrowDrawScreenXInset);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		AdjustedScreenX,
		ScreenY,
		IntMath::Add(ScreenX, LayoutRules::EnemyArrowDrawScreenXOffset),
		ScreenY);
	BattleSpriteLogic::Draw(Runtime, Self, Context);
}

void EnemyArrowLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool EnemyArrowLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::SetVisible(Runtime, Self, 0);
	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return true;
}

void EnemyArrowLogic::SpawnEnemyArrow(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Facing,
	GameValue HorizontalSpeed,
	GameValue BaseDamage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetArrowCommXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::SetElevation(Runtime, Self, AttackRules::EnemyArrowInitialElevation);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	Runtime.Field(Self, FieldId::EnemyArrowDamage) = BaseDamage;
	Runtime.Field(Self, FieldId::EnemyArrowSpeed) = HorizontalSpeed;
	Runtime.Field(Self, FieldId::EnemyArrowGravity) = AttackRules::EnemyArrowGravity;
	Runtime.Field(Self, FieldId::EnemyArrowVerticalSpeed) = AttackRules::EnemyArrowVerticalSpeed;
}

void EnemyArrowLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);

	if (Behavior::WidgetScreenX(Runtime, Self) > 0)
	{
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);

		if (ScreenX < WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)))
		{
			if (Runtime.Field(Self, FieldId::EnemyArrowSpeed) == 0 ||
				BattleSpriteLogic::GetElevation(Runtime, Self) <= 0)
			{
				WidgetLogic::SetVisible(Runtime, Self, 0);
				return;
			}

			GameValue DeltaX = 0;

			if (AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2)
			{
				DeltaX = IntMath::Subtract(0, Runtime.Field(Self, FieldId::EnemyArrowSpeed));
			}
			else
			{
				DeltaX = Runtime.Field(Self, FieldId::EnemyArrowSpeed);
			}

			WidgetLogic::MoveBy(Runtime, Self, DeltaX, 0);
			const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
			BattleSpriteLogic::SetElevation(
				Runtime, Self, IntMath::Add(SpriteElevation, Runtime.Field(Self, FieldId::EnemyArrowVerticalSpeed)));
			const GameValue VerticalSpeed = Runtime.Field(Self, FieldId::EnemyArrowVerticalSpeed);
			Runtime.Field(Self, FieldId::EnemyArrowVerticalSpeed) =
				IntMath::Subtract(VerticalSpeed, Runtime.Field(Self, FieldId::EnemyArrowGravity));
			const GameValue HitTest = Runtime.New(Kind::HitTest);
			const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
			const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
			HitTestLogic::DefineHitVolume(Runtime,
				HitTest,
				Source,
				HitX,
				HitY,
				HitElevation,
				AttackRules::EnemyArrowTickHalfWidth,
				AttackRules::EnemyArrowTickLaneRadius,
				AttackRules::EnemyArrowTickVerticalRadius,
				Runtime.Field(Self, FieldId::EnemyArrowDamage),
				0,
				0,
				0,
				0,
				0,
				AttackRules::EnemyArrowTickKnockback,
				0,
				AttackRules::EnemyArrowTickReactionTicks,
				0);
			Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
			return;
		}
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void EnemyProjectileLogic::ResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AttackEffectLogic::TryHit(
		Runtime, Self, HitTest, CombatLogic::GetHero(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)));
}

void EnemyProjectileLogic::SpawnEnemyProjectile(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AttackEffectLogic::InitializeAttackEffectState(Runtime, Self, Combatant, Text);
}

void IceProjectileLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 1);
			return;
		}
		case 1:
		{
			AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
			return;
		}
		case 2:
		{
			WidgetLogic::SetVisible(Runtime, Self, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void IceProjectileLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 1:
		{
			const GameValue ValueAtLevel =
				HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 6), 1);
			const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
			Runtime.Check(Source, Kind::HeroActor);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
			const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
			Runtime.Check(Source2, Kind::HeroActor);
			AreaAttackLogic::ResolveHits(Runtime,
				Self,
				HeroActorLogic::BuildElementalHit(Runtime,
					Source,
					ScreenX,
					ScreenY,
					SpriteElevation,
					AttackRules::IceProjectileAction1HalfWidth,
					AttackRules::IceProjectileAction1LaneRadius,
					AttackRules::IceProjectileAction1VerticalRadius,
					0,
					0,
					CombatantLogic::ScaleByPercent(Runtime, Source2, ValueAtLevel),
					AttackRules::IceProjectileAction1Knockback,
					0,
					AttackRules::IceProjectileAction1ReactionTicks,
					0));
			return;
		}
		default:
		{
			return;
		}
	}
}

bool IceProjectileLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	GameValue& Hits = Runtime.Field(Self, FieldId::IceProjectileHitValue);
	Hits = std::max<GameValue>(0, Hits - 1);
	return Hits == 0;
}

void IceProjectileLogic::SpawnIceProjectile(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetFSJNL1kXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::SetElevation(Runtime, Self, AttackRules::IceProjectileInitialElevation);
	BattleSpriteLogic::FaceDirection(Runtime, Self, AnimatedSpriteLogic::GetTransform(Runtime, Combatant));
	Runtime.Field(Self, FieldId::IceProjectileOriginX) = SpawnX;
	Runtime.Field(Self, FieldId::IceProjectileOriginY) = SpawnY;
	Runtime.Field(Self, FieldId::IceProjectileDirection) = Direction;
	Runtime.Field(Self, FieldId::IceProjectileElapsedTicks) = Timing::IceProjectileSpawnElapsedTicks;
	Runtime.Field(Self, FieldId::IceProjectileRemainingTicks) = Timing::IceProjectileSpawnRemainingTicks;
	Runtime.Field(Self, FieldId::IceProjectileHitValue) =
		HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 6), 0);
}

void IceProjectileLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);
	const GameValue Action = AnimatedSpriteLogic::GetAction(Runtime, Self);

	if (Action == 2 || !Behavior::WidgetIsVisible(Runtime, Self))
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::IceProjectileHitValue) <= 0)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	// Keep the initial orbit. As the turn slows, line up with the casting lane for the outbound flight.
	GameValue& Remaining = Runtime.Field(Self, FieldId::IceProjectileRemainingTicks);

	if (Remaining > 0)
	{
		GameValue& Radius = Runtime.Field(Self, FieldId::IceProjectileElapsedTicks);
		GameValue& Angle = Runtime.Field(Self, FieldId::IceProjectileDirection);
		const GameValue X = Runtime.Field(Self, FieldId::IceProjectileOriginX) +
			((Radius * GameRandomLogic::Cosine(Runtime, Angle)) >> 10);
		const GameValue LaneOffset = (Radius * GameRandomLogic::Sine(Runtime, Angle)) >> 11;
		const GameValue Blend = std::min<GameValue>(Remaining - 1, Timing::IceProjectileFadeTicks);
		const GameValue Y =
			Runtime.Field(Self, FieldId::IceProjectileOriginY) + LaneOffset * Blend / Timing::IceProjectileFadeTicks;
		AreaAttackLogic::Advance(Runtime, Self, X, Y);
		++Radius;
		Angle += Remaining / AttackRules::IceProjectileTurnDivisor;
		--Remaining;
		return;
	}

	const ProjectileStep Step = AreaAttackLogic::AdvanceStraight(Runtime, Self, AttackRules::IceProjectileFlightSpeed);

	if (Step.AtEdge && Behavior::WidgetIsVisible(Runtime, Self))
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
	}
}

bool OrbProjectileLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::SetVisible(Runtime, Self, 0);
	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return true;
}

void OrbProjectileLogic::SetMoveSpeed(Engine& Runtime, GameValue Self, GameValue MoveSpeed)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::OrbProjectileMoveSpeed) = MoveSpeed;
}

void OrbProjectileLogic::SpawnOrbProjectile(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Elevation,
	GameValue Facing,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetBKHQXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::SetElevation(Runtime, Self, Elevation);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	Runtime.Field(Self, FieldId::OrbProjectileDirection) = Direction;
	Runtime.Field(Self, FieldId::OrbProjectileTravelDistance) = 0;
	Runtime.Field(Self, FieldId::OrbProjectileOriginX) = SpawnX;
	Runtime.Field(Self, FieldId::OrbProjectileOriginY) = SpawnY;
	Runtime.Field(Self, FieldId::OrbProjectileMoveSpeed) = AttackRules::OrbProjectileSpawnMoveSpeed;
}

void OrbProjectileLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::OrbProjectileTravelDistance) < 240)
	{
		const GameValue TravelDistance = Runtime.Field(Self, FieldId::OrbProjectileTravelDistance);
		Runtime.Field(Self, FieldId::OrbProjectileTravelDistance) =
			IntMath::Add(TravelDistance, Runtime.Field(Self, FieldId::OrbProjectileMoveSpeed));
		const GameValue OriginX = Runtime.Field(Self, FieldId::OrbProjectileOriginX);
		const GameValue TravelDistance2 = Runtime.Field(Self, FieldId::OrbProjectileTravelDistance);
		const GameValue AdjustedOriginX = IntMath::Add(OriginX,
			IntMath::ShiftRight(
				IntMath::Multiply(TravelDistance2,
					GameRandomLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::OrbProjectileDirection))),
				10));
		const GameValue OriginY = Runtime.Field(Self, FieldId::OrbProjectileOriginY);
		const GameValue TravelDistance3 = Runtime.Field(Self, FieldId::OrbProjectileTravelDistance);
		WidgetLogic::MoveTo(Runtime,
			Self,
			AdjustedOriginX,
			IntMath::Add(OriginY,
				IntMath::ShiftRight(
					IntMath::Multiply(TravelDistance3,
						GameRandomLogic::Sine(Runtime, Runtime.Field(Self, FieldId::OrbProjectileDirection))),
					11)));
		const GameValue HitTest = Runtime.New(Kind::HitTest);
		const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
		const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue HitElevation =
			IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::OrbProjectileTickElevationOffset);
		HitTestLogic::DefineHitVolume(Runtime,
			HitTest,
			Source,
			HitX,
			HitY,
			HitElevation,
			AttackRules::OrbProjectileTickHalfWidth,
			AttackRules::OrbProjectileTickLaneRadius,
			AttackRules::OrbProjectileTickVerticalRadius,
			Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)),
			0,
			0,
			0,
			0,
			0,
			AttackRules::OrbProjectileTickKnockback,
			0,
			AttackRules::OrbProjectileTickReactionTicks,
			0);
		Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
		return;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void ShadowProjectileLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 2)
	{
		return;
	}

	const GameValue HitTest = Runtime.New(Kind::HitTest);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	const GameValue HitX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue HitY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = IntMath::Add(
		BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::ShadowProjectileOnFrameChangedElevationOffset);
	HitTestLogic::DefineHitVolume(Runtime,
		HitTest,
		Source,
		HitX,
		HitY,
		HitElevation,
		AttackRules::ShadowProjectileOnFrameChangedHalfWidth,
		AttackRules::ShadowProjectileOnFrameChangedLaneRadius,
		AttackRules::ShadowProjectileOnFrameChangedVerticalRadius,
		LongMath::ShiftRight(Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self)), 1),
		0,
		0,
		0,
		0,
		0,
		AttackRules::ShadowProjectileOnFrameChangedKnockback,
		AttackRules::ShadowProjectileOnFrameChangedLaunchSpeed,
		AttackRules::ShadowProjectileOnFrameChangedReactionTicks,
		0);
	Behavior::EnemyProjectileResolveHits(Runtime, Self, HitTest);
}

bool ShadowProjectileLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return true;
}

void ShadowProjectileLogic::SpawnShadowProjectile(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyProjectileLogic::SpawnEnemyProjectile(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetBLACKDCXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
}
