#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue HeroActorLogic::Accuracy(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetAccuracyBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

void HeroActorLogic::AddExperience(Engine& Runtime, GameValue Self, GameValue ExperienceGain)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroStatsLogic::AddExperience(Runtime, Runtime.Field(Self, FieldId::HeroActorStats), ExperienceGain);
	const GameValue Experience = HeroStatsLogic::GetExperience(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));

	if (Experience < HeroStatsLogic::ExperienceThreshold(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)))
	{
		return;
	}

	Behavior::HeroActorAddLevelUpEffect(Runtime, Self);
	HeroStatsLogic::SetExperience(Runtime, Runtime.Field(Self, FieldId::HeroActorStats), 0);
}

void HeroActorLogic::AddLevelUpEffect(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroStatsLogic::LevelUp(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
	HeroStatsLogic::Recalculate(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
	CombatantLogic::RestoreHealth(Runtime, Self);

	if (CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)) != 0)
	{
		const GameValue EffectLayer = CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue LevelUpEffect = Runtime.New(Kind::LevelUpEffect);
		LevelUpEffectLogic::SpawnLevelUpEffect(Runtime, LevelUpEffect, Self);
		Behavior::WidgetGroupAddChild(Runtime, EffectLayer, LevelUpEffect);
	}

	CombatLogic::OnHeroLevelUp(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self), Self);
}

void HeroActorLogic::AssignSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue HeroActorLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetAttackPower(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::BaseResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetBaseResistance(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::BuildElementalHit(Engine& Runtime,
	GameValue Self,
	GameValue CenterX,
	GameValue CenterY,
	GameValue CenterZ,
	GameValue HalfWidth,
	GameValue LaneRadius,
	GameValue VerticalRadius,
	GameValue ExtraFire,
	GameValue ExtraIce,
	GameValue ExtraLightning,
	GameValue Knockback,
	GameValue LaunchSpeed,
	GameValue ReactionTicks,
	GameValue StunTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HitTest = Runtime.New(Kind::HitTest);
	const GameValue FireDamage = LongMath::Add(HeroActorLogic::FireDamage(Runtime, Self), ExtraFire);
	const GameValue IceDamage = LongMath::Add(HeroActorLogic::IceDamage(Runtime, Self), ExtraIce);
	const GameValue LightningDamage = LongMath::Add(HeroActorLogic::LightningDamage(Runtime, Self), ExtraLightning);
	const GameValue DemonDamageBonus =
		HeroStatsLogic::GetDemonDamageBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
	HitTestLogic::DefineHitVolume(Runtime,
		HitTest,
		Self,
		CenterX,
		CenterY,
		CenterZ,
		HalfWidth,
		LaneRadius,
		VerticalRadius,
		0,
		FireDamage,
		IceDamage,
		LightningDamage,
		DemonDamageBonus,
		HeroStatsLogic::GetUndeadDamageBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)),
		Knockback,
		LaunchSpeed,
		ReactionTicks,
		StunTicks);
	return HitTest;
}

GameValue HeroActorLogic::BuildPhysicalHit(Engine& Runtime,
	GameValue Self,
	GameValue CenterX,
	GameValue CenterY,
	GameValue CenterZ,
	GameValue HalfWidth,
	GameValue LaneRadius,
	GameValue VerticalRadius,
	GameValue PhysicalDamage,
	GameValue Knockback,
	GameValue LaunchSpeed,
	GameValue ReactionTicks,
	GameValue StunTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HitTest = Runtime.New(Kind::HitTest);
	const GameValue FireDamage = HeroActorLogic::FireDamage(Runtime, Self);
	const GameValue IceDamage = HeroActorLogic::IceDamage(Runtime, Self);
	const GameValue LightningDamage = HeroActorLogic::LightningDamage(Runtime, Self);
	const GameValue DemonDamageBonus =
		HeroStatsLogic::GetDemonDamageBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
	HitTestLogic::DefineHitVolume(Runtime,
		HitTest,
		Self,
		CenterX,
		CenterY,
		CenterZ,
		HalfWidth,
		LaneRadius,
		VerticalRadius,
		PhysicalDamage,
		FireDamage,
		IceDamage,
		LightningDamage,
		DemonDamageBonus,
		HeroStatsLogic::GetUndeadDamageBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)),
		Knockback,
		LaunchSpeed,
		ReactionTicks,
		StunTicks);
	return HitTest;
}

