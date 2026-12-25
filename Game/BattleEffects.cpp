#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

ProjectileStep AreaAttackLogic::Advance(Engine& Runtime, GameValue Self, GameValue X, GameValue Y)
{
	const GameValue Room = WidgetLogic::ParentGroup(Runtime, Self);
	const GameValue Width = Room ? WidgetLogic::Width(Runtime, Room) : 0;
	const GameValue Height = Room ? WidgetLogic::Height(Runtime, Room) : 0;

	if (Width <= 0 || Height <= 0 || !Behavior::WidgetIsVisible(Runtime, Self))
	{
		WidgetLogic::SetVisible(Runtime, Self, 0);
		return {0, 0, 0, 0, true};
	}

	// The parent is the whole battlefield. Sweep the last partial step before retiring the shot.
	const GameValue FromX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue FromY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue LastX = std::clamp(X, GameValue(0), Width - 1);
	const GameValue LastY = std::clamp(Y, GameValue(0), Height - 1);
	WidgetLogic::MoveTo(Runtime, Self, LastX, LastY);
	return {(FromX + LastX) / 2,
		(FromY + LastY) / 2,
		(std::abs(LastX - FromX) + 1) / 2,
		(std::abs(LastY - FromY) + 1) / 2,
		LastX != X || LastY != Y || (FromX == X && FromY == Y) || (X != FromX && (LastX == 0 || LastX == Width - 1)) ||
			(Y != FromY && (LastY == 0 || LastY == Height - 1))};
}

ProjectileStep AreaAttackLogic::AdvanceStraight(Engine& Runtime, GameValue Self, GameValue Speed)
{
	const bool Left = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2;
	return Advance(Runtime,
		Self,
		Behavior::WidgetScreenX(Runtime, Self) + (Left ? -Speed : Speed),
		Behavior::WidgetScreenY(Runtime, Self));
}

void AreaAttackLogic::BindAreaEffect(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::SpawnAreaAttack(Runtime,
		Self,
		Combatant,
		Text,
		CombatLogic::CopyEnemies(Runtime, BattleSpriteLogic::GetBattle(Runtime, Combatant)));
}

void AreaAttackLogic::CollectTargets(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::AreaAttackTargets) =
		CombatLogic::CopyEnemies(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
}

void AreaAttackLogic::RemoveTarget(Engine& Runtime, GameValue Self, GameValue Combatant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.RemoveElement(Runtime.Field(Self, FieldId::AreaAttackTargets), Combatant);
}

void AreaAttackLogic::ResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Targets = Runtime.Field(Self, FieldId::AreaAttackTargets);

	if (!Targets || !Runtime.Length(Targets))
	{
		return;
	}

	const GameValue Rows = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Targets));

	for (GameValue ElementIndex = 0; ElementIndex < Runtime.Length(Targets); ++ElementIndex)
	{
		const GameValue Target = Runtime.At(Targets, ElementIndex);
		Runtime.Check(Target, Kind::Combatant);
		Runtime.At(Rows, ElementIndex) = Target;
	}

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Rows); RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (WidgetLogic::ParentGroup(Runtime, Runtime.At(Rows, RowIndex)) != 0)
		{
			if (Behavior::WidgetIsVisible(Runtime, Self) == 0)
			{
				return;
			}

			if (AttackEffectLogic::TryHit(Runtime, Self, HitTest, Runtime.At(Rows, RowIndex)) != 0)
			{
				return;
			}
		}
	}
}

void AreaAttackLogic::SpawnAreaAttack(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text, GameValue Vector)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AttackEffectLogic::InitializeAttackEffectState(Runtime, Self, Combatant, Text);
	Runtime.Field(Self, FieldId::AreaAttackTargets) = Vector;
}

GameValue ArrowAttackLogic::CreateSweep(Engine& Runtime, GameValue Arrow, GameValue Start, GameValue Last)
{
	// Sweep the original shaft across the entire step, including the part before a room boundary.
	constexpr GameValue ShaftRadius = AttackRules::HunterArrowShaftRadius;
	constexpr GameValue LaneRadius = AttackRules::HunterArrowLaneRadius;
	constexpr GameValue VerticalReach = AttackRules::HunterArrowVerticalReach;

	const GameValue Midpoint = (Start + Last) / 2;
	const GameValue Radius = ShaftRadius + (std::abs(Last - Start) + 1) / 2;
	const GameValue Lane = Behavior::WidgetScreenY(Runtime, Arrow);
	const GameValue Height = BattleSpriteLogic::GetElevation(Runtime, Arrow);
	const GameValue Archer = ActorEffectLogic::GetSource(Runtime, Arrow);
	Runtime.Check(Archer, Kind::HeroActor);
	const GameValue Damage = Behavior::HeroActorAttackPower(Runtime, Archer);
	return HeroActorLogic::BuildPhysicalHit(Runtime,
		Archer,
		Midpoint,
		Lane,
		Height,
		Radius,
		LaneRadius,
		VerticalReach,
		Damage,
		AttackRules::ArrowAttackCreateSweepKnockback,
		0,
		AttackRules::ArrowAttackCreateSweepReactionTicks,
		0);
}

bool ArrowAttackLogic::HasSkillBonus(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ArrowAttack, __FUNCTION__);

	if (HeroSkillLogic::GetLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 3)) <= 0)
	{
		return false;
	}

	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 3), 0);
	return GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) < ValueAtLevel;
}

void ArrowAttackLogic::LaunchHunterArrow(Engine& Runtime,
	GameValue Arrow,
	GameValue Archer,
	GameValue X,
	GameValue Lane,
	GameValue Height,
	GameValue Facing,
	GameValue Speed)
{
	Frame Scope(Runtime, Arrow, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Arrow, Archer, Runtime.Intern(GameResource::AssetArrowCommXma));
	WidgetLogic::MoveTo(Runtime, Arrow, X, Lane);
	BattleSpriteLogic::SetElevation(Runtime, Arrow, Height);
	BattleSpriteLogic::FaceDirection(Runtime, Arrow, Facing);
	Runtime.Field(Arrow, FieldId::ArrowAttackSpeed) = Speed;
}

void ArrowAttackLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool ArrowAttackLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	// Piercing arrows own a copy of the targets. Never damage the same enemy twice in a wide sweep.
	AreaAttackLogic::RemoveTarget(Runtime, Self, Target);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	Behavior::CombatantOnDamage(Runtime, ActorEffectLogic::GetSource(Runtime, Self), Target, Damage);

	if (Runtime.Field(Self, FieldId::ArrowAttackFirstHit) != 0)
	{
		const GameValue EffectDamage = GameRandomLogic::ScaleLong(
			Runtime, HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 0), 0), 100, Damage);
		const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
		const GameValue HitTest = Runtime.New(Kind::HitTest);
		HitTestLogic::DefineHitVolume(Runtime,
			HitTest,
			ActorEffectLogic::GetSource(Runtime, Self),
			0,
			0,
			0,
			0,
			0,
			0,
			0,
			EffectDamage,
			0,
			0,
			0,
			0,
			0,
			0,
			0,
			0);
		Behavior::CombatantReceiveHit(Runtime, Target, Source, HitTest);

		if (GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) < Runtime.Effect(SkillEffects::ExplosionChance))
		{
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue ActorEffect = Runtime.New(Kind::ActorEffect);
			const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
			const GameValue Text = Runtime.Intern(GameResource::AssetEffectBosssiwangXma);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Target);
			const GameValue AdjustedTarget = IntMath::Add(Behavior::WidgetScreenY(Runtime, Target), 1);
			const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
			ActorEffectLogic::SpawnActorEffect(Runtime,
				ActorEffect,
				Source2,
				Text,
				ScreenX,
				AdjustedTarget,
				SpriteElevation,
				0,
				AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, ActorEffect);
			const GameValue HitTest2 = Runtime.New(Kind::HitTest);
			const GameValue Source3 = ActorEffectLogic::GetSource(Runtime, Self);
			const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Target);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Target);
			OrderedCall(HitTestLogic::DefineHitVolume,
				Runtime,
				{HitTest2,
					Source3,
					WidgetScreenX2,
					ScreenY,
					IntMath::Add(
						BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::ArrowAttackOnHitElevationOffset),
					Runtime.Effect(SkillEffects::ExplosionRadius),
					AttackRules::ArrowExplosionLaneRadius,
					AttackRules::ArrowExplosionVerticalRadius,
					EffectDamage,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0});
			AreaAttackLogic::ResolveHits(Runtime, Self, HitTest2);
			Runtime.Field(Self, FieldId::ArrowAttackFirstHit) = 0;
		}
	}

	if (Runtime.Field(Self, FieldId::ArrowAttackSecondHit) != 0)
	{
		const GameValue EffectDamage = GameRandomLogic::ScaleLong(
			Runtime, HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 1), 0), 100, Damage);
		const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
		const GameValue HitTest = Runtime.New(Kind::HitTest);
		HitTestLogic::DefineHitVolume(Runtime,
			HitTest,
			ActorEffectLogic::GetSource(Runtime, Self),
			0,
			0,
			0,
			0,
			0,
			0,
			0,
			0,
			EffectDamage,
			0,
			0,
			0,
			0,
			0,
			0,
			0);
		Behavior::CombatantReceiveHit(Runtime, Target, Source, HitTest);

		if (GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) < Runtime.Effect(SkillEffects::FreezeChance))
		{
			if (Behavior::CombatantCanBeKnockedBack(Runtime, Target) != 0)
			{
				CombatantLogic::ApplyFreeze(Runtime, Target, Runtime.Effect(SkillEffects::FreezeTime));
			}

			Runtime.Field(Self, FieldId::ArrowAttackSecondHit) = 0;
		}
	}

	if (Runtime.Field(Self, FieldId::ArrowAttackThirdHit) != 0)
	{
		const GameValue EffectDamage = GameRandomLogic::ScaleLong(
			Runtime, HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 2), 0), 100, Damage);
		const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
		const GameValue HitTest = Runtime.New(Kind::HitTest);
		HitTestLogic::DefineHitVolume(Runtime,
			HitTest,
			ActorEffectLogic::GetSource(Runtime, Self),
			0,
			0,
			0,
			0,
			0,
			0,
			0,
			0,
			0,
			EffectDamage,
			0,
			0,
			0,
			0,
			0,
			0);
		Behavior::CombatantReceiveHit(Runtime, Target, Source, HitTest);

		if (GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) < Runtime.Effect(SkillEffects::ThunderChance))
		{
			if (Behavior::CombatantCanBeKnockedBack(Runtime, Target) != 0)
			{
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Target);
				const GameValue TargetToLeft =
					ScreenX <= Behavior::WidgetScreenX(Runtime, ActorEffectLogic::GetSource(Runtime, Self));
				const GameValue PushStrength = Runtime.Effect(SkillEffects::ThunderPush);
				const GameValue PushAngle = TargetToLeft == 0 ? 0 : 180;
				CombatantLogic::ApplyKnockback(
					Runtime, Target, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
				CombatantLogic::ApplyLaunch(
					Runtime, Target, AttackRules::ArrowAttackOnHitVerticalSpeed, AttackRules::ArrowAttackOnHitGravity);
			}

			Runtime.Field(Self, FieldId::ArrowAttackThirdHit) = 0;
		}
	}

	if (ArrowAttackLogic::HasSkillBonus(Runtime) != 0)
	{
		return false;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
	return true;
}

void ArrowAttackLogic::SetHitOptions(
	Engine& Runtime, GameValue Self, GameValue EnableFirstHit, GameValue EnableSecondHit, GameValue EnableThirdHit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ArrowAttackFirstHit) = EnableFirstHit;
	Runtime.Field(Self, FieldId::ArrowAttackSecondHit) = EnableSecondHit;
	Runtime.Field(Self, FieldId::ArrowAttackThirdHit) = EnableThirdHit;
}

bool ArrowAttackLogic::ShouldStopAfterHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ArrowAttackLogic::HasSkillBonus(Runtime) != 0)
	{
		return false;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
	return true;
}

void ArrowAttackLogic::Tick(Engine& Runtime, GameValue Arrow)
{
	Frame Scope(Runtime, Arrow, __FUNCTION__);
	BattleSpriteLogic::Tick(Runtime, Arrow);
	const GameValue Room = WidgetLogic::ParentGroup(Runtime, Arrow);
	const GameValue Speed = Runtime.Field(Arrow, FieldId::ArrowAttackSpeed);

	if (!Room || Speed <= 0 || !Behavior::WidgetIsVisible(Runtime, Arrow))
	{
		WidgetLogic::SetVisible(Runtime, Arrow, 0);
		return;
	}

	const GameValue Width = WidgetLogic::Width(Runtime, Room);
	const GameValue Start = Behavior::WidgetScreenX(Runtime, Arrow);

	if (Start < 0 || Start >= Width)
	{
		WidgetLogic::SetVisible(Runtime, Arrow, 0);
		return;
	}

	const bool Left = AnimatedSpriteLogic::GetTransform(Runtime, Arrow) == 2;
	const GameValue End = Start + (Left ? -Speed : Speed);
	const GameValue Lane = Behavior::WidgetScreenY(Runtime, Arrow);

	WidgetLogic::MoveTo(Runtime, Arrow, End, Lane);

	const GameValue Last = std::clamp(End, GameValue(0), Width - 1);
	const GameValue Hit = CreateSweep(Runtime, Arrow, Start, Last);
	AreaAttackLogic::ResolveHits(Runtime, Arrow, Hit);

	if (End < 0 || End >= Width)
	{
		WidgetLogic::SetVisible(Runtime, Arrow, 0);
	}
}

void BladeAttackLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool BladeAttackLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	Behavior::CombatantOnDamage(Runtime, ActorEffectLogic::GetSource(Runtime, Self), Target, Damage);
	AreaAttackLogic::RemoveTarget(Runtime, Self, Target);
	return false;
}

void BladeAttackLogic::SpawnBladeAttack(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetDg111Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 8);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	BattleSpriteLogic::SetElevation(Runtime, Self, AttackRules::BladeAttackInitialElevation);
	Runtime.Field(Self, FieldId::BladeAttackSpeed) = AttackRules::BladeInitialSpeed;
}

void BladeAttackLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);

	GameValue& Speed = Runtime.Field(Self, FieldId::BladeAttackSpeed);
	const ProjectileStep Step = AreaAttackLogic::AdvanceStraight(Runtime, Self, Speed);
	Speed = std::min<GameValue>(AttackRules::BladeSpeedLimit, Speed + AttackRules::BladeAcceleration);
	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 6), 0);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source, Kind::HeroActor);
	const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
	AreaAttackLogic::ResolveHits(Runtime,
		Self,
		OrderedCall(HeroActorLogic::BuildPhysicalHit,
			Runtime,
			{Source,
				Step.CenterX,
				Step.CenterY,
				SpriteElevation,
				AttackRules::BladeAttackSweepHalfWidth + Step.HalfWidth,
				AttackRules::BladeAttackSweepLaneRadius + Step.HalfLane,
				AttackRules::BladeAttackSweepVerticalRadius,
				CombatantLogic::ScaleByPercent(Runtime, Source, ValueAtLevel),
				Runtime.Effect(SkillEffects::SnipePush),
				AttackRules::BladeAttackSweepLaunchSpeed,
				AttackRules::BladeAttackSweepReactionTicks,
				0}));

	if (Step.AtEdge)
	{
		WidgetLogic::SetVisible(Runtime, Self, 0);
	}
}

void BladeWaveLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 1);
}

void BladeWaveLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (!WidgetLogic::ParentGroup(Runtime, Self) || !ActorEffectLogic::GetSource(Runtime, Self))
	{
		return;
	}

	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 2), 0);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source, Kind::HeroActor);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
	AreaAttackLogic::ResolveHits(Runtime,
		Self,
		HeroActorLogic::BuildPhysicalHit(Runtime,
			Source,
			ScreenX,
			ScreenY,
			SpriteElevation,
			AttackRules::BladeWaveOnFrameChangedHalfWidth,
			AttackRules::BladeWaveOnFrameChangedLaneRadius,
			AttackRules::BladeWaveOnFrameChangedVerticalRadius,
			CombatantLogic::ScaleByPercent(Runtime, Source, ValueAtLevel),
			AttackRules::BladeWaveOnFrameChangedKnockback,
			AttackRules::BladeWaveOnFrameChangedLaunchSpeed,
			AttackRules::BladeWaveOnFrameChangedReactionTicks,
			0));
}

bool BladeWaveLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::BladeWaveOnHitHitFlashTicks);
	SceneLogic::StartShake(Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::BladeWaveOnHit, 0);
	return false;
}

void BladeWaveLogic::SpawnBladeWave(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetDg111Xma));
	BattleSpriteLogic::SetElevation(Runtime, Self, AttackRules::BladeWaveInitialElevation);
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 7);
}

void BladeWaveLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const ProjectileStep Step = AreaAttackLogic::AdvanceStraight(Runtime, Self, AttackRules::BladeWaveTickTransform2);

	if (!Behavior::WidgetIsVisible(Runtime, Self))
	{
		return;
	}

	// The first animation callback runs before the wave is attached to the battlefield.
	const bool First = Runtime.Field(Self, FieldId::AnimatedSpriteFirstTick) != 0;
	const GameValue FrameIndex = AnimatedSpriteLogic::GetFrame(Runtime, Self);
	BattleSpriteLogic::Tick(Runtime, Self);

	if ((First || Step.AtEdge) && FrameIndex == AnimatedSpriteLogic::GetFrame(Runtime, Self))
	{
		OnFrameChanged(Runtime, Self, FrameIndex);
	}

	const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2 ? 0 : 180;
	const GameValue RockEffect = Runtime.New(Kind::RockEffect);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::BladeWaveTickScreenXMinimum, RandomRanges::BladeWaveTickScreenXMaximum));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::BladeWaveTickScreenYMinimum, RandomRanges::BladeWaveTickScreenYMaximum));
	const GameValue RockStartTick =
		GameRandomLogic::NextInRange(Runtime, RandomRanges::BladeWaveTickMinimum, RandomRanges::BladeWaveTickMaximum);
	RockEffectLogic::SpawnRockEffect(Runtime,
		RockEffect,
		Source,
		AdjustedScreenX,
		AdjustedScreenY,
		Transform,
		RockStartTick,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::BladeWaveTickScreenXMinimumStep2, RandomRanges::BladeWaveTickScreenXMaximum));
	Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), RockEffect);
	const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
	const GameValue SmokeEffect = Runtime.New(Kind::SmokeEffect);
	const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX2 = IntMath::Add(WidgetScreenX2,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::BladeWaveTickScreenX2Minimum, RandomRanges::BladeWaveTickScreenX2Maximum));
	const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
	SmokeEffectLogic::SpawnImpactSmoke(Runtime,
		SmokeEffect,
		Source2,
		AdjustedScreenX2,
		IntMath::Add(WidgetScreenY2,
			GameRandomLogic::NextInRange(
				Runtime, RandomRanges::BladeWaveTickScreenXMinimum, RandomRanges::BladeWaveTickScreenXMaximum)));
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SmokeEffect);

	if (Step.AtEdge)
	{
		WidgetLogic::SetVisible(Runtime, Self, 0);
	}
}

void BossDeathLogic::SpawnBossDeath(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetEffectBosssiwangXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::SetElevation(Runtime, Self, Elevation);
}

void BossDeathLogic::SpawnBossRemains(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetCreateMonsterXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
}

void BossSpriteLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

void BossSpriteLogic::SpawnBossSprite(Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, Self, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetBoss6Xma)));
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 8);
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
}

void EnemySpawnLogic::SpawnEnemySpawn(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetE29Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
}

void FireAttackLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleSpriteLogic::GetElevation(Runtime, Self) <= 0)
	{
		WidgetLogic::SetVisible(Runtime, Self, 0);
		return;
	}

	const GameValue Room = WidgetLogic::ParentGroup(Runtime, Self);

	if (!Room || WidgetLogic::Width(Runtime, Room) <= 0)
	{
		WidgetLogic::SetVisible(Runtime, Self, 0);
		return;
	}

	const GameValue X = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue Y = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Sign = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2 ? -1 : 1;
	GameValue Distance = Sign < 0 ? X : WidgetLogic::Width(Runtime, Room) - 1 - X;
	const GameValue Targets = Runtime.Field(Self, FieldId::AreaAttackTargets);

	for (GameValue Index = 0; Index < Runtime.Length(Targets); ++Index)
	{
		const GameValue Target = Runtime.At(Targets, Index);

		if (WidgetLogic::ParentGroup(Runtime, Target) != Room || !Behavior::CombatantCanBeHit(Runtime, Target))
		{
			continue;
		}

		const GameValue Ahead = Sign * (Behavior::WidgetScreenX(Runtime, Target) - X);
		const GameValue Lane =
			AttackRules::FireAttackOnActionFinishedLaneRadius + Behavior::CombatantHitOffsetY(Runtime, Target);

		if (Ahead >= 0 && Ahead < Distance && std::abs(Behavior::WidgetScreenY(Runtime, Target) - Y) <= Lane)
		{
			Distance = Ahead;
		}
	}

	const GameValue Speed = AttackRules::FinisherFlightSpeed;
	const ProjectileStep Step =
		AreaAttackLogic::AdvanceStraight(Runtime, Self, std::clamp(Distance, GameValue(0), Speed));

	if (Distance > Speed && !Step.AtEdge)
	{
		return;
	}

	BattleSpriteLogic::SetElevation(Runtime, Self, 0);
	SceneLogic::StartShake(
		Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::FireAttackOnActionFinished, 1);
	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 9), 0);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source, Kind::HeroActor);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = IntMath::Add(
		BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::FireAttackOnActionFinishedElevationOffset);
	const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source2, Kind::HeroActor);
	AreaAttackLogic::ResolveHits(Runtime,
		Self,
		HeroActorLogic::BuildPhysicalHit(Runtime,
			Source,
			ScreenX,
			ScreenY,
			HitElevation,
			AttackRules::FireAttackOnActionFinishedHalfWidth,
			AttackRules::FireAttackOnActionFinishedLaneRadius,
			AttackRules::FireAttackOnActionFinishedVerticalRadius,
			CombatantLogic::ScaleByPercent(Runtime, Source2, ValueAtLevel),
			AttackRules::FireAttackOnActionFinishedKnockback,
			AttackRules::FireAttackOnActionFinishedLaunchSpeed,
			AttackRules::FireAttackOnActionFinishedReactionTicks,
			AttackRules::FireAttackOnActionFinishedStunTicks));

	for (GameValue Index = 0; Index < 2; Index = IntMath::Add(Index, 1))
	{
		for (GameValue Index2 = 0; Index2 < 8; Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue BurstAngle = IntMath::Multiply(Index2, 45);
			const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue BurstRadiusX = IntMath::Multiply(AttackRules::FireWaveRingSpacing, IntMath::Add(Index, 1));
			const GameValue AdjustedScreenX = IntMath::Add(WidgetScreenX2,
				IntMath::ShiftRight(IntMath::Multiply(BurstRadiusX, GameRandomLogic::Cosine(Runtime, BurstAngle)), 10));
			const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue BurstRadiusY = IntMath::Multiply(AttackRules::FireWaveRingSpacing, IntMath::Add(Index, 1));
			const GameValue AdjustedScreenY = IntMath::Add(WidgetScreenY2,
				IntMath::ShiftRight(IntMath::Multiply(BurstRadiusY, GameRandomLogic::Sine(Runtime, BurstAngle)), 11));
			const GameValue ActorEffect = Runtime.New(Kind::ActorEffect);
			const GameValue Source3 = ActorEffectLogic::GetSource(Runtime, Self);
			ActorEffectLogic::SpawnActorEffect(Runtime,
				ActorEffect,
				Source3,
				Runtime.Intern(GameResource::AssetFSJNH2Xma),
				AdjustedScreenX,
				AdjustedScreenY,
				0,
				0,
				0);
			BattleSpriteLogic::SetHitFlashTicks(
				Runtime, ActorEffect, IntMath::Multiply(Index, Timing::ActorEffectSpacingTicks));
			BattleSpriteLogic::SetRemainingTicks(
				Runtime, ActorEffect, IntMath::Multiply(Index, Timing::ActorEffectSpacingTicks));
			Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), ActorEffect);
		}
	}
}