GameValue HeroActorLogic::CalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Damage = CombatantLogic::CalculateDamage(Runtime, Self, Hit);

	if (Runtime.Is(HitTestLogic::Attacker(Runtime, Hit), Kind::EnemyActor) != 0)
	{
		const GameValue Attacker = HitTestLogic::Attacker(Runtime, Hit);
		Runtime.Check(Attacker, Kind::EnemyActor);

		if ((HeroStatsLogic::GetDemonReduction(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)) > 0) &&
			(EnemyActorLogic::EnemyType(Runtime, Attacker) == 0))
		{
			Damage = GameRandomLogic::ScaleLong(Runtime,
				IntMath::Subtract(CombatUnits::BasisPoints,
					HeroStatsLogic::GetDemonReduction(Runtime, Runtime.Field(Self, FieldId::HeroActorStats))),
				CombatUnits::BasisPoints,
				Damage);
		}

		if ((HeroStatsLogic::GetUndeadReduction(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)) > 0) &&
			(EnemyActorLogic::EnemyType(Runtime, Attacker) == 1))
		{
			Damage = GameRandomLogic::ScaleLong(Runtime,
				IntMath::Subtract(CombatUnits::BasisPoints,
					HeroStatsLogic::GetUndeadReduction(Runtime, Runtime.Field(Self, FieldId::HeroActorStats))),
				CombatUnits::BasisPoints,
				Damage);
		}
	}

	return Damage;
}

bool HeroActorLogic::CanBeHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanBeHit(Runtime, Self) == 0)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::HeroActorHitCooldown) <= 0;
}

GameValue HeroActorLogic::CreateCurrentHero(Engine& Runtime, GameValue Combat)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	return HeroActorLogic::CreateHeroByClass(
		Runtime, Combat, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime)));
}

GameValue HeroActorLogic::CreateHeroByClass(Engine& Runtime, GameValue Combat, GameValue Profession)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	switch (int(Profession))
	{
		case 0:
		{
			const GameValue RageHero = Runtime.New(Kind::RageHero);
			RageHeroLogic::InitializeKnight(Runtime, RageHero, Combat);
			return RageHero;
		}
		case 1:
		{
			const GameValue EnergyHero = Runtime.New(Kind::EnergyHero);
			EnergyHeroLogic::InitializeHunter(Runtime, EnergyHero, Combat);
			return EnergyHero;
		}
		case 2:
		{
			const GameValue ManaHero = Runtime.New(Kind::ManaHero);
			ManaHeroLogic::InitializeWitch(Runtime, ManaHero, Combat);
			return ManaHero;
		}
		default:
		{
			const GameValue RageHero = Runtime.New(Kind::RageHero);
			RageHeroLogic::InitializeKnight(Runtime, RageHero, Combat);
			return RageHero;
		}
	}
}

GameValue HeroActorLogic::CriticalChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetCriticalChance(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::CriticalMultiplier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetCriticalMultiplier(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::CurrentHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatantLogic::Health(Runtime, Self);
}

GameValue HeroActorLogic::CurrentHero(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	return Runtime.Static(Kind::HeroActor, Shared::ActiveHeroActor);
}

void HeroActorLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::Draw(Runtime, Self, Context);

	if (Runtime.Field(Self, FieldId::HeroActorSkillState) <= 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::HeroActorSkillState) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::HeroActorSkillState), 1);

	if (AnimatedSpriteLogic::IsLastFrame(Runtime, Runtime.Field(Self, FieldId::HeroActorAnimatedSprite)) == 0)
	{
		Behavior::AnimatedSpriteTick(Runtime, Runtime.Field(Self, FieldId::HeroActorAnimatedSprite));
	}

	const GameValue AnimatedSprite = Runtime.Field(Self, FieldId::HeroActorAnimatedSprite);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, AnimatedSprite, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
	Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::HeroActorAnimatedSprite), Context);
}

GameValue HeroActorLogic::Evasion(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetEvasion(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::Experience(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetExperience(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::ExperienceThreshold(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::ExperienceThreshold(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::FireDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FireBonus = HeroStatsLogic::GetFireBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
	return GameRandomLogic::ScaleLong(Runtime,
		FireBonus,
		CombatUnits::BasisPoints,
		HeroStatsLogic::GetElementBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)));
}

GameValue HeroActorLogic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetFireResistance(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::GetLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::Level(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::GetResource(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroActorResource);
}

GameValue HeroActorLogic::GetSkillState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroActorSkillState);
}

GameValue HeroActorLogic::GetStats(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroActorStats);
}

GameValue HeroActorLogic::GetWeaponIconGroup(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroActorWeaponIconGroup);
}

GameValue HeroActorLogic::HeroScreenX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::WidgetScreenX(Runtime, Self);
}

GameValue HeroActorLogic::HitHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 28;
}

GameValue HeroActorLogic::HitOffsetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 16;
}

GameValue HeroActorLogic::HitOffsetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 4;
}

GameValue HeroActorLogic::HorizontalBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue HeroActorLogic::IceDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue IceBonus = HeroStatsLogic::GetIceBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
	return GameRandomLogic::ScaleLong(Runtime,
		IceBonus,
		CombatUnits::BasisPoints,
		HeroStatsLogic::GetElementBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)));
}

GameValue HeroActorLogic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetIceResistance(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

void HeroActorLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	Runtime.Static(Kind::HeroActor, Shared::ActiveHeroActor) = 0;
}

void HeroActorLogic::InitializeHeroActorState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	Runtime.SetSpriteMotion(Self, SpriteMotion::Rigid);

	CombatantLogic::InitializeCombatantState(Runtime, Self, Combat, Text);
	Behavior::BattleSpriteSetMoveSpeed(Runtime, Self, CombatRules::PlayerMoveSpeed);
	Runtime.Field(Self, FieldId::HeroActorStats) = SaveGameLogic::CurrentHero(Runtime);
	CombatantLogic::RestoreHealth(Runtime, Self);
	HeroActorLogic::ResetResource(Runtime, Self);
	HeroActorLogic::RefreshEquipment(Runtime, Self);
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(Runtime,
		AnimatedSprite,
		AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetDEADknightXma)));
	Runtime.Field(Self, FieldId::HeroActorAnimatedSprite) = AnimatedSprite;
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::HeroActorAnimatedSprite), 6);
}

bool HeroActorLogic::IsSkillReady(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::HeroActorSkillState) <= 0;
}

GameValue HeroActorLogic::LightningDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LightningBonus =
		HeroStatsLogic::GetLightningBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
	return GameRandomLogic::ScaleLong(Runtime,
		LightningBonus,
		CombatUnits::BasisPoints,
		HeroStatsLogic::GetElementBonus(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)));
}

GameValue HeroActorLogic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetLightningResistance(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::MaximumValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetMaxHealth(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

void HeroActorLogic::Move(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::CombatantCanMove(Runtime, Self) == 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::HeroActorMoving) = 1;

	if (DeltaX != 0)
	{
		if (DeltaX > 0)
		{
			BattleSpriteLogic::FaceDirection(Runtime, Self, 0);
		}
		else
		{
			BattleSpriteLogic::FaceDirection(Runtime, Self, 2);
		}
	}

	WidgetLogic::MoveBy(Runtime, Self, DeltaX, DeltaY);
}

GameValue HeroActorLogic::MovementLimitX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorBounds) == 0)
	{
		return CombatantLogic::MovementLimitX(Runtime, Self);
	}

	return Runtime.Field(Runtime.Field(Self, FieldId::HeroActorBounds), FieldId::BoundsWidth);
}

GameValue HeroActorLogic::MovementLimitY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorBounds) == 0)
	{
		return CombatantLogic::MovementLimitY(Runtime, Self);
	}

	return Runtime.Field(Runtime.Field(Self, FieldId::HeroActorBounds), FieldId::BoundsHeight);
}

GameValue HeroActorLogic::MovementMinimumX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorBounds) == 0)
	{
		return CombatantLogic::MovementMinimumX(Runtime, Self);
	}

	return Runtime.Field(Runtime.Field(Self, FieldId::HeroActorBounds), FieldId::BoundsLeft);
}

GameValue HeroActorLogic::MovementMinimumY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorBounds) == 0)
	{
		return CombatantLogic::MovementMinimumY(Runtime, Self);
	}

	return Runtime.Field(Runtime.Field(Self, FieldId::HeroActorBounds), FieldId::BoundsTop);
}

void HeroActorLogic::OnActionComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) != 4)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 4);
	}

	Behavior::CombatAddDefeatCountdown(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
}

void HeroActorLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
}

bool HeroActorLogic::OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroStatsLogic::GetLifeSteal(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)) > 0)
	{
		CombatantLogic::Heal(Runtime,
			Self,
			GameRandomLogic::ScaleLong(Runtime,
				HeroStatsLogic::GetLifeSteal(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)),
				CombatRules::LifeStealDivisor,
				Damage));
	}

	if (Behavior::CombatantCanBeStunned(Runtime, Attacker) == 0)
	{
		return false;
	}

	if (LongMath::Compare(HeroStatsLogic::GetStunChance(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)), 0) <= 0)
	{
		return false;
	}

	const GameValue StunRoll = GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints);

	if (LongMath::Compare(
			StunRoll, HeroStatsLogic::GetStunChance(Runtime, Runtime.Field(Self, FieldId::HeroActorStats))) >= 0)
	{
		return false;
	}

	CombatantLogic::ApplyStun(Runtime, Attacker, AttackRules::HeroActorOnDamageStunTicks);
	return false;
}