bool FireAttackLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return false;
}

void FireAttackLogic::SpawnFireAttack(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Elevation,
	GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetMAX1Xma));
	const GameValue Arena = CombatLogic::GetArena(Runtime, BattleSpriteLogic::GetBattle(Runtime, Combatant));
	WidgetLogic::MoveTo(Runtime,
		Self,
		std::clamp(SpawnX, GameValue(0), std::max<GameValue>(0, WidgetLogic::Width(Runtime, Arena) - 1)),
		std::clamp(SpawnY, GameValue(0), std::max<GameValue>(0, WidgetLogic::Height(Runtime, Arena) - 1)));
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	BattleSpriteLogic::SetElevation(Runtime, Self, Elevation);
}

void FireBlastLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 3)
	{
		return;
	}

	SceneLogic::StartShake(
		Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::FireBlastOnFrameChanged, 1);
	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 1), 0);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source, Kind::HeroActor);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = IntMath::Add(
		BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::FireBlastOnFrameChangedElevationOffset);
	const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source2, Kind::HeroActor);
	AreaAttackLogic::ResolveHits(Runtime,
		Self,
		HeroActorLogic::BuildElementalHit(Runtime,
			Source,
			ScreenX,
			ScreenY,
			HitElevation,
			AttackRules::FireBlastOnFrameChangedHalfWidth,
			AttackRules::FireBlastOnFrameChangedLaneRadius,
			AttackRules::FireBlastOnFrameChangedVerticalRadius,
			CombatantLogic::ScaleByPercent(Runtime, Source2, ValueAtLevel),
			0,
			0,
			AttackRules::FireBlastOnFrameChangedKnockback,
			AttackRules::FireBlastOnFrameChangedLaunchSpeed,
			AttackRules::FireBlastOnFrameChangedReactionTicks,
			0));
}

bool FireBlastLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return false;
}

void FireBlastLogic::SpawnFireBlast(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Vector, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::SpawnAreaAttack(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetFSJNH2Xma), Vector);
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
}

void FireBurstLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

void FireBurstLogic::SpawnFireBurst(Engine& Runtime, GameValue Self, GameValue Combatant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetGHHOYXma));
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 4);
}

void FireSpellLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex <= 0 || FrameIndex > 6)
	{
		return;
	}

	GameValue& Distance = Runtime.Field(Self, FieldId::FireSpellTravelDistance);
	Distance += AttackRules::FireSpellStepDistance;
	const GameValue Angle = Runtime.Field(Self, FieldId::FireSpellAngle);
	const GameValue X =
		Runtime.Field(Self, FieldId::FireSpellOriginX) + ((Distance * GameRandomLogic::Cosine(Runtime, Angle)) >> 10);
	const GameValue Y =
		Runtime.Field(Self, FieldId::FireSpellOriginY) + ((Distance * GameRandomLogic::Sine(Runtime, Angle)) >> 10);
	const ProjectileStep Step = AreaAttackLogic::Advance(Runtime, Self, X, Y);
	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 0), 0);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source, Kind::HeroActor);
	const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
	AreaAttackLogic::ResolveHits(Runtime,
		Self,
		HeroActorLogic::BuildElementalHit(Runtime,
			Source,
			Step.CenterX,
			Step.CenterY,
			SpriteElevation,
			AttackRules::FireSpellOnFrameChangedHalfWidth + Step.HalfWidth,
			AttackRules::FireSpellOnFrameChangedLaneRadius + Step.HalfLane,
			AttackRules::FireSpellOnFrameChangedVerticalRadius,
			CombatantLogic::ScaleByPercent(Runtime, Source, ValueAtLevel),
			0,
			0,
			AttackRules::FireSpellOnFrameChangedKnockback,
			0,
			AttackRules::FireSpellOnFrameChangedReactionTicks,
			0));

	// A hit may already have selected the burst. Never restart a stopped fireball.
	if (AnimatedSpriteLogic::GetFrame(Runtime, Self) == FrameIndex)
	{
		if (Step.AtEdge)
		{
			AnimatedSpriteLogic::SeekFrame(Runtime, Self, 7);
		}
		else if (FrameIndex == 6)
		{
			AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
		}
	}
}

bool FireSpellLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	AreaAttackLogic::RemoveTarget(Runtime, Self, Target);

	if (GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) >= Runtime.Effect(SkillEffects::FireballStopChance))
	{
		return false;
	}

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 7);
	return false;
}

void FireSpellLogic::SpawnFireSpell(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetFSJNH1Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	Runtime.Field(Self, FieldId::FireSpellOriginX) = SpawnX;
	Runtime.Field(Self, FieldId::FireSpellOriginY) = SpawnY;
	BattleSpriteLogic::SetElevation(Runtime, Self, AttackRules::FireSpellInitialElevation);
	Runtime.Field(Self, FieldId::FireSpellAngle) = Direction;
	BattleSpriteLogic::FaceDirection(Runtime, Self, AnimatedSpriteLogic::GetTransform(Runtime, Combatant));
}

void FireTrailLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

void FireTrailLogic::SpawnFireTrail(Engine& Runtime, GameValue Self, GameValue Combatant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetGHHOYXma));
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
}

void FireWaveLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

bool FireWaveLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return false;
}

void FireWaveLogic::SpawnFireWave(Engine& Runtime, GameValue Self, GameValue Combatant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetGHHOYXma));
	Runtime.Field(Self, FieldId::FireWavePulseCountdown) = Timing::FireAuraInitialDelayTicks;
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 6);
}

void FireWaveLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::FireWavePulseCountdown) < 0)
	{
		Runtime.Field(Self, FieldId::FireWavePulseCountdown) = Runtime.Effect(SkillEffects::AuraInterval);
		AreaAttackLogic::CollectTargets(Runtime, Self);
		const GameValue ValueAtLevel =
			HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 6), 0);
		const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
		Runtime.Check(Source, Kind::HeroActor);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue HitTest = HeroActorLogic::BuildPhysicalHit(Runtime,
			Source,
			ScreenX,
			ScreenY,
			0,
			AttackRules::FireWaveTickHalfWidth,
			AttackRules::FireWaveTickLaneRadius,
			AttackRules::FireWaveTickVerticalRadius,
			GameRandomLogic::ScaleLong(Runtime,
				ValueAtLevel,
				100,
				Behavior::CombatantAttackPower(Runtime, ActorEffectLogic::GetSource(Runtime, Self))),
			0,
			0,
			0,
			0);
		AreaAttackLogic::ResolveHits(Runtime, Self, HitTest);
		return;
	}

	Runtime.Field(Self, FieldId::FireWavePulseCountdown) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::FireWavePulseCountdown), 1);
}

bool FlameSpriteLogic::IsDrawEnabled(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleSpriteIsDrawEnabled(Runtime, ActorEffectLogic::GetSource(Runtime, Self));
}

bool FlameSpriteLogic::IsVisible(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WidgetLogic::IsVisible(Runtime, Self) == 0)
	{
		return false;
	}

	return Behavior::WidgetIsVisible(Runtime, ActorEffectLogic::GetSource(Runtime, Self)) != 0;
}

void FlameSpriteLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

void FlameSpriteLogic::SpawnFlameSprite(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue InitialAction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetGHHOYXma));
	Behavior::AnimatedSpriteStartAction(Runtime, Self, InitialAction);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Combatant);
	WidgetLogic::MoveTo(Runtime, Self, ScreenX, Behavior::WidgetScreenY(Runtime, Combatant));
}

void HeroGlowLogic::SpawnHeroGlow(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Elevation,
	GameValue InitialAction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetHXXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::SetElevation(Runtime, Self, Elevation);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, InitialAction);
}

void HeroGlowLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);
	BattleSpriteLogic::SetElevation(Runtime, Self, IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), 1));
}

void HitEffectLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HitEffect, __FUNCTION__);

	const GameValue EffectNames = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(EffectNames,
		0,
		{Runtime.Intern(GameResource::AssetBladeHitXma),
			Runtime.Intern(GameResource::AssetFireHitXma),
			Runtime.Intern(GameResource::AssetIceHitXma),
			Runtime.Intern(GameResource::AssetThunderHitXma)});
	Runtime.Static(Kind::HitEffect, Shared::HitEffectEffectNames) = EffectNames;
}

void HitEffectLogic::SpawnHitEffect(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue ImpactX, GameValue ImpactY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(
		Runtime, Self, Combatant, Runtime.At(Runtime.Static(Kind::HitEffect, Shared::HitEffectEffectNames), 0));
	WidgetLogic::MoveTo(Runtime, Self, ImpactX, ImpactY);
}

void IceBurstLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex == 1)
	{
		SceneLogic::StartShake(
			Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::IceBurstOnFrameChanged, 1);
		return;
	}

	if (FrameIndex != 2)
	{
		return;
	}

	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 5), 0);
	const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source, Kind::HeroActor);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue HitElevation = IntMath::Add(
		BattleSpriteLogic::GetElevation(Runtime, Self), LayoutRules::IceBurstOnFrameChangedElevationOffset);
	const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source2, Kind::HeroActor);
	AreaAttackLogic::ResolveHits(Runtime,
		Self,
		HeroActorLogic::BuildElementalHit(Runtime,
			Source,
			ScreenX,
			ScreenY,
			HitElevation,
			AttackRules::IceBurstOnFrameChangedHalfWidth,
			AttackRules::IceBurstOnFrameChangedLaneRadius,
			AttackRules::IceBurstOnFrameChangedVerticalRadius,
			0,
			CombatantLogic::ScaleByPercent(Runtime, Source2, ValueAtLevel),
			0,
			AttackRules::IceBurstOnFrameChangedKnockback,
			0,
			AttackRules::IceBurstOnFrameChangedReactionTicks,
			0));
}

bool IceBurstLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	CombatantLogic::ApplyFreeze(Runtime, Target, Runtime.Effect(SkillEffects::FrostTime));
	return false;
}

void IceBurstLogic::SpawnIceBurst(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetFSJNb2o3Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 4);
}

void IceShardLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			const ProjectileStep Step =
				AreaAttackLogic::AdvanceStraight(Runtime, Self, AttackRules::IceShardHorizontalStep);
			const GameValue Elevation = BattleSpriteLogic::GetElevation(Runtime, Self);
			const GameValue Cruise = std::min<GameValue>(
				AttackRules::IceShardInitialElevation, AttackRules::IceShardAction2EndVerticalRadius);
			BattleSpriteLogic::SetElevation(
				Runtime, Self, std::max(Cruise, Elevation - LayoutRules::IceShardAction2EndElevationInset));
			const GameValue ValueAtLevel =
				HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 4), 0);
			const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
			Runtime.Check(Source, Kind::HeroActor);
			const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
			AreaAttackLogic::ResolveHits(Runtime,
				Self,
				HeroActorLogic::BuildElementalHit(Runtime,
					Source,
					Step.CenterX,
					Step.CenterY,
					SpriteElevation,
					AttackRules::IceShardAction2EndHalfWidth + Step.HalfWidth,
					AttackRules::IceShardAction2EndLaneRadius + Step.HalfLane,
					AttackRules::IceShardAction2EndVerticalRadius,
					0,
					CombatantLogic::ScaleByPercent(Runtime, Source, ValueAtLevel),
					0,
					AttackRules::IceShardAction2EndKnockback,
					AttackRules::IceShardAction2EndLaunchSpeed,
					AttackRules::IceShardAction2EndReactionTicks,
					0));

			if (Step.AtEdge && Behavior::WidgetIsVisible(Runtime, Self))
			{
				BattleSpriteLogic::SetElevation(Runtime, Self, 0);
				SceneLogic::StartShake(
					Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::IceShardAction2, 1);
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 3);
			}

			return;
		}
		default:
		{
			ActorEffectLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

bool IceShardLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	AreaAttackLogic::RemoveTarget(Runtime, Self, Target);
	return false;
}

void IceShardLogic::SpawnIceShard(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetFSJNb2o3Xma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	BattleSpriteLogic::SetElevation(Runtime, Self, AttackRules::IceShardInitialElevation);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
}

void ImpactTrailLogic::SpawnImpactTrail(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue TrailFrame, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlashEffectLogic::SpawnBasicSlash(Runtime, Self, Combatant, TrailFrame, Facing);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Combatant);
	WidgetLogic::MoveTo(Runtime, Self, ScreenX, Behavior::WidgetScreenY(Runtime, Combatant));
}

void ImpactTrailLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlashEffectLogic::Tick(Runtime, Self);
	const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0 ? 4 : -4;
	WidgetLogic::MoveBy(Runtime, Self, Transform, 0);
}

void LevelUpEffectLogic::SpawnLevelUpEffect(Engine& Runtime, GameValue Self, GameValue Combatant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetLevelupXma));
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Combatant);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Combatant);
	WidgetLogic::MoveTo(
		Runtime, Self, ScreenX, IntMath::Subtract(ScreenY, Behavior::CombatantHitHeight(Runtime, Combatant)));
}

void LevelUpEffectLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);
	WidgetLogic::MoveBy(Runtime, Self, 0, AttackRules::LevelUpEffectTickDeltaY);
}

void MeteorSpellLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

bool MeteorSpellLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SpawnHitEffect(Runtime, Target);
	return false;
}

void MeteorSpellLogic::SpawnMeteorSpell(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue StartX, GameValue StartY, GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AreaAttackLogic::BindAreaEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetYunshiXma));
	Runtime.Field(Self, FieldId::MeteorSpellImpactX) = StartX;
	Runtime.Field(Self, FieldId::MeteorSpellAngle) = Direction;
	Runtime.Field(Self, FieldId::MeteorSpellRemainingDistance) = GameRandomLogic::NextInRange(
		Runtime, RandomRanges::MeteorSpellLaunchDistanceMinimum, RandomRanges::MeteorSpellLaunchDistanceMaximum);

	if (StartY < 0)
	{
		StartY = IntMath::Add(StartY, AttackRules::MeteorLaneAdjustment);
	}
	else
	{
		if (StartY >
			WidgetLogic::Height(Runtime, CombatLogic::GetArena(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self))))
		{
			StartY = IntMath::Add(StartY, -AttackRules::MeteorLaneAdjustment);
		}
	}

	const GameValue ImpactX = Runtime.Field(Self, FieldId::MeteorSpellImpactX);
	const GameValue LaunchDistance = Runtime.Field(Self, FieldId::MeteorSpellRemainingDistance);
	WidgetLogic::MoveTo(Runtime,
		Self,
		IntMath::Add(ImpactX,
			IntMath::ShiftRight(IntMath::Multiply(LaunchDistance, GameRandomLogic::Cosine(Runtime, Direction)), 10)),
		StartY);
	const GameValue HeightDistance = Runtime.Field(Self, FieldId::MeteorSpellRemainingDistance);
	BattleSpriteLogic::SetElevation(Runtime,
		Self,
		IntMath::ShiftRight(IntMath::Multiply(HeightDistance, GameRandomLogic::Sine(Runtime, Direction)), 10));
	const GameValue Facing = Direction == 135 ? 0 : 2;
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
	Runtime.Field(Self, FieldId::MeteorSpellSpeed) = AttackRules::MeteorInitialSpeed;
}

void MeteorSpellLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::MeteorSpellRemainingDistance) > AttackRules::MeteorImpactDistance)
	{
		const GameValue PreviousDistance = Runtime.Field(Self, FieldId::MeteorSpellRemainingDistance);
		Runtime.Field(Self, FieldId::MeteorSpellRemainingDistance) =
			std::max<GameValue>(AttackRules::MeteorImpactDistance,
				IntMath::Subtract(PreviousDistance, Runtime.Field(Self, FieldId::MeteorSpellSpeed)));
		const GameValue ImpactX = Runtime.Field(Self, FieldId::MeteorSpellImpactX);
		const GameValue RemainingDistance = Runtime.Field(Self, FieldId::MeteorSpellRemainingDistance);
		const GameValue MeteorX = IntMath::Add(ImpactX,
			IntMath::ShiftRight(IntMath::Multiply(RemainingDistance,
									GameRandomLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::MeteorSpellAngle))),
				10));
		WidgetLogic::MoveTo(Runtime, Self, MeteorX, Behavior::WidgetScreenY(Runtime, Self));
		const GameValue HeightDistance = Runtime.Field(Self, FieldId::MeteorSpellRemainingDistance);
		BattleSpriteLogic::SetElevation(Runtime,
			Self,
			IntMath::ShiftRight(IntMath::Multiply(HeightDistance,
									GameRandomLogic::Sine(Runtime, Runtime.Field(Self, FieldId::MeteorSpellAngle))),
				10));
		Runtime.Field(Self, FieldId::MeteorSpellSpeed) =
			IntMath::Add(Runtime.Field(Self, FieldId::MeteorSpellSpeed), AttackRules::MeteorAcceleration);
		const GameValue EnemyLayer = CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue SmokeCloud = Runtime.New(Kind::SmokeCloud);
		const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
		const GameValue ContinuesFlight = Runtime.Field(Self, FieldId::MeteorSpellAngle) != 135;
		const GameValue PushStrength = 8;

		GameValue SmokeDirection = 0;

		if (ContinuesFlight == 0)
		{
			SmokeDirection = GameRandomLogic::NextInRange(
				Runtime, RandomRanges::MeteorSpellTickMinimum, RandomRanges::MeteorSpellTickMaximum);
		}
		else
		{
			SmokeDirection = GameRandomLogic::NextInRange(
				Runtime, RandomRanges::MeteorSpellTickMinimumStep2, RandomRanges::MeteorSpellTickMaximumStep2);
		}

		SmokeCloudLogic::SpawnSmokeCloud(
			Runtime, SmokeCloud, Source, ScreenX, ScreenY, SpriteElevation, PushStrength, SmokeDirection, 1);
		Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, SmokeCloud);
		return;
	}

	const GameValue ValueAtLevel = HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 9), 0);
	const GameValue Source2 = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source2, Kind::HeroActor);
	const GameValue ScaleByPercent = CombatantLogic::ScaleByPercent(Runtime, Source2, ValueAtLevel);
	const GameValue Source3 = ActorEffectLogic::GetSource(Runtime, Self);
	Runtime.Check(Source3, Kind::HeroActor);
	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
	AreaAttackLogic::ResolveHits(Runtime,
		Self,
		HeroActorLogic::BuildElementalHit(Runtime,
			Source3,
			WidgetScreenX2,
			Behavior::WidgetScreenY(Runtime, Self),
			0,
			AttackRules::MeteorSpellTickHalfWidth,
			AttackRules::MeteorSpellTickLaneRadius,
			AttackRules::MeteorSpellTickVerticalRadius,
			ScaleByPercent,
			ScaleByPercent,
			ScaleByPercent,
			AttackRules::MeteorSpellTickKnockback,
			AttackRules::MeteorSpellTickLaunchSpeed,
			AttackRules::MeteorSpellTickReactionTicks,
			AttackRules::MeteorSpellTickStunTicks));
	SceneLogic::StartShake(Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::MeteorSpellTick, 1);
	WidgetLogic::SetVisible(Runtime, Self, 0);
	const GameValue WidgetScreenX3 = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);

	for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
	{
		const GameValue DebrisAngle = GameRandomLogic::NextBelow(Runtime, RandomRanges::MeteorSpellTickExclusiveMax);
		const GameValue RandomOffset = GameRandomLogic::NextInRange(
			Runtime, RandomRanges::MeteorSpellTickMinimumStep3, RandomRanges::MeteorSpellTickMaximumStep3);

		for (GameValue Index2 = 0; Index2 < 2; Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue SmokeCloud = Runtime.New(Kind::SmokeCloud);
			const GameValue Source = ActorEffectLogic::GetSource(Runtime, Self);
			const GameValue ScaledNextInRange = IntMath::Multiply(RandomOffset, Index2);
			const GameValue AdjustedScreenX = IntMath::Add(WidgetScreenX3,
				IntMath::ShiftRight(
					IntMath::Multiply(ScaledNextInRange, GameRandomLogic::Cosine(Runtime, DebrisAngle)), 10));
			const GameValue ScaledNextInRange2 = IntMath::Multiply(RandomOffset, Index2);
			const GameValue AdjustedScreenY = IntMath::Add(WidgetScreenY2,
				IntMath::ShiftRight(
					IntMath::Multiply(ScaledNextInRange2, GameRandomLogic::Sine(Runtime, DebrisAngle)), 11));
			SmokeCloudLogic::SpawnImmediateCloud(Runtime,
				SmokeCloud,
				Source,
				AdjustedScreenX,
				AdjustedScreenY,
				IntMath::Multiply(Index2, AttackRules::MeteorSmokeElevationStep),
				0,
				0);
			BattleSpriteLogic::SetHitFlashTicks(Runtime, SmokeCloud, Index2);
			BattleSpriteLogic::SetRemainingTicks(Runtime, SmokeCloud, Index2);
			Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), SmokeCloud);
		}
	}

	const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
	const GameValue ActorEffect = Runtime.New(Kind::ActorEffect);
	const GameValue Source4 = ActorEffectLogic::GetSource(Runtime, Self);
	ActorEffectLogic::SpawnActorEffect(Runtime,
		ActorEffect,
		Source4,
		Runtime.Intern(GameResource::AssetBZMAXXma),
		WidgetScreenX3,
		WidgetScreenY2,
		0,
		0,
		0);
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup, ActorEffect);
	const GameValue EnemyLayer2 = CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
	const GameValue ActorEffect2 = Runtime.New(Kind::ActorEffect);
	const GameValue Source5 = ActorEffectLogic::GetSource(Runtime, Self);
	ActorEffectLogic::SpawnActorEffect(Runtime,
		ActorEffect2,
		Source5,
		Runtime.Intern(GameResource::AssetBZMAXXma),
		WidgetScreenX3,
		WidgetScreenY2,
		0,
		1,
		0);
	Behavior::WidgetGroupAddChild(Runtime, EnemyLayer2, ActorEffect2);
}