void HeroActorLogic::ProcessHit(Engine& Runtime, GameValue Self, GameValue HitTest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CopyEnemies = CombatLogic::CopyEnemies(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));

	for (GameValue Index = 0; Index < Runtime.Length(CopyEnemies); Index = IntMath::Add(Index, 1))
	{
		const GameValue Element = Runtime.At(CopyEnemies, Index);
		Runtime.Check(Element, Kind::EnemyActor);
		CombatantLogic::ResolveHit(Runtime, Self, HitTest, Element);
	}
}

GameValue HeroActorLogic::ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::CountHitTaken(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
	return CombatantLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
}

GameValue HeroActorLogic::RecoverHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HealingAmount = GameRandomLogic::ScaleLong(Runtime,
		CombatRules::PotionHealingPercent,
		100,
		HeroStatsLogic::GetMaxHealth(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)));
	CombatantLogic::Heal(Runtime, Self, HealingAmount);
	return HealingAmount;
}

void HeroActorLogic::RefreshEquipment(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroActorWeaponIconGroup) =
		EquipmentLogic::IconGroup(Runtime, SaveGameLogic::EquippedItem(Runtime, 0));
}

void HeroActorLogic::RefreshSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void HeroActorLogic::ResetResource(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroActorResource) =
		HeroStatsLogic::GetMaxResource(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

GameValue HeroActorLogic::ResourceCapacity(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetMaxResource(Runtime, Runtime.Field(Self, FieldId::HeroActorStats));
}

void HeroActorLogic::RestoreResource(Engine& Runtime, GameValue Self, GameValue ResourceGain)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RestoredResource = LongMath::Add(Runtime.Field(Self, FieldId::HeroActorResource), ResourceGain);
	Runtime.Field(Self, FieldId::HeroActorResource) = GameRandomLogic::MinimumLong(Runtime,
		RestoredResource,
		HeroStatsLogic::GetMaxResource(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)));
}

void HeroActorLogic::SetActiveHero(Engine& Runtime, GameValue HeroActor)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	Runtime.Static(Kind::HeroActor, Shared::ActiveHeroActor) = HeroActor;
}

void HeroActorLogic::SetMovementBounds(Engine& Runtime, GameValue Self, GameValue Bounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroActorBounds) = Bounds;
}

void HeroActorLogic::SpendResource(Engine& Runtime, GameValue Self, GameValue Cost)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroActorResource) = GameRandomLogic::ClampToZero(
		Runtime, 0, LongMath::Subtract(Runtime.Field(Self, FieldId::HeroActorResource), Cost));
}

void HeroActorLogic::TakeDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::SetHealth(Runtime, Self, LongMath::Subtract(CombatantLogic::Health(Runtime, Self), Damage));
	const GameValue Health = CombatantLogic::Health(Runtime, Self);
	GameValue HealthFraction = GameRandomLogic::ScaleLong(Runtime,
		Health,
		HeroStatsLogic::GetMaxHealth(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)),
		CombatUnits::BasisPoints);

	while (SaveGameLogic::PotionCount(Runtime) > 0)
	{
		if (LongMath::Compare(HealthFraction, CombatRules::AutoPotionThreshold) >= 0)
		{
			return;
		}

		CombatLogic::RefreshShortcuts(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue RestoredHealth = CombatantLogic::Health(Runtime, Self);
		HealthFraction = GameRandomLogic::ScaleLong(Runtime,
			RestoredHealth,
			HeroStatsLogic::GetMaxHealth(Runtime, Runtime.Field(Self, FieldId::HeroActorStats)),
			CombatUnits::BasisPoints);
	}
}

void HeroActorLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorHitCooldown) > 0)
	{
		Runtime.Field(Self, FieldId::HeroActorHitCooldown) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::HeroActorHitCooldown), 1);
		const GameValue CooldownPhase =
			Runtime.Remainder(Runtime.Field(Self, FieldId::HeroActorHitCooldown), Timing::DamageBlinkInterval) == 0;
		WidgetLogic::SetDrawEnabled(Runtime, Self, CooldownPhase);
	}

	BattleSpriteLogic::Tick(Runtime, Self);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::HeroActorMoving) == 0)
			{
				return;
			}

			Behavior::AnimatedSpriteStartAction(Runtime, Self, 1);
			return;
		}
		case 1:
		{
			if (Runtime.Field(Self, FieldId::HeroActorMoving) == 0)
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			}

			Runtime.Field(Self, FieldId::HeroActorMoving) = 0;
			return;
		}
		default:
		{
			return;
		}
	}
}

void HeroActorLogic::UpdateAnimation(Engine& Runtime, GameValue Self, GameValue SkillState)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroActorSkillState) = SkillState;
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::HeroActorAnimatedSprite), 6);
}

void HeroActorLogic::UseSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}