void MonsterSpawnLogic::SpawnMonsterSpawn(Engine& Runtime, GameValue Self, GameValue Combatant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetCreateMonsterXma));
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Combatant);
	WidgetLogic::MoveTo(Runtime, Self, ScreenX, IntMath::Add(Behavior::WidgetScreenY(Runtime, Combatant), 1));
}

void MonsterSpawnLogic::SpawnRelativeToMonster(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue OffsetX, GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetCreateMonsterXma));
	const GameValue AdjustedCombatant = IntMath::Add(Behavior::WidgetScreenX(Runtime, Combatant), OffsetX);
	WidgetLogic::MoveTo(
		Runtime, Self, AdjustedCombatant, IntMath::Add(Behavior::WidgetScreenY(Runtime, Combatant), OffsetY));
}

void RockEffectLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void RockEffectLogic::SpawnRockEffect(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue OffsetX,
	GameValue StartTick,
	GameValue Lifetime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetSHITOUXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	Behavior::AnimatedSpriteStartAction(
		Runtime, Self, GameRandomLogic::NextBelow(Runtime, RandomRanges::RockEffectSpawnExclusiveMax));
	Runtime.Field(Self, FieldId::RockEffectOriginX) = SpawnX;
	Runtime.Field(Self, FieldId::RockEffectOriginY) = SpawnY;
	BattleSpriteLogic::SetElevation(Runtime, Self, 1);
	Runtime.Field(Self, FieldId::RockEffectOffsetY) = 0;
	Runtime.Field(Self, FieldId::RockEffectOffsetX) = OffsetX;
	Runtime.Field(Self, FieldId::RockEffectElapsedTicks) = StartTick;
	Runtime.Field(Self, FieldId::RockEffectDuration) = Lifetime;
}

void RockEffectLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);

	if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
	{
		if (Runtime.Field(Self, FieldId::RockEffectElapsedTicks) != 0)
		{
			const GameValue OffsetY = Runtime.Field(Self, FieldId::RockEffectOffsetY);
			Runtime.Field(Self, FieldId::RockEffectOffsetY) =
				IntMath::Add(OffsetY, Runtime.Field(Self, FieldId::RockEffectElapsedTicks));
			const GameValue OriginX = Runtime.Field(Self, FieldId::RockEffectOriginX);
			const GameValue OffsetY2 = Runtime.Field(Self, FieldId::RockEffectOffsetY);
			const GameValue AdjustedOriginX = IntMath::Add(OriginX,
				IntMath::ShiftRight(
					IntMath::Multiply(
						OffsetY2, GameRandomLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::RockEffectOffsetX))),
					10));
			const GameValue OriginY = Runtime.Field(Self, FieldId::RockEffectOriginY);
			const GameValue OffsetY3 = Runtime.Field(Self, FieldId::RockEffectOffsetY);
			WidgetLogic::MoveTo(Runtime,
				Self,
				AdjustedOriginX,
				IntMath::Add(OriginY,
					IntMath::ShiftRight(
						IntMath::Multiply(
							OffsetY3, GameRandomLogic::Sine(Runtime, Runtime.Field(Self, FieldId::RockEffectOffsetX))),
						11)));
		}

		const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
		BattleSpriteLogic::SetElevation(Runtime,
			Self,
			GameRandomLogic::Maximum(
				Runtime, 0, IntMath::Add(SpriteElevation, Runtime.Field(Self, FieldId::RockEffectDuration))));
		Runtime.Field(Self, FieldId::RockEffectDuration) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::RockEffectDuration), 1);

		if ((BattleSpriteLogic::GetElevation(Runtime, Self) > 0) &&
			(BattleSpriteLogic::GetElevation(Runtime, Self) < 320))
		{
			return;
		}
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void ScreenEffectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, Palette::White);

	switch (int(Runtime.Field(Self, FieldId::ScreenEffectEffectFrame)))
	{
		case 0:
		{
			if (WidgetLogic::Height(Runtime, Self) < 240)
			{
				WidgetLogic::ResizeBy(Runtime, Self, 0, 10);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, WidgetLogic::Height(Runtime, Self));
				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
				DrawingContextLogic::DrawLine(Runtime,
					Context,
					ScreenX,
					AdjustedScreenY,
					WidgetScreenX2,
					IntMath::Add(WidgetScreenY2, WidgetLogic::Height(Runtime, Self)));
				return;
			}

			Runtime.Field(Self, FieldId::ScreenEffectEffectFrame) = 1;
			return;
		}
		case 1:
		{
			if (WidgetLogic::Width(Runtime, Self) < 240)
			{
				WidgetLogic::ResizeBy(Runtime, Self, 10, 0);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, WidgetLogic::Width(Runtime, Self));
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, WidgetLogic::Height(Runtime, Self));
				const GameValue EffectDiameter = IntMath::ShiftLeft(WidgetLogic::Width(Runtime, Self), 1);
				DrawingContextLogic::FillArc(Runtime,
					Context,
					AdjustedScreenX,
					AdjustedScreenY,
					EffectDiameter,
					IntMath::ShiftLeft(WidgetLogic::Height(Runtime, Self), 1));
				return;
			}

			Runtime.Field(Self, FieldId::ScreenEffectEffectFrame) = 2;
			return;
		}
		case 2:
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, WidgetLogic::Width(Runtime, Self));
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, WidgetLogic::Height(Runtime, Self));
			const GameValue EffectDiameter = IntMath::ShiftLeft(WidgetLogic::Width(Runtime, Self), 1);
			DrawingContextLogic::FillRectangle(Runtime,
				Context,
				AdjustedScreenX,
				AdjustedScreenY,
				EffectDiameter,
				IntMath::ShiftLeft(WidgetLogic::Height(Runtime, Self), 1));
			return;
		}
		default:
		{
			return;
		}
	}
}

void ScreenEffectLogic::SpawnScreenEffect(Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
}

bool SlashEffectLogic::IsDrawEnabled(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleSpriteLogic::IsDrawEnabled(Runtime, Self) == 0)
	{
		return false;
	}

	return BattleSpriteLogic::GetHitFlashTicks(Runtime, Self) <= 0;
}

void SlashEffectLogic::SpawnBasicSlash(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue ActionIndex, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlashEffectLogic::SpawnDirectionalSlash(Runtime, Self, Combatant, 0, ActionIndex, Facing);
}

void SlashEffectLogic::SpawnDirectionalSlash(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue OffsetY, GameValue ActionIndex, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlashEffectLogic::SpawnSlashEffect(Runtime, Self, Combatant, 0, OffsetY, ActionIndex, Facing);
}

void SlashEffectLogic::SpawnSlashEffect(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue ActionIndex,
	GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDirectionalEffect(
		Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetDg111Xma), ActionIndex, Facing);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, ActorEffectLogic::GetSource(Runtime, Self));
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, Runtime.Field(Self, FieldId::SlashEffectOffsetX));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, ActorEffectLogic::GetSource(Runtime, Self));
	WidgetLogic::MoveTo(Runtime,
		Self,
		AdjustedScreenX,
		IntMath::Add(IntMath::Add(ScreenY, Runtime.Field(Self, FieldId::SlashEffectOffsetY)), 1));
	BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, 0);
	BattleSpriteLogic::SetRemainingTicks(Runtime, Self, 0);
	Runtime.Field(Self, FieldId::SlashEffectOffsetX) = OffsetX;
	Runtime.Field(Self, FieldId::SlashEffectOffsetY) = OffsetY;
}

void SlashEffectLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, ActorEffectLogic::GetSource(Runtime, Self));
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, Runtime.Field(Self, FieldId::SlashEffectOffsetX));
	WidgetLogic::MoveTo(Runtime,
		Self,
		AdjustedScreenX,
		IntMath::Add(Behavior::WidgetScreenY(Runtime, ActorEffectLogic::GetSource(Runtime, Self)), 1));
	const GameValue SpriteElevation =
		BattleSpriteLogic::GetElevation(Runtime, ActorEffectLogic::GetSource(Runtime, Self));
	BattleSpriteLogic::SetElevation(
		Runtime, Self, IntMath::Subtract(SpriteElevation, Runtime.Field(Self, FieldId::SlashEffectOffsetY)));
	BattleSpriteLogic::Tick(Runtime, Self);
}

void SmokeCloudLogic::SpawnImmediateCloud(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Elevation,
	GameValue OriginX,
	GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SmokeCloudLogic::SpawnSmokeCloud(Runtime, Self, Combatant, SpawnX, SpawnY, Elevation, OriginX, OriginY, 0);
}

void SmokeCloudLogic::SpawnSmokeCloud(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Elevation,
	GameValue RadialSpeed,
	GameValue Angle,
	GameValue RiseSpeed)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetYANWUXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::SetElevation(Runtime, Self, Elevation);
	Runtime.Field(Self, FieldId::SmokeCloudRadialSpeed) = RadialSpeed;
	Runtime.Field(Self, FieldId::SmokeCloudAngle) = Angle;
	Runtime.Field(Self, FieldId::SmokeCloudStartX) = SpawnX;
	Runtime.Field(Self, FieldId::SmokeCloudStartY) = SpawnY;
	Runtime.Field(Self, FieldId::SmokeCloudRiseSpeed) = RiseSpeed;
	Runtime.Field(Self, FieldId::SmokeCloudDistance) = Runtime.Field(Self, FieldId::SmokeCloudRadialSpeed);
}

void SmokeCloudLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::SmokeCloudRadialSpeed) == 0)
	{
		return;
	}

	if (BattleSpriteLogic::GetHitFlashTicks(Runtime, Self) > 0)
	{
		return;
	}

	const GameValue PreviousDistance = Runtime.Field(Self, FieldId::SmokeCloudDistance);
	Runtime.Field(Self, FieldId::SmokeCloudDistance) =
		IntMath::Add(PreviousDistance, Runtime.Field(Self, FieldId::SmokeCloudRadialSpeed));
	const GameValue StartX = Runtime.Field(Self, FieldId::SmokeCloudStartX);
	const GameValue HorizontalDistance = Runtime.Field(Self, FieldId::SmokeCloudDistance);
	const GameValue ParticleX = IntMath::Add(StartX,
		IntMath::ShiftRight(IntMath::Multiply(HorizontalDistance,
								GameRandomLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::SmokeCloudAngle))),
			10));
	const GameValue StartY = Runtime.Field(Self, FieldId::SmokeCloudStartY);
	const GameValue LaneDistance = Runtime.Field(Self, FieldId::SmokeCloudDistance);
	WidgetLogic::MoveTo(Runtime,
		Self,
		ParticleX,
		IntMath::Add(StartY,
			IntMath::ShiftRight(IntMath::Multiply(LaneDistance,
									GameRandomLogic::Sine(Runtime, Runtime.Field(Self, FieldId::SmokeCloudAngle))),
				11)));
	const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
	BattleSpriteLogic::SetElevation(
		Runtime, Self, IntMath::Add(SpriteElevation, Runtime.Field(Self, FieldId::SmokeCloudRiseSpeed)));
}

void SmokeEffectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Draw(Runtime, Self, Context);
}

void SmokeEffectLogic::SpawnGroundSmoke(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue RadialSpeed,
	GameValue Angle)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SmokeEffectLogic::SpawnSmokeEffect(Runtime, Self, Combatant, SpawnX, SpawnY, 0, RadialSpeed, Angle);
}

void SmokeEffectLogic::SpawnImpactSmoke(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SmokeEffectLogic::SpawnGroundSmoke(Runtime, Self, Combatant, SpawnX, SpawnY, 1, 0);
}

void SmokeEffectLogic::SpawnSmokeEffect(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue Elevation,
	GameValue RadialSpeed,
	GameValue Angle)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Runtime.Intern(GameResource::AssetSmockXma));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
	BattleSpriteLogic::SetElevation(Runtime, Self, Elevation);
	Runtime.Field(Self, FieldId::SmokeEffectRadialSpeed) = RadialSpeed;
	Runtime.Field(Self, FieldId::SmokeEffectAngle) = Angle;
	Runtime.Field(Self, FieldId::SmokeEffectStartX) = SpawnX;
	Runtime.Field(Self, FieldId::SmokeEffectStartY) = SpawnY;
}

void SmokeEffectLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::Tick(Runtime, Self);
	BattleSpriteLogic::SetElevation(
		Runtime, Self, IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::SmokeRiseSpeed));

	if (Runtime.Field(Self, FieldId::SmokeEffectRadialSpeed) == 0)
	{
		return;
	}

	const GameValue PreviousDistance = Runtime.Field(Self, FieldId::SmokeEffectDistance);
	Runtime.Field(Self, FieldId::SmokeEffectDistance) =
		IntMath::Add(PreviousDistance, Runtime.Field(Self, FieldId::SmokeEffectRadialSpeed));
	const GameValue StartX = Runtime.Field(Self, FieldId::SmokeEffectStartX);
	const GameValue HorizontalDistance = Runtime.Field(Self, FieldId::SmokeEffectDistance);
	const GameValue ParticleX = IntMath::Add(StartX,
		IntMath::ShiftRight(IntMath::Multiply(HorizontalDistance,
								GameRandomLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::SmokeEffectAngle))),
			10));
	const GameValue StartY = Runtime.Field(Self, FieldId::SmokeEffectStartY);
	const GameValue LaneDistance = Runtime.Field(Self, FieldId::SmokeEffectDistance);
	WidgetLogic::MoveTo(Runtime,
		Self,
		ParticleX,
		IntMath::Add(StartY,
			IntMath::ShiftRight(IntMath::Multiply(LaneDistance,
									GameRandomLogic::Sine(Runtime, Runtime.Field(Self, FieldId::SmokeEffectAngle))),
				11)));
}

void SummonSpriteLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue NextFrameIndex = IntMath::Add(Runtime.Field(Self, FieldId::SummonSpriteSummonIndex), 1);
	Runtime.Field(Self, FieldId::SummonSpriteSummonIndex) = Runtime.Remainder(
		NextFrameIndex, Runtime.Length(Runtime.Static(Kind::SummonSprite, Shared::SummonSpriteFrameOrder)));
	Scope.FollowWidget(Self, Context, Behavior::WidgetScreenX(Runtime, Self), Behavior::WidgetScreenY(Runtime, Self));
	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue ShadowLeft =
		IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::SummonSpriteDrawScreenXInset);
	DrawingContextLogic::FillArc(Runtime,
		Context,
		ShadowLeft,
		IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Self), LayoutRules::SummonSpriteDrawScreenYInset),
		LayoutRules::SummonSpriteShadowWidth,
		LayoutRules::SummonSpriteShadowHeight);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue FrameOrder = Runtime.Static(Kind::SummonSprite, Shared::SummonSpriteFrameOrder);
	Behavior::AnimatedSpriteDrawAt(Runtime,
		Self,
		Context,
		ScreenX,
		IntMath::Add(ScreenY, Runtime.At(FrameOrder, Runtime.Field(Self, FieldId::SummonSpriteSummonIndex))),
		0);
}

void SummonSpriteLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SummonSprite, __FUNCTION__);

	Runtime.Static(Kind::SummonSprite, Shared::SummonSpriteFrameOrder) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::SummonSpriteFrameOrder);
}

void SummonSpriteLogic::SpawnSummonSprite(Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, Self, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetShimengshiXma)));
	WidgetLogic::MoveTo(Runtime, Self, SpawnX, SpawnY);
}
