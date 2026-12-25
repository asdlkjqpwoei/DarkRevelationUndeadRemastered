#include "Behavior.h"

void Behavior::AnimatedSpriteDraw(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::LevelUpEffect:
	case Kind::ActorEffect:
	case Kind::BattleSprite:
	case Kind::AttackEffect:
	case Kind::FireBurst:
	case Kind::ImpactTrail:
	case Kind::FireTrail:
	case Kind::FireWave:
	case Kind::BladeWave:
	case Kind::SlashEffect:
	case Kind::IceProjectile:
	case Kind::FireSpell:
	case Kind::MeteorSpell:
	case Kind::BossFlame:
	case Kind::IceBurst:
	case Kind::IceShard:
	case Kind::FireBlast:
	case Kind::SmokeCloud:
	case Kind::BossBolt:
	case Kind::BossFlameTrail:
	case Kind::MonsterSpawn:
	case Kind::BossDeath:
	case Kind::BlastProjectile:
	case Kind::BossOrb:
	case Kind::ChainedOrb:
	case Kind::FlameSprite:
	case Kind::OrbProjectile:
	case Kind::BossSpark:
	case Kind::BossStrike:
	case Kind::ShadowProjectile:
	case Kind::EnemyProjectile:
	case Kind::EnemySpawn:
	case Kind::AreaAttack:
	case Kind::HeroGlow:
	case Kind::ArrowAttack:
	case Kind::BladeAttack:
	case Kind::FireAttack:
	case Kind::RockEffect:
	case Kind::HitEffect:
		return BattleSpriteLogic::Draw(Runtime, Self, Context);
	case Kind::BossShot:
		return BossShotLogic::Draw(Runtime, Self, Context);
	case Kind::BossVolley:
		return BossVolleyLogic::Draw(Runtime, Self, Context);
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return CombatantLogic::Draw(Runtime, Self, Context);
	case Kind::DirectionPrompt:
		return DirectionPromptLogic::Draw(Runtime, Self, Context);
	case Kind::EnemyArrow:
		return EnemyArrowLogic::Draw(Runtime, Self, Context);
	case Kind::EnergyHero:
		return EnergyHeroLogic::Draw(Runtime, Self, Context);
	case Kind::HeroActor:
		return HeroActorLogic::Draw(Runtime, Self, Context);
	case Kind::ManaHero:
		return ManaHeroLogic::Draw(Runtime, Self, Context);
	case Kind::RageHero:
		return RageHeroLogic::Draw(Runtime, Self, Context);
	case Kind::SmokeEffect:
		return SmokeEffectLogic::Draw(Runtime, Self, Context);
	case Kind::SummonSprite:
		return SummonSpriteLogic::Draw(Runtime, Self, Context);
	default:
		return AnimatedSpriteLogic::Draw(Runtime, Self, Context);
	}
}

void Behavior::AnimatedSpriteDrawAt(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TransformMode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
	default:
		return AnimatedSpriteLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
	}
}

void Behavior::AnimatedSpriteOnActionFinished(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::LevelUpEffect:
	case Kind::ActorEffect:
	case Kind::AttackEffect:
	case Kind::SmokeEffect:
	case Kind::ImpactTrail:
	case Kind::SlashEffect:
	case Kind::FireSpell:
	case Kind::BossFlame:
	case Kind::IceBurst:
	case Kind::FireBlast:
	case Kind::SmokeCloud:
	case Kind::BossFlameTrail:
	case Kind::MonsterSpawn:
	case Kind::BossDeath:
	case Kind::BlastProjectile:
	case Kind::ChainedOrb:
	case Kind::OrbProjectile:
	case Kind::ShadowProjectile:
	case Kind::EnemyProjectile:
	case Kind::EnemySpawn:
	case Kind::AreaAttack:
	case Kind::HeroGlow:
	case Kind::HitEffect:
		return ActorEffectLogic::OnActionFinished(Runtime, Self);
	case Kind::ArrowAttack:
		return ArrowAttackLogic::OnActionFinished(Runtime, Self);
	case Kind::BattleSprite:
		return BattleSpriteLogic::OnActionFinished(Runtime, Self);
	case Kind::BladeAttack:
		return BladeAttackLogic::OnActionFinished(Runtime, Self);
	case Kind::BladeWave:
		return BladeWaveLogic::OnActionFinished(Runtime, Self);
	case Kind::BossBolt:
		return BossBoltLogic::OnActionFinished(Runtime, Self);
	case Kind::BossOrb:
		return BossOrbLogic::OnActionFinished(Runtime, Self);
	case Kind::BossShot:
		return BossShotLogic::OnActionFinished(Runtime, Self);
	case Kind::BossSpark:
		return BossSparkLogic::OnActionFinished(Runtime, Self);
	case Kind::BossSprite:
		return BossSpriteLogic::OnActionFinished(Runtime, Self);
	case Kind::BossStrike:
		return BossStrikeLogic::OnActionFinished(Runtime, Self);
	case Kind::BossVolley:
		return BossVolleyLogic::OnActionFinished(Runtime, Self);
	case Kind::CoinSprite:
		return CoinSpriteLogic::OnActionFinished(Runtime, Self);
	case Kind::Combatant:
	case Kind::HeroActor:
		return CombatantLogic::OnActionFinished(Runtime, Self);
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::OnActionFinished(Runtime, Self);
	case Kind::EnemyArrow:
		return EnemyArrowLogic::OnActionFinished(Runtime, Self);
	case Kind::EnemyPattern18:
		return EnemyPattern18Logic::OnActionFinished(Runtime, Self);
	case Kind::EnemyPattern19:
		return EnemyPattern19Logic::OnActionFinished(Runtime, Self);
	case Kind::EnemyPattern20:
		return EnemyPattern20Logic::OnActionFinished(Runtime, Self);
	case Kind::EnemyPattern22:
		return EnemyPattern22Logic::OnActionFinished(Runtime, Self);
	case Kind::EnemyPattern23:
		return EnemyPattern23Logic::OnActionFinished(Runtime, Self);
	case Kind::EnergyHero:
		return EnergyHeroLogic::OnActionFinished(Runtime, Self);
	case Kind::FireAttack:
		return FireAttackLogic::OnActionFinished(Runtime, Self);
	case Kind::FireBurst:
		return FireBurstLogic::OnActionFinished(Runtime, Self);
	case Kind::FireTrail:
		return FireTrailLogic::OnActionFinished(Runtime, Self);
	case Kind::FireWave:
		return FireWaveLogic::OnActionFinished(Runtime, Self);
	case Kind::FlameSprite:
		return FlameSpriteLogic::OnActionFinished(Runtime, Self);
	case Kind::HeroAura:
		return HeroAuraLogic::OnActionFinished(Runtime, Self);
	case Kind::IceProjectile:
		return IceProjectileLogic::OnActionFinished(Runtime, Self);
	case Kind::IceShard:
		return IceShardLogic::OnActionFinished(Runtime, Self);
	case Kind::ManaHero:
		return ManaHeroLogic::OnActionFinished(Runtime, Self);
	case Kind::MeteorSpell:
		return MeteorSpellLogic::OnActionFinished(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::OnActionFinished(Runtime, Self);
	case Kind::RockEffect:
		return RockEffectLogic::OnActionFinished(Runtime, Self);
	default:
		return AnimatedSpriteLogic::OnActionFinished(Runtime, Self);
	}
}

void Behavior::AnimatedSpriteOnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BladeWave:
		return BladeWaveLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::BossFlame:
		return BossFlameLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::BossFlameTrail:
		return BossFlameTrailLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::BossShot:
		return BossShotLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::BossStrike:
		return BossStrikeLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::BossVolley:
		return BossVolleyLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern0:
		return EnemyPattern0Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern12:
		return EnemyPattern12Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern15:
		return EnemyPattern15Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern18:
		return EnemyPattern18Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern19:
		return EnemyPattern19Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern20:
		return EnemyPattern20Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern21:
		return EnemyPattern21Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern22:
		return EnemyPattern22Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern23:
		return EnemyPattern23Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern3:
		return EnemyPattern3Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern6:
		return EnemyPattern6Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyPattern9:
		return EnemyPattern9Logic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnergyHero:
		return EnergyHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::FireBlast:
		return FireBlastLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::FireSpell:
		return FireSpellLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::IceBurst:
		return IceBurstLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::IceProjectile:
		return IceProjectileLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::ManaHero:
		return ManaHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::RageHero:
		return RageHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::ShadowProjectile:
		return ShadowProjectileLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	default:
		return AnimatedSpriteLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	}
}

void Behavior::AnimatedSpriteSetTransform(Engine& Runtime, GameValue Self, GameValue Transform)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::HeroActor:
	case Kind::LevelUpEffect:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
	case Kind::ActorEffect:
	case Kind::BattleSprite:
	case Kind::AttackEffect:
	case Kind::SmokeEffect:
	case Kind::FireBurst:
	case Kind::ImpactTrail:
	case Kind::FireTrail:
	case Kind::FireWave:
	case Kind::BladeWave:
	case Kind::SlashEffect:
	case Kind::IceProjectile:
	case Kind::FireSpell:
	case Kind::MeteorSpell:
	case Kind::BossFlame:
	case Kind::IceBurst:
	case Kind::IceShard:
	case Kind::FireBlast:
	case Kind::SmokeCloud:
	case Kind::BossBolt:
	case Kind::BossVolley:
	case Kind::BossFlameTrail:
	case Kind::MonsterSpawn:
	case Kind::BossDeath:
	case Kind::BlastProjectile:
	case Kind::BossOrb:
	case Kind::ChainedOrb:
	case Kind::FlameSprite:
	case Kind::OrbProjectile:
	case Kind::BossSpark:
	case Kind::BossStrike:
	case Kind::ShadowProjectile:
	case Kind::EnemyProjectile:
	case Kind::EnemySpawn:
	case Kind::BossShot:
	case Kind::EnemyArrow:
	case Kind::AreaAttack:
	case Kind::HeroGlow:
	case Kind::ArrowAttack:
	case Kind::BladeAttack:
	case Kind::FireAttack:
	case Kind::RockEffect:
	case Kind::HitEffect:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
	default:
		return AnimatedSpriteLogic::SetTransform(Runtime, Self, Transform);
	}
}

void Behavior::AnimatedSpriteStartAction(Engine& Runtime, GameValue Self, GameValue Action)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BossStrike:
		return BossStrikeLogic::StartAction(Runtime, Self, Action);
	default:
		return AnimatedSpriteLogic::StartAction(Runtime, Self, Action);
	}
}

void Behavior::AnimatedSpriteTick(Engine& Runtime, GameValue Sprite)
{
	switch (Runtime.ObjectKind(Sprite))
	{
	case Kind::ArrowAttack:
		return ArrowAttackLogic::Tick(Runtime, Sprite);
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::ActorEffect:
	case Kind::BattleSprite:
	case Kind::AttackEffect:
	case Kind::FireBurst:
	case Kind::FireTrail:
	case Kind::FireSpell:
	case Kind::BossFlame:
	case Kind::IceBurst:
	case Kind::IceShard:
	case Kind::FireBlast:
	case Kind::BossFlameTrail:
	case Kind::MonsterSpawn:
	case Kind::BossDeath:
	case Kind::BlastProjectile:
	case Kind::FlameSprite:
	case Kind::BossStrike:
	case Kind::ShadowProjectile:
	case Kind::EnemyProjectile:
	case Kind::EnemySpawn:
	case Kind::BossShot:
	case Kind::AreaAttack:
	case Kind::FireAttack:
	case Kind::HitEffect:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return BattleSpriteLogic::Tick(Runtime, Sprite);
	case Kind::BladeAttack:
		return BladeAttackLogic::Tick(Runtime, Sprite);
	case Kind::BladeWave:
		return BladeWaveLogic::Tick(Runtime, Sprite);
	case Kind::BossBolt:
		return BossBoltLogic::Tick(Runtime, Sprite);
	case Kind::BossOrb:
		return BossOrbLogic::Tick(Runtime, Sprite);
	case Kind::BossSpark:
		return BossSparkLogic::Tick(Runtime, Sprite);
	case Kind::BossVolley:
		return BossVolleyLogic::Tick(Runtime, Sprite);
	case Kind::CoinSprite:
		return CoinSpriteLogic::Tick(Runtime, Sprite);
	case Kind::DirectionPrompt:
		return DirectionPromptLogic::Tick(Runtime, Sprite);
	case Kind::EnemyArrow:
		return EnemyArrowLogic::Tick(Runtime, Sprite);
	case Kind::EnergyHero:
		return EnergyHeroLogic::Tick(Runtime, Sprite);
	case Kind::FireWave:
		return FireWaveLogic::Tick(Runtime, Sprite);
	case Kind::HeroActor:
	case Kind::RageHero:
		return HeroActorLogic::Tick(Runtime, Sprite);
	case Kind::HeroAura:
		return HeroAuraLogic::Tick(Runtime, Sprite);
	case Kind::HeroGlow:
		return HeroGlowLogic::Tick(Runtime, Sprite);
	case Kind::IceProjectile:
		return IceProjectileLogic::Tick(Runtime, Sprite);
	case Kind::ImpactTrail:
		return ImpactTrailLogic::Tick(Runtime, Sprite);
	case Kind::LevelUpEffect:
		return LevelUpEffectLogic::Tick(Runtime, Sprite);
	case Kind::ManaHero:
		return ManaHeroLogic::Tick(Runtime, Sprite);
	case Kind::MeteorSpell:
		return MeteorSpellLogic::Tick(Runtime, Sprite);
	case Kind::ChainedOrb:
	case Kind::OrbProjectile:
		return OrbProjectileLogic::Tick(Runtime, Sprite);
	case Kind::RockEffect:
		return RockEffectLogic::Tick(Runtime, Sprite);
	case Kind::SlashEffect:
		return SlashEffectLogic::Tick(Runtime, Sprite);
	case Kind::SmokeCloud:
		return SmokeCloudLogic::Tick(Runtime, Sprite);
	case Kind::SmokeEffect:
		return SmokeEffectLogic::Tick(Runtime, Sprite);
	case Kind::TownParticle:
		return TownParticleLogic::Tick(Runtime, Sprite);
	default:
		return AnimatedSpriteLogic::Tick(Runtime, Sprite);
	}
}

bool Behavior::AttackEffectOnHit(Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ArrowAttack:
		return ArrowAttackLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BladeAttack:
		return BladeAttackLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BladeWave:
		return BladeWaveLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BossBolt:
		return BossBoltLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BossFlame:
		return BossFlameLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BossFlameTrail:
		return BossFlameTrailLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BossOrb:
		return BossOrbLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BossShot:
		return BossShotLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BossSpark:
		return BossSparkLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::BossVolley:
		return BossVolleyLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::ChainedOrb:
		return ChainedOrbLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::EnemyArrow:
		return EnemyArrowLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::FireAttack:
		return FireAttackLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::FireBlast:
		return FireBlastLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::FireSpell:
		return FireSpellLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::FireWave:
		return FireWaveLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::IceBurst:
		return IceBurstLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::IceProjectile:
		return IceProjectileLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::IceShard:
		return IceShardLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::MeteorSpell:
		return MeteorSpellLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::OrbProjectile:
		return OrbProjectileLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::ShadowProjectile:
		return ShadowProjectileLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	default:
		return AttackEffectLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
	}
}

bool Behavior::AttackEffectShouldStopAfterHit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ArrowAttack:
		return ArrowAttackLogic::ShouldStopAfterHit(Runtime, Self);
	default:
		return AttackEffectLogic::ShouldStopAfterHit(Runtime, Self);
	}
}

bool Behavior::BattleSpriteCanTurn(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::HeroActor:
	case Kind::RageHero:
	case Kind::ManaHero:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return CombatantLogic::CanTurn(Runtime, Self);
	case Kind::EnergyHero:
		return EnergyHeroLogic::CanTurn(Runtime, Self);
	default:
		return BattleSpriteLogic::CanTurn(Runtime, Self);
	}
}

bool Behavior::BattleSpriteIsDrawEnabled(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::FlameSprite:
		return FlameSpriteLogic::IsDrawEnabled(Runtime, Self);
	case Kind::ImpactTrail:
	case Kind::SlashEffect:
		return SlashEffectLogic::IsDrawEnabled(Runtime, Self);
	default:
		return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
	}
}

void Behavior::BattleSpriteSetMoveSpeed(Engine& Runtime, GameValue Self, GameValue MoveSpeed)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ChainedOrb:
	case Kind::OrbProjectile:
		return OrbProjectileLogic::SetMoveSpeed(Runtime, Self, MoveSpeed);
	default:
		return BattleSpriteLogic::SetMoveSpeed(Runtime, Self, MoveSpeed);
	}
}

void Behavior::BattleSpriteUpdateActor(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::UpdateActor(Runtime, Self);
	default:
		return BattleSpriteLogic::UpdateActor(Runtime, Self);
	}
}

void Behavior::BattleSpriteUpdateMotion(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return CombatantLogic::AddSmokeEffect(Runtime, Self);
	default:
		return BattleSpriteLogic::UpdateMotion(Runtime, Self);
	}
}

void Behavior::ChoiceListActivate(Engine& Runtime, GameValue Self, GameValue SelectedLabel)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ChoiceMenu:
		return ChoiceMenuLogic::Activate(Runtime, Self, SelectedLabel);
	case Kind::ItemActions:
		return ItemActionsLogic::Activate(Runtime, Self, SelectedLabel);
	case Kind::SkillActions:
		return SkillActionsLogic::HandleSkillChoice(Runtime, Self, SelectedLabel);
	case Kind::StageChoices:
		return StageChoicesLogic::Activate(Runtime, Self, SelectedLabel);
	case Kind::TownChoices:
		return TownChoicesLogic::Activate(Runtime, Self, SelectedLabel);
	default:
		return ChoiceListLogic::Activate(Runtime, Self, SelectedLabel);
	}
}

void Behavior::ChoiceListSelectionChanged(
	Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::TownChoices:
	case Kind::SkillActions:
	case Kind::ItemActions:
	case Kind::ChoiceMenu:
		return ChoiceMenuLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
	case Kind::PanelChoices:
		return PanelChoicesLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
	case Kind::StageChoices:
		return StageChoicesLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
	default:
		return ChoiceListLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
	}
}

void Behavior::CombatAddDefeatCountdown(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::AddRetreatPanel(Runtime, Self);
	default:
		return CombatLogic::AddDefeatCountdown(Runtime, Self);
	}
}

void Behavior::CombatAddFloatingLabel(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::ShowItemPickup(Runtime, Self, Equipment);
	default:
		return CombatLogic::AddFloatingLabel(Runtime, Self, Equipment);
	}
}

void Behavior::CombatAddScreenFade(Engine& Runtime, GameValue Self, GameValue FadeTicks)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::ChangeRoom(Runtime, Self, FadeTicks);
	case Kind::FloorCombat:
		return FloorCombatLogic::ChangeRoom(Runtime, Self, FadeTicks);
	default:
		return CombatLogic::AddScreenFade(Runtime, Self, FadeTicks);
	}
}

GameValue Behavior::CombatantAccuracy(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::Accuracy(Runtime, Self);
	default:
		return CombatantLogic::Accuracy(Runtime, Self);
	}
}

GameValue Behavior::CombatantAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::AttackPower(Runtime, Self);
	case Kind::EnergyHero:
		return EnergyHeroLogic::AttackPower(Runtime, Self);
	case Kind::HeroActor:
	case Kind::RageHero:
		return HeroActorLogic::AttackPower(Runtime, Self);
	case Kind::ManaHero:
		return ManaHeroLogic::AttackPower(Runtime, Self);
	default:
		return CombatantLogic::AttackPower(Runtime, Self);
	}
}

GameValue Behavior::CombatantBaseResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::BaseResistance(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::BaseResistance(Runtime, Self);
	default:
		return CombatantLogic::BaseResistance(Runtime, Self);
	}
}

GameValue Behavior::CombatantCalculateDamage(Engine& Runtime, GameValue Target, GameValue Hit)
{
	switch (Runtime.ObjectKind(Target))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
		return HeroActorLogic::CalculateDamage(Runtime, Target, Hit);
	case Kind::ManaHero:
		return ManaHeroLogic::CalculateDamage(Runtime, Target, Hit);
	default:
		return CombatantLogic::CalculateDamage(Runtime, Target, Hit);
	}
}

bool Behavior::CombatantCanAct(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::IsSkillReady(Runtime, Self);
	default:
		return CombatantLogic::CanAct(Runtime, Self);
	}
}

bool Behavior::CombatantCanBeFrozen(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
	default:
		return CombatantLogic::CanBeFrozen(Runtime, Self);
	}
}

bool Behavior::CombatantCanBeHit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::CanBeHit(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::CanBeHit(Runtime, Self);
	default:
		return CombatantLogic::CanBeHit(Runtime, Self);
	}
}

bool Behavior::CombatantCanBeKnockedBack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
	case Kind::EnergyHero:
		return EnergyHeroLogic::CanBeKnockedBack(Runtime, Self);
	case Kind::ManaHero:
		return ManaHeroLogic::CanBeKnockedBack(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::CanBeKnockedBack(Runtime, Self);
	default:
		return CombatantLogic::CanBeKnockedBack(Runtime, Self);
	}
}

bool Behavior::CombatantCanBeLaunched(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
	case Kind::EnergyHero:
		return EnergyHeroLogic::CanBeLaunched(Runtime, Self);
	case Kind::ManaHero:
		return ManaHeroLogic::CanBeLaunched(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::CanBeLaunched(Runtime, Self);
	default:
		return CombatantLogic::CanBeLaunched(Runtime, Self);
	}
}

bool Behavior::CombatantCanBeStunned(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
	default:
		return CombatantLogic::CanBeStunned(Runtime, Self);
	}
}

bool Behavior::CombatantCanMove(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::CanMove(Runtime, Self);
	default:
		return CombatantLogic::CanMove(Runtime, Self);
	}
}

bool Behavior::CombatantCanReactToHit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
	case Kind::EnergyHero:
		return EnergyHeroLogic::CanReactToHit(Runtime, Self);
	case Kind::ManaHero:
		return ManaHeroLogic::CanReactToHit(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::CanReactToHit(Runtime, Self);
	default:
		return CombatantLogic::CanReactToHit(Runtime, Self);
	}
}

GameValue Behavior::CombatantCriticalChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnergyHero:
		return EnergyHeroLogic::CriticalChance(Runtime, Self);
	case Kind::HeroActor:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::CriticalChance(Runtime, Self);
	default:
		return CombatantLogic::CriticalChance(Runtime, Self);
	}
}

GameValue Behavior::CombatantCriticalMultiplier(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnergyHero:
		return EnergyHeroLogic::CriticalMultiplier(Runtime, Self);
	case Kind::HeroActor:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::CriticalMultiplier(Runtime, Self);
	default:
		return CombatantLogic::CriticalMultiplier(Runtime, Self);
	}
}

GameValue Behavior::CombatantEvasion(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::Evasion(Runtime, Self);
	default:
		return CombatantLogic::Evasion(Runtime, Self);
	}
}

GameValue Behavior::CombatantEvasionAgainstLevel(Engine& Runtime, GameValue Self, GameValue AttackerLevel)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
	default:
		return CombatantLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
	}
}

GameValue Behavior::CombatantFireDamage(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::FireDamage(Runtime, Self);
	default:
		return CombatantLogic::FireDamage(Runtime, Self);
	}
}

GameValue Behavior::CombatantFireResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyPattern18:
		return EnemyPattern18Logic::FireResistance(Runtime, Self);
	case Kind::EnemyPattern19:
		return EnemyPattern19Logic::FireResistance(Runtime, Self);
	case Kind::EnemyPattern20:
		return EnemyPattern20Logic::FireResistance(Runtime, Self);
	case Kind::EnemyPattern21:
		return EnemyPattern21Logic::FireResistance(Runtime, Self);
	case Kind::EnemyPattern22:
		return EnemyPattern22Logic::FireResistance(Runtime, Self);
	case Kind::EnemyPattern23:
		return EnemyPattern23Logic::FireResistance(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::ManaHero:
		return HeroActorLogic::FireResistance(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::FireResistance(Runtime, Self);
	default:
		return CombatantLogic::FireResistance(Runtime, Self);
	}
}

GameValue Behavior::CombatantGetLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::GetLevel(Runtime, Self);
	default:
		return CombatantLogic::GetLevel(Runtime, Self);
	}
}

GameValue Behavior::CombatantHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::CurrentHealth(Runtime, Self);
	default:
		return CombatantLogic::Health(Runtime, Self);
	}
}

GameValue Behavior::CombatantHitHeight(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::HitHeight(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::HitHeight(Runtime, Self);
	default:
		return CombatantLogic::HitHeight(Runtime, Self);
	}
}

GameValue Behavior::CombatantHitOffsetX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::HitOffsetX(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::HitOffsetX(Runtime, Self);
	default:
		return CombatantLogic::HitOffsetX(Runtime, Self);
	}
}

GameValue Behavior::CombatantHitOffsetY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::HitOffsetY(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::HitOffsetY(Runtime, Self);
	default:
		return CombatantLogic::HitOffsetY(Runtime, Self);
	}
}

GameValue Behavior::CombatantIceDamage(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::IceDamage(Runtime, Self);
	default:
		return CombatantLogic::IceDamage(Runtime, Self);
	}
}

GameValue Behavior::CombatantIceResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyPattern18:
		return EnemyPattern18Logic::IceResistance(Runtime, Self);
	case Kind::EnemyPattern19:
		return EnemyPattern19Logic::IceResistance(Runtime, Self);
	case Kind::EnemyPattern20:
		return EnemyPattern20Logic::IceResistance(Runtime, Self);
	case Kind::EnemyPattern21:
		return EnemyPattern21Logic::IceResistance(Runtime, Self);
	case Kind::EnemyPattern22:
		return EnemyPattern22Logic::IceResistance(Runtime, Self);
	case Kind::EnemyPattern23:
		return EnemyPattern23Logic::IceResistance(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::ManaHero:
		return HeroActorLogic::IceResistance(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::IceResistance(Runtime, Self);
	default:
		return CombatantLogic::IceResistance(Runtime, Self);
	}
}

GameValue Behavior::CombatantLightningDamage(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::LightningDamage(Runtime, Self);
	default:
		return CombatantLogic::LightningDamage(Runtime, Self);
	}
}

GameValue Behavior::CombatantLightningResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyPattern18:
		return EnemyPattern18Logic::LightningResistance(Runtime, Self);
	case Kind::EnemyPattern19:
		return EnemyPattern19Logic::LightningResistance(Runtime, Self);
	case Kind::EnemyPattern20:
		return EnemyPattern20Logic::LightningResistance(Runtime, Self);
	case Kind::EnemyPattern21:
		return EnemyPattern21Logic::LightningResistance(Runtime, Self);
	case Kind::EnemyPattern22:
		return EnemyPattern22Logic::LightningResistance(Runtime, Self);
	case Kind::EnemyPattern23:
		return EnemyPattern23Logic::LightningResistance(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::ManaHero:
		return HeroActorLogic::LightningResistance(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::LightningResistance(Runtime, Self);
	default:
		return CombatantLogic::LightningResistance(Runtime, Self);
	}
}

GameValue Behavior::CombatantMaxHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::MaxHealth(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::MaximumValue(Runtime, Self);
	default:
		return CombatantLogic::MaxHealth(Runtime, Self);
	}
}

GameValue Behavior::CombatantMovementLimitX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::MovementLimitX(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::MovementLimitX(Runtime, Self);
	default:
		return CombatantLogic::MovementLimitX(Runtime, Self);
	}
}

GameValue Behavior::CombatantMovementLimitY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::MovementLimitY(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::MovementLimitY(Runtime, Self);
	default:
		return CombatantLogic::MovementLimitY(Runtime, Self);
	}
}

GameValue Behavior::CombatantMovementMinimumX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::MovementMinimumX(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::MovementMinimumX(Runtime, Self);
	default:
		return CombatantLogic::MovementMinimumX(Runtime, Self);
	}
}

GameValue Behavior::CombatantMovementMinimumY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::MovementMinimumY(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::MovementMinimumY(Runtime, Self);
	default:
		return CombatantLogic::MovementMinimumY(Runtime, Self);
	}
}

GameValue Behavior::CombatantNameOffsetX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::NameOffsetX(Runtime, Self);
	default:
		return CombatantLogic::NameOffsetX(Runtime, Self);
	}
}

GameValue Behavior::CombatantNameOffsetY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::NameOffsetY(Runtime, Self);
	default:
		return CombatantLogic::NameOffsetY(Runtime, Self);
	}
}

void Behavior::CombatantOnActionComplete(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::OnActionComplete(Runtime, Self);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::OnActionComplete(Runtime, Self);
	default:
		return CombatantLogic::OnActionComplete(Runtime, Self);
	}
}

bool Behavior::CombatantOnDamage(Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::EnemyPattern12:
		return EnemyPattern12Logic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::EnemyPattern18:
		return EnemyPattern18Logic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::EnemyPattern22:
		return EnemyPattern22Logic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::EnemyPattern23:
		return EnemyPattern23Logic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::HeroActor:
	case Kind::EnergyHero:
		return HeroActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::ManaHero:
		return ManaHeroLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	case Kind::RageHero:
		return RageHeroLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	default:
		return CombatantLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
	}
}

GameValue Behavior::CombatantReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
	case Kind::HeroActor:
	case Kind::EnergyHero:
		return HeroActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
	case Kind::ManaHero:
		return ManaHeroLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
	case Kind::RageHero:
		return RageHeroLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
	default:
		return CombatantLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
	}
}

void Behavior::CombatantStartAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnemyPattern18:
		return EnemyPattern18Logic::StartAttack(Runtime, Self);
	case Kind::EnemyPattern19:
		return EnemyPattern19Logic::StartAttack(Runtime, Self);
	case Kind::EnemyPattern20:
		return EnemyPattern20Logic::StartAttack(Runtime, Self);
	case Kind::EnemyPattern21:
		return EnemyPattern21Logic::StartAttack(Runtime, Self);
	case Kind::EnemyPattern22:
		return EnemyPattern22Logic::StartAttack(Runtime, Self);
	case Kind::EnemyPattern23:
		return EnemyPattern23Logic::StartAttack(Runtime, Self);
	case Kind::EnemyPattern3:
		return EnemyPattern3Logic::StartAttack(Runtime, Self);
	case Kind::EnergyHero:
		return EnergyHeroLogic::StartAttack(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::StartAttack(Runtime, Self);
	default:
		return CombatantLogic::StartAttack(Runtime, Self);
	}
}

void Behavior::CombatantTakeDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
	default:
		return CombatantLogic::TakeDamage(Runtime, Self, Damage);
	}
}

void Behavior::CombatAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::Attack(Runtime, Self);
	default:
		return CombatLogic::Attack(Runtime, Self);
	}
}

bool Behavior::CombatCanReturnToTown(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Tutorial:
		return TutorialLogic::CanReturnToTown(Runtime, Self);
	default:
		return CombatLogic::CanReturnToTown(Runtime, Self);
	}
}

void Behavior::CombatCheckChapterDialogue(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::CheckChapterDialogue(Runtime, Self);
	default:
		return CombatLogic::CheckChapterDialogue(Runtime, Self);
	}
}

void Behavior::CombatCollectCoinDrop(Engine& Runtime, GameValue Self, GameValue CoinDrop)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::ShowCoinPickup(Runtime, Self, CoinDrop);
	default:
		return CombatLogic::CollectCoinDrop(Runtime, Self, CoinDrop);
	}
}

void Behavior::CombatCreateExits(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::CreateExits(Runtime, Self);
	default:
		return CombatLogic::CreateExits(Runtime, Self);
	}
}

void Behavior::CombatDropCoins(Engine& Runtime, GameValue Self, GameValue DropOrigin, GameValue CoinCount)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::DropCoins(Runtime, Self, DropOrigin, CoinCount);
	default:
		return CombatLogic::DropCoins(Runtime, Self, DropOrigin, CoinCount);
	}
}

void Behavior::CombatLoadBattlefield(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::LoadBattlefield(Runtime, Self);
	case Kind::FloorCombat:
		return FloorCombatLogic::LoadBattlefield(Runtime, Self);
	case Kind::Tutorial:
		return TutorialLogic::LoadBattlefield(Runtime, Self);
	default:
		return CombatLogic::LoadBattlefield(Runtime, Self);
	}
}

void Behavior::CombatOnEnemyDefeated(Engine& Runtime, GameValue Self, GameValue IncomingEnemyActor)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::OnEnemyDefeated(Runtime, Self, IncomingEnemyActor);
	default:
		return CombatLogic::OnEnemyDefeated(Runtime, Self, IncomingEnemyActor);
	}
}

void Behavior::CombatPlaceDroppedItem(
	Engine& Runtime, GameValue Self, GameValue IncomingPoint, GameValue IncomingEquipment)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::PlaceDroppedItem(Runtime, Self, IncomingPoint, IncomingEquipment);
	default:
		return CombatLogic::PlaceDroppedItem(Runtime, Self, IncomingPoint, IncomingEquipment);
	}
}

void Behavior::CombatPlaceEnemies(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::PlaceEnemies(Runtime, Self);
	case Kind::FloorCombat:
		return FloorCombatLogic::PlaceEnemies(Runtime, Self);
	default:
		return CombatLogic::PlaceEnemies(Runtime, Self);
	}
}

void Behavior::CombatPrepareEncounter(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::AddQuestDialogue(Runtime, Self);
	case Kind::Tutorial:
		return TutorialLogic::PrepareEncounter(Runtime, Self);
	default:
		return CombatLogic::PrepareEncounter(Runtime, Self);
	}
}

void Behavior::CombatResetPhase(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::AddStageResults(Runtime, Self);
	default:
		return CombatLogic::ResetPhase(Runtime, Self);
	}
}

void Behavior::CombatSetupBattleHud(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::SetupBattleHud(Runtime, Self);
	case Kind::FloorCombat:
		return FloorCombatLogic::SetupBattleHud(Runtime, Self);
	case Kind::Tutorial:
		return TutorialLogic::SetupBattleHud(Runtime, Self);
	default:
		return CombatLogic::SetupBattleHud(Runtime, Self);
	}
}

void Behavior::CombatSpawnHero(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Dungeon:
		return DungeonLogic::SpawnHero(Runtime, Self);
	case Kind::FloorCombat:
		return FloorCombatLogic::SpawnHero(Runtime, Self);
	case Kind::Tutorial:
		return TutorialLogic::AddDirectionPrompt(Runtime, Self);
	default:
		return CombatLogic::SpawnHero(Runtime, Self);
	}
}

void Behavior::DrawingContextDrawRegion(Engine& Runtime,
	GameValue Self,
	GameValue SourceBitmap,
	GameValue SourceX,
	GameValue SourceY,
	GameValue Width,
	GameValue Height,
	GameValue Transform,
	GameValue X,
	GameValue Y,
	GameValue Anchor)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::RegionRenderer:
		return RegionRendererLogic::DrawRegion(
			Runtime, Self, SourceBitmap, SourceX, SourceY, Width, Height, Transform, X, Y, Anchor);
	default:
		return DrawingContextLogic::DrawRegion(
			Runtime, Self, SourceBitmap, SourceX, SourceY, Width, Height, Transform, X, Y, Anchor);
	}
}

void Behavior::EnemyProjectileResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ChainedOrb:
		return ChainedOrbLogic::ResolveHits(Runtime, Self, HitTest);
	default:
		return EnemyProjectileLogic::ResolveHits(Runtime, Self, HitTest);
	}
}

GameValue Behavior::GaugeSegmentDigitHeight(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::GaugeFill:
		return GaugeFillLogic::DigitHeight(Runtime, Self);
	case Kind::GaugeLeft:
		return GaugeLeftLogic::DigitHeight(Runtime, Self);
	case Kind::GaugeRight:
		return GaugeRightLogic::DigitHeight(Runtime, Self);
	default:
		return GaugeSegmentLogic::DigitHeight(Runtime, Self);
	}
}

GameValue Behavior::GaugeSegmentDigitWidth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::GaugeFill:
		return GaugeFillLogic::DigitWidth(Runtime, Self);
	case Kind::GaugeLeft:
		return GaugeLeftLogic::DigitWidth(Runtime, Self);
	case Kind::GaugeRight:
		return GaugeRightLogic::DigitWidth(Runtime, Self);
	default:
		return GaugeSegmentLogic::DigitWidth(Runtime, Self);
	}
}

void Behavior::GaugeSegmentDrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::GaugeFill:
		return GaugeFillLogic::DrawContent(Runtime, Self, Context, X, Y, DigitIndex);
	case Kind::GaugeLeft:
		return GaugeLeftLogic::DrawContent(Runtime, Self, Context, X, Y, DigitIndex);
	case Kind::GaugeRight:
		return GaugeRightLogic::DrawContent(Runtime, Self, Context, X, Y, DigitIndex);
	default:
		return GaugeSegmentLogic::DrawContent(Runtime, Self, Context, X, Y, DigitIndex);
	}
}

void Behavior::HeroActorAddLevelUpEffect(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ManaHero:
		return ManaHeroLogic::LevelUp(Runtime, Self);
	default:
		return HeroActorLogic::AddLevelUpEffect(Runtime, Self);
	}
}

void Behavior::HeroActorAssignSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnergyHero:
		return EnergyHeroLogic::AssignSkill(Runtime, Self, IncomingHeroSkill);
	case Kind::ManaHero:
		return ManaHeroLogic::AssignSkill(Runtime, Self, IncomingHeroSkill);
	case Kind::RageHero:
		return RageHeroLogic::AssignSkill(Runtime, Self, IncomingHeroSkill);
	default:
		return HeroActorLogic::AssignSkill(Runtime, Self, IncomingHeroSkill);
	}
}

GameValue Behavior::HeroActorAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnergyHero:
		return EnergyHeroLogic::AttackPower(Runtime, Self);
	case Kind::ManaHero:
		return ManaHeroLogic::AttackPower(Runtime, Self);
	default:
		return HeroActorLogic::AttackPower(Runtime, Self);
	}
}

GameValue Behavior::HeroActorCalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ManaHero:
		return ManaHeroLogic::CalculateDamage(Runtime, Self, Hit);
	default:
		return HeroActorLogic::CalculateDamage(Runtime, Self, Hit);
	}
}

GameValue Behavior::HeroActorCriticalChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnergyHero:
		return EnergyHeroLogic::CriticalChance(Runtime, Self);
	default:
		return HeroActorLogic::CriticalChance(Runtime, Self);
	}
}

GameValue Behavior::HeroActorFireResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::RageHero:
		return RageHeroLogic::FireResistance(Runtime, Self);
	default:
		return HeroActorLogic::FireResistance(Runtime, Self);
	}
}

GameValue Behavior::HeroActorHorizontalBonus(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnergyHero:
		return EnergyHeroLogic::HorizontalBonus(Runtime, Self);
	case Kind::RageHero:
		return RageHeroLogic::HorizontalBonus(Runtime, Self);
	default:
		return HeroActorLogic::HorizontalBonus(Runtime, Self);
	}
}

GameValue Behavior::HeroActorIceResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::RageHero:
		return RageHeroLogic::IceResistance(Runtime, Self);
	default:
		return HeroActorLogic::IceResistance(Runtime, Self);
	}
}

GameValue Behavior::HeroActorLightningResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::RageHero:
		return RageHeroLogic::LightningResistance(Runtime, Self);
	default:
		return HeroActorLogic::LightningResistance(Runtime, Self);
	}
}

void Behavior::HeroActorRefreshSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnergyHero:
		return EnergyHeroLogic::RefreshSkill(Runtime, Self, IncomingHeroSkill);
	case Kind::ManaHero:
		return ManaHeroLogic::RefreshSkill(Runtime, Self, IncomingHeroSkill);
	case Kind::RageHero:
		return RageHeroLogic::RefreshSkill(Runtime, Self, IncomingHeroSkill);
	default:
		return HeroActorLogic::RefreshSkill(Runtime, Self, IncomingHeroSkill);
	}
}

void Behavior::HeroActorUseSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EnergyHero:
		return EnergyHeroLogic::UseSkill(Runtime, Self, IncomingHeroSkill);
	case Kind::ManaHero:
		return ManaHeroLogic::UseSkill(Runtime, Self, IncomingHeroSkill);
	case Kind::RageHero:
		return RageHeroLogic::UseSkill(Runtime, Self, IncomingHeroSkill);
	default:
		return HeroActorLogic::UseSkill(Runtime, Self, IncomingHeroSkill);
	}
}

void Behavior::ItemCellSetItem(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AppraisalPreview:
		return AppraisalPreviewLogic::ShowItem(Runtime, Self, Equipment);
	case Kind::ItemSummary:
		return ItemSummaryLogic::SetItem(Runtime, Self, Equipment);
	case Kind::TradePreview:
		return TradePreviewLogic::ShowItem(Runtime, Self, Equipment);
	case Kind::UpgradePreview:
		return UpgradePreviewLogic::ShowItem(Runtime, Self, Equipment);
	default:
		return ItemCellLogic::SetItem(Runtime, Self, Equipment);
	}
}

void Behavior::LabelDraw(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::FloatingLabel:
		return FloatingLabelLogic::Draw(Runtime, Self, Context);
	default:
		return LabelLogic::Draw(Runtime, Self, Context);
	}
}

void Behavior::PanelOnActivate(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleDialogue:
		return BattleDialogueLogic::OnActivate(Runtime, Self);
	case Kind::QuestDialogue:
		return QuestDialogueLogic::OnActivate(Runtime, Self);
	default:
		return PanelLogic::OnActivate(Runtime, Self);
	}
}

void Behavior::PanelOnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AppraisalShop:
		return AppraisalShopLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::AudioPanel:
		return AudioPanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::EquipmentShop:
		return EquipmentShopLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::EquipmentSlots:
		return EquipmentSlotsLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::GambleShop:
		return GambleShopLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::HeroSelect:
		return HeroSelectLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::RetreatPanel:
		return RetreatPanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::SkillsPanel:
		return SkillsPanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::StatisticsPanel:
		return StatisticsPanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::SystemMenu:
		return SystemMenuLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	case Kind::UpgradeShop:
		return UpgradeShopLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	default:
		return PanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
	}
}

void Behavior::PanelOnSelection(Engine& Runtime, GameValue Self, GameValue IncomingChoiceList, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EquipmentSlots:
		return EquipmentSlotsLogic::OnSelection(Runtime, Self, IncomingChoiceList, Index);
	case Kind::StagePreview:
		return StagePreviewLogic::OnSelection(Runtime, Self, IncomingChoiceList, Index);
	default:
		return PanelLogic::OnSelection(Runtime, Self, IncomingChoiceList, Index);
	}
}

void Behavior::PanelStartClosing(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::RetreatPanel:
		return RetreatPanelLogic::SetPhase(Runtime, Self);
	case Kind::StageResults:
		return StageResultsLogic::SetPhase(Runtime, Self);
	default:
		return PanelLogic::SetPhase(Runtime, Self);
	}
}

void Behavior::PictureDraw(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MenuIcon:
		return MenuIconLogic::Draw(Runtime, Self, Context);
	default:
		return PictureLogic::Draw(Runtime, Self, Context);
	}
}

void Behavior::QuestDialogueApplyQuestReward(Engine& Runtime, GameValue Self, GameValue Quest)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleDialogue:
		return BattleDialogueLogic::ApplyQuestReward(Runtime, Self, Quest);
	default:
		return QuestDialogueLogic::ApplyQuestReward(Runtime, Self, Quest);
	}
}

void Behavior::QuestDialogueLoadDialogue(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleDialogue:
		return BattleDialogueLogic::LoadDialogue(Runtime, Self, Index);
	default:
		return QuestDialogueLogic::LoadDialogue(Runtime, Self, Index);
	}
}

void Behavior::QuestDialogueOnDialogueFinished(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleDialogue:
		return BattleDialogueLogic::AdvanceDialogue(Runtime, Self);
	default:
		return QuestDialogueLogic::OnDialogueFinished(Runtime, Self);
	}
}

bool Behavior::SceneHandleInput(Engine& Runtime, GameValue Scene, GameValue EventType, GameValue ButtonMask)
{
	switch (Runtime.ObjectKind(Scene))
	{
	case Kind::ChapterScene:
		return ChapterSceneLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
	case Kind::Prologue:
		return PrologueLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
	case Kind::SoundPrompt:
		return SoundPromptLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
	default:
		return SceneLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
	}
}

void Behavior::SceneOnEnter(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleScene:
		return BattleSceneLogic::EnterBattle(Runtime, Self);
	case Kind::ChapterScene:
		return ChapterSceneLogic::OnEnter(Runtime, Self);
	case Kind::HeroScene:
		return HeroSceneLogic::OnEnter(Runtime, Self);
	case Kind::Prologue:
		return PrologueLogic::StartStory(Runtime, Self);
	case Kind::TitleScene:
		return TitleSceneLogic::ShowTitle(Runtime, Self);
	case Kind::TownScene:
		return TownSceneLogic::EnterTown(Runtime, Self);
	case Kind::WorldScene:
		return WorldSceneLogic::OnEnter(Runtime, Self);
	default:
		return SceneLogic::OnEnter(Runtime, Self);
	}
}

void Behavior::SceneOnFadeComplete(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleScene:
		return BattleSceneLogic::OnFadeComplete(Runtime, Self);
	case Kind::HeroScene:
		return HeroSceneLogic::OnFadeComplete(Runtime, Self);
	case Kind::TownScene:
		return TownSceneLogic::OnFadeComplete(Runtime, Self);
	case Kind::WorldScene:
		return WorldSceneLogic::OnFadeComplete(Runtime, Self);
	default:
		return SceneLogic::OnFadeComplete(Runtime, Self);
	}
}

void Behavior::SceneOnLeave(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleScene:
		return BattleSceneLogic::LeaveBattle(Runtime, Self);
	case Kind::HeroScene:
	case Kind::ChapterScene:
	case Kind::TitleScene:
	case Kind::SoundPrompt:
	case Kind::GameScene:
		return GameSceneLogic::OnLeave(Runtime, Self);
	case Kind::Prologue:
		return PrologueLogic::OnLeave(Runtime, Self);
	case Kind::TownScene:
		return TownSceneLogic::LeaveTown(Runtime, Self);
	case Kind::WorldScene:
		return WorldSceneLogic::OnLeave(Runtime, Self);
	default:
		return SceneLogic::OnLeave(Runtime, Self);
	}
}

void Behavior::SceneOnResume(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleScene:
	case Kind::HeroScene:
	case Kind::ChapterScene:
	case Kind::TitleScene:
	case Kind::SoundPrompt:
	case Kind::TownScene:
	case Kind::WorldScene:
	case Kind::GameScene:
	case Kind::Prologue:
		return GameSceneLogic::OnResume(Runtime, Self);
	default:
		return SceneLogic::OnResume(Runtime, Self);
	}
}

void Behavior::SceneOnSuspend(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleScene:
	case Kind::HeroScene:
	case Kind::ChapterScene:
	case Kind::TitleScene:
	case Kind::SoundPrompt:
	case Kind::TownScene:
	case Kind::WorldScene:
	case Kind::GameScene:
	case Kind::Prologue:
		return GameSceneLogic::OnSuspend(Runtime, Self);
	default:
		return SceneLogic::OnSuspend(Runtime, Self);
	}
}

void Behavior::ScreenFadeDrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TileInset)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::SceneTransition:
		return SceneTransitionLogic::DrawContent(Runtime, Self, Context, X, Y, TileInset);
	default:
		return ScreenFadeLogic::DrawContent(Runtime, Self, Context, X, Y, TileInset);
	}
}

void Behavior::ScreenFadeFinishFade(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::SceneTransition:
		return SceneTransitionLogic::FinishFade(Runtime, Self);
	default:
		return ScreenFadeLogic::FinishFade(Runtime, Self);
	}
}

void Behavior::ShopPanelPositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EquipmentShop:
		return EquipmentShopLogic::PositionStockCursor(Runtime, Self, StockIndex);
	case Kind::GambleShop:
		return GambleShopLogic::PositionStockCursor(Runtime, Self, StockIndex);
	case Kind::Warehouse:
		return WarehouseLogic::PositionStockCursor(Runtime, Self, StockIndex);
	default:
		return ShopPanelLogic::PositionStockCursor(Runtime, Self, StockIndex);
	}
}

void Behavior::ShopPanelSelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AppraisalShop:
		return AppraisalShopLogic::SelectCell(Runtime, Self, CellIndex);
	case Kind::EquipmentShop:
		return EquipmentShopLogic::SelectCell(Runtime, Self, CellIndex);
	case Kind::GambleShop:
		return GambleShopLogic::SelectCell(Runtime, Self, CellIndex);
	case Kind::UpgradeShop:
		return UpgradeShopLogic::SelectCell(Runtime, Self, CellIndex);
	default:
		return ShopPanelLogic::SelectCell(Runtime, Self, CellIndex);
	}
}

void Behavior::SkillLabelSetSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::SkillCostLabel:
		return SkillCostLabelLogic::SetSkill(Runtime, Self, HeroSkill);
	default:
		return SkillLabelLogic::SetSkill(Runtime, Self, HeroSkill);
	}
}

void Behavior::TileViewportSetTileMap(Engine& Runtime, GameValue Self, GameValue TileMap)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DungeonTiles:
		return DungeonTilesLogic::SetMap(Runtime, Self, TileMap);
	default:
		return TileViewportLogic::SetTileMap(Runtime, Self, TileMap);
	}
}

GameValue Behavior::WidgetBottomEdge(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::LayerViewport:
	case Kind::BattleBackground:
		return LayerViewportLogic::BottomEdge(Runtime, Self);
	default:
		return WidgetLogic::BottomEdge(Runtime, Self);
	}
}

void Behavior::WidgetDraw(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AnimatedSprite:
	case Kind::TownParticle:
	case Kind::HeroAura:
	case Kind::CoinSprite:
	case Kind::BossSprite:
		return AnimatedSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::AppraisalPreview:
		return AppraisalPreviewLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::AttributeWidget:
		return AttributeWidgetLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::BagTab:
		return BagTabLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::BattleHotbar:
		return BattleHotbarLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::LevelUpEffect:
	case Kind::ActorEffect:
	case Kind::BattleSprite:
	case Kind::AttackEffect:
	case Kind::FireBurst:
	case Kind::ImpactTrail:
	case Kind::FireTrail:
	case Kind::FireWave:
	case Kind::BladeWave:
	case Kind::SlashEffect:
	case Kind::IceProjectile:
	case Kind::FireSpell:
	case Kind::MeteorSpell:
	case Kind::BossFlame:
	case Kind::IceBurst:
	case Kind::IceShard:
	case Kind::FireBlast:
	case Kind::SmokeCloud:
	case Kind::BossBolt:
	case Kind::BossFlameTrail:
	case Kind::MonsterSpawn:
	case Kind::BossDeath:
	case Kind::BlastProjectile:
	case Kind::BossOrb:
	case Kind::ChainedOrb:
	case Kind::FlameSprite:
	case Kind::OrbProjectile:
	case Kind::BossSpark:
	case Kind::BossStrike:
	case Kind::ShadowProjectile:
	case Kind::EnemyProjectile:
	case Kind::EnemySpawn:
	case Kind::AreaAttack:
	case Kind::HeroGlow:
	case Kind::ArrowAttack:
	case Kind::BladeAttack:
	case Kind::FireAttack:
	case Kind::RockEffect:
	case Kind::HitEffect:
		return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::BossShot:
		return BossShotLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::BossVolley:
		return BossVolleyLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ComboDisplay:
		return ComboDisplayLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::CursorFlash:
		return CursorFlashLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::DirectionPrompt:
		return DirectionPromptLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::EnemyArrow:
		return EnemyArrowLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::EnergyHero:
		return EnergyHeroLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::EquipmentSlot:
		return EquipmentSlotLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::EquippedCell:
		return EquippedCellLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ExitGate:
		return ExitGateLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ExperienceBar:
		return ExperienceBarLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::FloatingLabel:
		return FloatingLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::FramedItemCell:
		return FramedItemCellLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::GaugeFill:
	case Kind::GaugeLeft:
	case Kind::GaugeRight:
	case Kind::GaugeSegment:
	case Kind::AnimatedGauge:
		return GaugeSegmentLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::GoldDisplay:
		return GoldDisplayLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::GroundLabel:
		return GroundLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::HealthBar:
		return HealthBarLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::HeroActor:
		return HeroActorLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::HeroMarker:
		return HeroMarkerLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ItemCell:
		return ItemCellLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ItemIcon:
		return ItemIconLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ItemPreviewCell:
		return ItemPreviewCellLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ItemSummary:
		return ItemSummaryLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::Label:
		return LabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::LayerViewport:
	case Kind::BattleBackground:
		return LayerViewportLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::LevelIndicator:
		return LevelIndicatorLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::LootMessage:
		return LootMessageLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ManaHero:
		return ManaHeroLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::MapBanner:
		return MapBannerLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::MenuIcon:
		return MenuIconLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::Notification:
		return NotificationLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::PanelBorder:
		return PanelBorderLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::Paragraph:
	case Kind::HeroStatsText:
		return ParagraphLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::PauseDialog:
		return PauseDialogLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::Picture:
		return PictureLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::BattleDialogue:
	case Kind::QuestDialogue:
		return QuestDialogueLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::RageHero:
		return RageHeroLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::Scene:
	case Kind::BattleScene:
	case Kind::HeroScene:
	case Kind::ChapterScene:
	case Kind::TitleScene:
	case Kind::SoundPrompt:
	case Kind::TownScene:
	case Kind::WorldScene:
	case Kind::GameScene:
	case Kind::Prologue:
		return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::SceneTransition:
		return SceneTransitionLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ScreenEffect:
		return ScreenEffectLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::ScreenFade:
		return ScreenFadeLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::SelectionBorder:
		return SelectionBorderLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::SkillCostLabel:
		return SkillCostLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::SkillLabel:
		return SkillLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::SkillLevelLabel:
		return SkillLevelLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::SmokeEffect:
		return SmokeEffectLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::StageName:
		return StageNameLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::StatComparison:
		return StatComparisonLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::StatLine:
	case Kind::HeroStatLine:
		return StatLineLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::StatWidget:
		return StatWidgetLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::SummonSprite:
		return SummonSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::TargetMarker:
		return TargetMarkerLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::TitleArrow:
		return TitleArrowLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::TitleBanner:
		return TitleBannerLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::TownCloud:
		return TownCloudLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::TownLabel:
		return TownLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::TownMap:
		return TownMapLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::TradePreview:
		return TradePreviewLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::Tutorial:
		return TutorialLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::UpgradePreview:
		return UpgradePreviewLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::BackgroundStrip:
	case Kind::WidgetGroup:
	case Kind::ChoiceList:
	case Kind::TileViewport:
	case Kind::ShopPanel:
	case Kind::TownDialogue:
	case Kind::Warehouse:
	case Kind::TownPanel:
	case Kind::TownChoices:
	case Kind::EquipmentShop:
	case Kind::UpgradeShop:
	case Kind::AppraisalShop:
	case Kind::PotionShop:
	case Kind::GambleShop:
	case Kind::TownView:
	case Kind::TownController:
	case Kind::TitleMenu:
	case Kind::StageChoices:
	case Kind::StagePreview:
	case Kind::FloorPicker:
	case Kind::WorldMap:
	case Kind::WorldOverlay:
	case Kind::HeroSelect:
	case Kind::HeroPortrait:
	case Kind::SkillGauge:
	case Kind::HeroRecordPanel:
	case Kind::UpgradeStats:
	case Kind::AttributeBar:
	case Kind::HeroLevelBar:
	case Kind::LootLayer:
	case Kind::PotionButton:
	case Kind::BattleHud:
	case Kind::DungeonMap:
	case Kind::RetreatPanel:
	case Kind::StageResults:
	case Kind::Dungeon:
	case Kind::DefeatCountdown:
	case Kind::Combat:
	case Kind::Battlefield:
	case Kind::FloorCombat:
	case Kind::DungeonTiles:
	case Kind::HelpPanel:
	case Kind::SkillActions:
	case Kind::CreditsPanel:
	case Kind::HeroStatus:
	case Kind::PanelChoices:
	case Kind::EquipmentChange:
	case Kind::SystemMenu:
	case Kind::EquipmentSlots:
	case Kind::SlidingPanel:
	case Kind::ChapterDialogue:
	case Kind::GameMenu:
	case Kind::BackPanel:
	case Kind::Panel:
	case Kind::ItemActions:
	case Kind::StatisticsPanel:
	case Kind::RankHistory:
	case Kind::ChoiceMenu:
	case Kind::ReturnToTitle:
	case Kind::Backpack:
	case Kind::SkillsPanel:
	case Kind::AudioPanel:
	case Kind::ItemDetails:
		return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
	case Kind::WorldRoute:
		return WorldRouteLogic::Draw(Runtime, Self, IncomingDrawingContext);
	default:
		return WidgetLogic::Draw(Runtime, Self, IncomingDrawingContext);
	}
}

GameValue Behavior::WidgetGroupAddChild(Engine& Runtime, GameValue Self, GameValue Widget)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleScene:
		return BattleSceneLogic::AddChild(Runtime, Self, Widget);
	case Kind::Battlefield:
		return BattlefieldLogic::AddChild(Runtime, Self, Widget);
	default:
		return WidgetGroupLogic::AddChild(Runtime, Self, Widget);
	}
}

void Behavior::WidgetGroupChildAdded(Engine& Runtime, GameValue Self, GameValue IncomingWidget)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Battlefield:
		return BattlefieldLogic::ChildAdded(Runtime, Self, IncomingWidget);
	default:
		return WidgetGroupLogic::ChildAdded(Runtime, Self, IncomingWidget);
	}
}

void Behavior::WidgetGroupChildRemoved(Engine& Runtime, GameValue Self, GameValue IncomingWidget)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Battlefield:
		return BattlefieldLogic::ChildRemoved(Runtime, Self, IncomingWidget);
	default:
		return WidgetGroupLogic::ChildRemoved(Runtime, Self, IncomingWidget);
	}
}

void Behavior::WidgetGroupDrawChildren(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BackgroundStrip:
		return BackgroundStripLogic::DrawChildren(Runtime, Self, Context);
	case Kind::HeroPortrait:
		return HeroPortraitLogic::DrawChildren(Runtime, Self, Context);
	case Kind::TownDialogue:
	case Kind::TownPanel:
	case Kind::PotionShop:
	case Kind::StagePreview:
	case Kind::FloorPicker:
	case Kind::HeroSelect:
	case Kind::DungeonMap:
	case Kind::RetreatPanel:
	case Kind::StageResults:
	case Kind::BattleDialogue:
	case Kind::HelpPanel:
	case Kind::CreditsPanel:
	case Kind::HeroStatus:
	case Kind::EquipmentChange:
	case Kind::SystemMenu:
	case Kind::QuestDialogue:
	case Kind::EquipmentSlots:
	case Kind::SlidingPanel:
	case Kind::ChapterDialogue:
	case Kind::GameMenu:
	case Kind::BackPanel:
	case Kind::Panel:
	case Kind::StatisticsPanel:
	case Kind::RankHistory:
	case Kind::ReturnToTitle:
	case Kind::Backpack:
	case Kind::SkillsPanel:
	case Kind::AudioPanel:
	case Kind::ItemDetails:
		return PanelLogic::DrawChildren(Runtime, Self, Context);
	case Kind::ShopPanel:
	case Kind::Warehouse:
	case Kind::EquipmentShop:
	case Kind::UpgradeShop:
	case Kind::AppraisalShop:
	case Kind::GambleShop:
		return ShopPanelLogic::DrawFooter(Runtime, Self, Context);
	default:
		return WidgetGroupLogic::DrawChildren(Runtime, Self, Context);
	}
}

void Behavior::WidgetGroupDrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AttributeBar:
		return AttributeBarLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::BackgroundStrip:
		return BackgroundStripLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::BattleHotbar:
		return BattleHotbarLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::ChapterScene:
		return ChapterSceneLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::TownChoices:
	case Kind::SkillActions:
	case Kind::ItemActions:
	case Kind::ChoiceMenu:
		return ChoiceMenuLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::Tutorial:
	case Kind::Dungeon:
	case Kind::Combat:
	case Kind::FloorCombat:
		return CombatLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::DefeatCountdown:
		return DefeatCountdownLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::DungeonTiles:
		return DungeonTilesLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::EquipmentSlots:
		return EquipmentSlotsLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::HeroLevelBar:
		return HeroLevelBarLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::HeroRecordPanel:
		return HeroRecordPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::LootLayer:
		return LootLayerLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::PanelChoices:
		return PanelChoicesLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::PotionButton:
		return PotionButtonLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::Prologue:
		return PrologueLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::ShopPanel:
	case Kind::Warehouse:
	case Kind::EquipmentShop:
	case Kind::UpgradeShop:
	case Kind::AppraisalShop:
	case Kind::GambleShop:
		return ShopPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::SkillGauge:
		return SkillGaugeLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::DungeonMap:
	case Kind::RetreatPanel:
	case Kind::HeroStatus:
	case Kind::EquipmentChange:
	case Kind::SystemMenu:
	case Kind::SlidingPanel:
	case Kind::BackPanel:
	case Kind::StatisticsPanel:
	case Kind::RankHistory:
	case Kind::Backpack:
	case Kind::SkillsPanel:
	case Kind::ItemDetails:
		return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::SoundPrompt:
		return SoundPromptLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::StageChoices:
		return StageChoicesLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::TileViewport:
		return TileViewportLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::TitleMenu:
		return TitleMenuLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::TownView:
		return TownViewLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::UpgradeStats:
		return UpgradeStatsLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	case Kind::WorldMap:
		return WorldMapLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	default:
		return WidgetGroupLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
	}
}

void Behavior::WidgetGroupOnTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleDialogue:
		return BattleDialogueLogic::OnTick(Runtime, Self);
	case Kind::ChapterScene:
		return ChapterSceneLogic::OnTick(Runtime, Self);
	case Kind::Dungeon:
	case Kind::Combat:
	case Kind::FloorCombat:
		return CombatLogic::Tick(Runtime, Self);
	case Kind::ComboDisplay:
		return ComboDisplayLogic::OnTick(Runtime, Self);
	case Kind::FloorPicker:
		return FloorPickerLogic::OnTick(Runtime, Self);
	case Kind::HeroPortrait:
		return HeroPortraitLogic::OnTick(Runtime, Self);
	case Kind::LootLayer:
		return LootLayerLogic::OnTick(Runtime, Self);
	case Kind::Prologue:
		return PrologueLogic::OnTick(Runtime, Self);
	case Kind::QuestDialogue:
		return QuestDialogueLogic::OnTick(Runtime, Self);
	case Kind::ShopPanel:
	case Kind::Warehouse:
	case Kind::EquipmentShop:
	case Kind::UpgradeShop:
	case Kind::AppraisalShop:
	case Kind::GambleShop:
		return ShopPanelLogic::Tick(Runtime, Self);
	case Kind::DungeonMap:
	case Kind::RetreatPanel:
	case Kind::HeroStatus:
	case Kind::EquipmentChange:
	case Kind::SystemMenu:
	case Kind::EquipmentSlots:
	case Kind::SlidingPanel:
	case Kind::BackPanel:
	case Kind::StatisticsPanel:
	case Kind::RankHistory:
	case Kind::Backpack:
	case Kind::SkillsPanel:
	case Kind::ItemDetails:
		return SlidingPanelLogic::OnTick(Runtime, Self);
	case Kind::SoundPrompt:
		return SoundPromptLogic::OnTick(Runtime, Self);
	case Kind::StagePreview:
		return StagePreviewLogic::OnTick(Runtime, Self);
	case Kind::StageResults:
		return StageResultsLogic::ShowResults(Runtime, Self);
	case Kind::TitleMenu:
		return TitleMenuLogic::OnTick(Runtime, Self);
	case Kind::TownDialogue:
		return TownDialogueLogic::Tick(Runtime, Self);
	case Kind::Tutorial:
		return TutorialLogic::Tick(Runtime, Self);
	default:
		return WidgetGroupLogic::OnTick(Runtime, Self);
	}
}

bool Behavior::WidgetHandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AppraisalShop:
		return AppraisalShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::AudioPanel:
		return AudioPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::Backpack:
		return BackpackLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::ChapterDialogue:
		return ChapterDialogueLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::ChapterScene:
		return ChapterSceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::ChoiceList:
	case Kind::PanelChoices:
		return ChoiceListLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::SkillActions:
	case Kind::ItemActions:
	case Kind::ChoiceMenu:
		return ChoiceMenuLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::Combat:
	case Kind::FloorCombat:
		return CombatLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::CreditsPanel:
		return CreditsPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::Dungeon:
		return DungeonLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::DungeonMap:
		return DungeonMapLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::EquipmentChange:
		return EquipmentChangeLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::EquipmentShop:
		return EquipmentShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::EquipmentSlots:
		return EquipmentSlotsLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::FloorPicker:
		return FloorPickerLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::GambleShop:
		return GambleShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::GameMenu:
		return GameMenuLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::HelpPanel:
		return HelpPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::HeroSelect:
		return HeroSelectLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::HeroStatus:
		return HeroStatusLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::Notification:
		return NotificationLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::PauseDialog:
		return PauseDialogLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::PotionShop:
		return PotionShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::Prologue:
		return PrologueLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::BattleDialogue:
	case Kind::QuestDialogue:
		return QuestDialogueLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::RankHistory:
		return RankHistoryLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::ReturnToTitle:
		return ReturnToTitleLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::Scene:
	case Kind::BattleScene:
	case Kind::HeroScene:
	case Kind::TitleScene:
	case Kind::TownScene:
	case Kind::WorldScene:
	case Kind::GameScene:
		return SceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::ScreenFade:
	case Kind::SceneTransition:
		return ScreenFadeLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::ShopPanel:
		return ShopPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::SkillsPanel:
		return SkillsPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::RetreatPanel:
	case Kind::SystemMenu:
	case Kind::SlidingPanel:
	case Kind::BackPanel:
	case Kind::StatisticsPanel:
	case Kind::ItemDetails:
		return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::SoundPrompt:
		return SoundPromptLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::StageChoices:
		return StageChoicesLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::StageResults:
		return StageResultsLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::TitleMenu:
		return TitleMenuLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::TownChoices:
		return TownChoicesLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::TownMap:
		return TownMapLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::Tutorial:
		return TutorialLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::UpgradeShop:
		return UpgradeShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::Warehouse:
		return WarehouseLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::BackgroundStrip:
	case Kind::WidgetGroup:
	case Kind::TileViewport:
	case Kind::LayerViewport:
	case Kind::TownDialogue:
	case Kind::TownPanel:
	case Kind::TownView:
	case Kind::TownController:
	case Kind::StagePreview:
	case Kind::WorldOverlay:
	case Kind::HeroPortrait:
	case Kind::SkillGauge:
	case Kind::HeroRecordPanel:
	case Kind::UpgradeStats:
	case Kind::AttributeBar:
	case Kind::HeroLevelBar:
	case Kind::LootLayer:
	case Kind::ExitGate:
	case Kind::PotionButton:
	case Kind::BattleHotbar:
	case Kind::BattleHud:
	case Kind::ComboDisplay:
	case Kind::BattleBackground:
	case Kind::DefeatCountdown:
	case Kind::Battlefield:
	case Kind::DungeonTiles:
	case Kind::Panel:
		return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	case Kind::WorldMap:
		return WorldMapLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	default:
		return WidgetLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
	}
}

bool Behavior::WidgetIsDrawEnabled(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleHotbar:
		return BattleHotbarLogic::IsDrawEnabled(Runtime, Self);
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::HeroActor:
	case Kind::LevelUpEffect:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
	case Kind::ActorEffect:
	case Kind::BattleSprite:
	case Kind::AttackEffect:
	case Kind::SmokeEffect:
	case Kind::FireBurst:
	case Kind::FireTrail:
	case Kind::FireWave:
	case Kind::BladeWave:
	case Kind::IceProjectile:
	case Kind::FireSpell:
	case Kind::MeteorSpell:
	case Kind::BossFlame:
	case Kind::IceBurst:
	case Kind::IceShard:
	case Kind::FireBlast:
	case Kind::SmokeCloud:
	case Kind::BossBolt:
	case Kind::BossVolley:
	case Kind::BossFlameTrail:
	case Kind::MonsterSpawn:
	case Kind::BossDeath:
	case Kind::BlastProjectile:
	case Kind::BossOrb:
	case Kind::ChainedOrb:
	case Kind::OrbProjectile:
	case Kind::BossSpark:
	case Kind::BossStrike:
	case Kind::ShadowProjectile:
	case Kind::EnemyProjectile:
	case Kind::EnemySpawn:
	case Kind::BossShot:
	case Kind::EnemyArrow:
	case Kind::AreaAttack:
	case Kind::HeroGlow:
	case Kind::ArrowAttack:
	case Kind::BladeAttack:
	case Kind::FireAttack:
	case Kind::RockEffect:
	case Kind::HitEffect:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
	case Kind::FlameSprite:
		return FlameSpriteLogic::IsDrawEnabled(Runtime, Self);
	case Kind::ImpactTrail:
	case Kind::SlashEffect:
		return SlashEffectLogic::IsDrawEnabled(Runtime, Self);
	default:
		return WidgetLogic::IsDrawEnabled(Runtime, Self);
	}
}

bool Behavior::WidgetIsEnabled(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HeroStatLine:
		return HeroStatLineLogic::IsEnabled(Runtime, Self);
	default:
		return WidgetLogic::IsEnabled(Runtime, Self);
	}
}

bool Behavior::WidgetIsVisible(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::FlameSprite:
		return FlameSpriteLogic::IsVisible(Runtime, Self);
	default:
		return WidgetLogic::IsVisible(Runtime, Self);
	}
}

void Behavior::WidgetOnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AnimatedSprite:
	case Kind::TownParticle:
	case Kind::HeroAura:
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::CoinSprite:
	case Kind::LevelUpEffect:
	case Kind::DirectionPrompt:
	case Kind::ActorEffect:
	case Kind::BattleSprite:
	case Kind::AttackEffect:
	case Kind::SmokeEffect:
	case Kind::FireBurst:
	case Kind::ImpactTrail:
	case Kind::FireTrail:
	case Kind::FireWave:
	case Kind::BladeWave:
	case Kind::SlashEffect:
	case Kind::IceProjectile:
	case Kind::FireSpell:
	case Kind::MeteorSpell:
	case Kind::BossFlame:
	case Kind::IceBurst:
	case Kind::IceShard:
	case Kind::FireBlast:
	case Kind::SmokeCloud:
	case Kind::BossBolt:
	case Kind::SummonSprite:
	case Kind::BossVolley:
	case Kind::BossFlameTrail:
	case Kind::MonsterSpawn:
	case Kind::BossSprite:
	case Kind::BossDeath:
	case Kind::BlastProjectile:
	case Kind::BossOrb:
	case Kind::ChainedOrb:
	case Kind::FlameSprite:
	case Kind::OrbProjectile:
	case Kind::BossSpark:
	case Kind::BossStrike:
	case Kind::ShadowProjectile:
	case Kind::EnemyProjectile:
	case Kind::EnemySpawn:
	case Kind::BossShot:
	case Kind::EnemyArrow:
	case Kind::AreaAttack:
	case Kind::HeroGlow:
	case Kind::ArrowAttack:
	case Kind::BladeAttack:
	case Kind::FireAttack:
	case Kind::RockEffect:
	case Kind::HitEffect:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::AppraisalShop:
		return AppraisalShopLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::AudioPanel:
		return AudioPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::BackPanel:
		return BackPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::Backpack:
		return BackpackLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::BattleHud:
		return BattleHudLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::ChapterDialogue:
		return ChapterDialogueLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::Tutorial:
	case Kind::Dungeon:
	case Kind::Combat:
	case Kind::FloorCombat:
		return CombatLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::CreditsPanel:
		return CreditsPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::DungeonMap:
		return DungeonMapLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::EquipmentChange:
		return EquipmentChangeLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::EquipmentShop:
		return EquipmentShopLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::EquipmentSlots:
		return EquipmentSlotsLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::FloorPicker:
		return FloorPickerLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::GambleShop:
		return GambleShopLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::GameMenu:
		return GameMenuLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::HelpPanel:
		return HelpPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
		return HeroActorLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::HeroSelect:
		return HeroSelectLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::HeroStatus:
		return HeroStatusLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::ItemDetails:
		return ItemDetailsLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::LayerViewport:
	case Kind::BattleBackground:
		return LayerViewportLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::LootLayer:
		return LootLayerLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::PotionShop:
		return PotionShopLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::RankHistory:
		return RankHistoryLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::RetreatPanel:
		return RetreatPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::ReturnToTitle:
		return ReturnToTitleLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::ShopPanel:
		return ShopPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::SkillsPanel:
		return SkillsPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::StagePreview:
		return StagePreviewLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::StageResults:
		return StageResultsLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::StatisticsPanel:
		return StatisticsPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::SystemMenu:
		return SystemMenuLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::TileViewport:
	case Kind::DungeonTiles:
		return TileViewportLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::TitleMenu:
		return TitleMenuLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::TownController:
		return TownControllerLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::TownDialogue:
		return TownDialogueLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::UpgradeShop:
		return UpgradeShopLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::Warehouse:
		return WarehouseLogic::OnAttach(Runtime, Self, WidgetGroup);
	case Kind::WorldOverlay:
		return WorldOverlayLogic::OnAttach(Runtime, Self, WidgetGroup);
	default:
		return WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	}
}

void Behavior::WidgetOnDetach(Engine& Runtime, GameValue Self, GameValue IncomingWidgetGroup)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleDialogue:
		return BattleDialogueLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::ChapterDialogue:
		return ChapterDialogueLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::Tutorial:
	case Kind::Combat:
	case Kind::FloorCombat:
		return CombatLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::Dungeon:
		return DungeonLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::GameMenu:
		return GameMenuLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::LayerViewport:
	case Kind::BattleBackground:
		return LayerViewportLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::StageResults:
		return StageResultsLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::TileViewport:
	case Kind::DungeonTiles:
		return TileViewportLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::TitleMenu:
		return TitleMenuLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::TownController:
		return TownControllerLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::TownView:
		return TownViewLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::WorldMap:
		return WorldMapLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	case Kind::WorldOverlay:
		return WorldOverlayLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	default:
		return WidgetLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
	}
}

void Behavior::WidgetOnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Combatant:
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::ManaHero:
		return CombatantLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
	case Kind::EnemyActor:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
	case Kind::RageHero:
		return RageHeroLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
	case Kind::TownMap:
		return TownMapLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
	case Kind::WorldRoute:
		return WorldRouteLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
	default:
		return WidgetLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
	}
}

GameValue Behavior::WidgetParentScene(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Scene:
	case Kind::BattleScene:
	case Kind::HeroScene:
	case Kind::ChapterScene:
	case Kind::TitleScene:
	case Kind::SoundPrompt:
	case Kind::TownScene:
	case Kind::WorldScene:
	case Kind::GameScene:
	case Kind::Prologue:
		return SceneLogic::ParentScene(Runtime, Self);
	default:
		return WidgetLogic::ParentScene(Runtime, Self);
	}
}

GameValue Behavior::WidgetRightEdge(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::LayerViewport:
	case Kind::BattleBackground:
		return LayerViewportLogic::RightEdge(Runtime, Self);
	default:
		return WidgetLogic::RightEdge(Runtime, Self);
	}
}

GameValue Behavior::WidgetScreenX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Scene:
	case Kind::BattleScene:
	case Kind::HeroScene:
	case Kind::ChapterScene:
	case Kind::TitleScene:
	case Kind::SoundPrompt:
	case Kind::TownScene:
	case Kind::WorldScene:
	case Kind::GameScene:
	case Kind::Prologue:
		return SceneLogic::ScreenX(Runtime, Self);
	default:
		return WidgetLogic::ScreenX(Runtime, Self);
	}
}

GameValue Behavior::WidgetScreenY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BattleHotbar:
		return BattleHotbarLogic::ScreenY(Runtime, Self);
	case Kind::Scene:
	case Kind::BattleScene:
	case Kind::HeroScene:
	case Kind::ChapterScene:
	case Kind::TitleScene:
	case Kind::SoundPrompt:
	case Kind::TownScene:
	case Kind::WorldScene:
	case Kind::GameScene:
	case Kind::Prologue:
		return SceneLogic::ScreenY(Runtime, Self);
	default:
		return WidgetLogic::ScreenY(Runtime, Self);
	}
}

void Behavior::WidgetSetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::HeroActor:
	case Kind::EnergyHero:
	case Kind::RageHero:
	case Kind::ManaHero:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
	case Kind::LootLayer:
		return LootLayerLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
	case Kind::TownMap:
		return TownMapLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
	case Kind::WorldRoute:
		return WorldRouteLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
	default:
		return WidgetLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
	}
}

void Behavior::WidgetSetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::PanelChoices:
		return PanelChoicesLogic::SetEnabled(Runtime, Self, Enabled);
	default:
		return WidgetLogic::SetEnabled(Runtime, Self, Enabled);
	}
}

void Behavior::WidgetTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::GaugeFill:
	case Kind::AnimatedGauge:
		return AnimatedGaugeLogic::Tick(Runtime, Self);
	case Kind::AnimatedSprite:
	case Kind::SummonSprite:
	case Kind::BossSprite:
		return AnimatedSpriteLogic::Tick(Runtime, Self);
	case Kind::ArrowAttack:
		return ArrowAttackLogic::Tick(Runtime, Self);
	case Kind::Combatant:
	case Kind::EnemyActor:
	case Kind::ActorEffect:
	case Kind::BattleSprite:
	case Kind::AttackEffect:
	case Kind::FireBurst:
	case Kind::FireTrail:
	case Kind::FireSpell:
	case Kind::BossFlame:
	case Kind::IceBurst:
	case Kind::IceShard:
	case Kind::FireBlast:
	case Kind::BossFlameTrail:
	case Kind::MonsterSpawn:
	case Kind::BossDeath:
	case Kind::BlastProjectile:
	case Kind::FlameSprite:
	case Kind::BossStrike:
	case Kind::ShadowProjectile:
	case Kind::EnemyProjectile:
	case Kind::EnemySpawn:
	case Kind::BossShot:
	case Kind::AreaAttack:
	case Kind::FireAttack:
	case Kind::HitEffect:
	case Kind::EnemyPattern21:
	case Kind::EnemyPattern9:
	case Kind::EnemyPattern23:
	case Kind::EnemyPattern3:
	case Kind::EnemyPattern15:
	case Kind::EnemyPattern20:
	case Kind::EnemyPattern19:
	case Kind::EnemyPattern12:
	case Kind::EnemyPattern6:
	case Kind::EnemyPattern22:
	case Kind::EnemyPattern18:
	case Kind::EnemyPattern0:
		return BattleSpriteLogic::Tick(Runtime, Self);
	case Kind::BladeAttack:
		return BladeAttackLogic::Tick(Runtime, Self);
	case Kind::BladeWave:
		return BladeWaveLogic::Tick(Runtime, Self);
	case Kind::BossBolt:
		return BossBoltLogic::Tick(Runtime, Self);
	case Kind::BossOrb:
		return BossOrbLogic::Tick(Runtime, Self);
	case Kind::BossSpark:
		return BossSparkLogic::Tick(Runtime, Self);
	case Kind::BossVolley:
		return BossVolleyLogic::Tick(Runtime, Self);
	case Kind::CoinSprite:
		return CoinSpriteLogic::Tick(Runtime, Self);
	case Kind::CursorFlash:
		return CursorFlashLogic::Tick(Runtime, Self);
	case Kind::DefeatCountdown:
		return DefeatCountdownLogic::Tick(Runtime, Self);
	case Kind::DirectionPrompt:
		return DirectionPromptLogic::Tick(Runtime, Self);
	case Kind::EnemyArrow:
		return EnemyArrowLogic::Tick(Runtime, Self);
	case Kind::EnergyHero:
		return EnergyHeroLogic::Tick(Runtime, Self);
	case Kind::ExitGate:
		return ExitGateLogic::Tick(Runtime, Self);
	case Kind::FireWave:
		return FireWaveLogic::Tick(Runtime, Self);
	case Kind::FloatingLabel:
		return FloatingLabelLogic::Tick(Runtime, Self);
	case Kind::FloorCombat:
		return FloorCombatLogic::Tick(Runtime, Self);
	case Kind::GameMenu:
		return GameMenuLogic::Tick(Runtime, Self);
	case Kind::GroundLabel:
		return GroundLabelLogic::Tick(Runtime, Self);
	case Kind::HeroActor:
	case Kind::RageHero:
		return HeroActorLogic::Tick(Runtime, Self);
	case Kind::HeroAura:
		return HeroAuraLogic::Tick(Runtime, Self);
	case Kind::HeroGlow:
		return HeroGlowLogic::Tick(Runtime, Self);
	case Kind::HeroMarker:
		return HeroMarkerLogic::Tick(Runtime, Self);
	case Kind::IceProjectile:
		return IceProjectileLogic::Tick(Runtime, Self);
	case Kind::ImpactTrail:
		return ImpactTrailLogic::Tick(Runtime, Self);
	case Kind::LevelUpEffect:
		return LevelUpEffectLogic::Tick(Runtime, Self);
	case Kind::ManaHero:
		return ManaHeroLogic::Tick(Runtime, Self);
	case Kind::MenuIcon:
		return MenuIconLogic::Tick(Runtime, Self);
	case Kind::MeteorSpell:
		return MeteorSpellLogic::Tick(Runtime, Self);
	case Kind::Notification:
		return NotificationLogic::Tick(Runtime, Self);
	case Kind::ChainedOrb:
	case Kind::OrbProjectile:
		return OrbProjectileLogic::Tick(Runtime, Self);
	case Kind::Paragraph:
	case Kind::HeroStatsText:
		return ParagraphLogic::Tick(Runtime, Self);
	case Kind::RockEffect:
		return RockEffectLogic::Tick(Runtime, Self);
	case Kind::Scene:
	case Kind::BattleScene:
	case Kind::HeroScene:
	case Kind::ChapterScene:
	case Kind::TitleScene:
	case Kind::SoundPrompt:
	case Kind::TownScene:
	case Kind::WorldScene:
	case Kind::GameScene:
	case Kind::Prologue:
		return SceneLogic::Tick(Runtime, Self);
	case Kind::SceneTransition:
		return SceneTransitionLogic::Tick(Runtime, Self);
	case Kind::ScreenFade:
		return ScreenFadeLogic::Tick(Runtime, Self);
	case Kind::SlashEffect:
		return SlashEffectLogic::Tick(Runtime, Self);
	case Kind::SmokeCloud:
		return SmokeCloudLogic::Tick(Runtime, Self);
	case Kind::SmokeEffect:
		return SmokeEffectLogic::Tick(Runtime, Self);
	case Kind::StageName:
		return StageNameLogic::Tick(Runtime, Self);
	case Kind::TargetMarker:
		return TargetMarkerLogic::Tick(Runtime, Self);
	case Kind::TownCloud:
		return TownCloudLogic::Tick(Runtime, Self);
	case Kind::TownLabel:
		return TownLabelLogic::Tick(Runtime, Self);
	case Kind::TownParticle:
		return TownParticleLogic::Tick(Runtime, Self);
	case Kind::BackgroundStrip:
	case Kind::WidgetGroup:
	case Kind::ChoiceList:
	case Kind::TileViewport:
	case Kind::LayerViewport:
	case Kind::ShopPanel:
	case Kind::TownDialogue:
	case Kind::Warehouse:
	case Kind::TownPanel:
	case Kind::TownChoices:
	case Kind::EquipmentShop:
	case Kind::UpgradeShop:
	case Kind::AppraisalShop:
	case Kind::PotionShop:
	case Kind::GambleShop:
	case Kind::TownView:
	case Kind::TownController:
	case Kind::TitleMenu:
	case Kind::StageChoices:
	case Kind::StagePreview:
	case Kind::FloorPicker:
	case Kind::WorldMap:
	case Kind::WorldOverlay:
	case Kind::HeroSelect:
	case Kind::HeroPortrait:
	case Kind::SkillGauge:
	case Kind::HeroRecordPanel:
	case Kind::UpgradeStats:
	case Kind::AttributeBar:
	case Kind::HeroLevelBar:
	case Kind::LootLayer:
	case Kind::Tutorial:
	case Kind::PotionButton:
	case Kind::BattleHotbar:
	case Kind::BattleHud:
	case Kind::DungeonMap:
	case Kind::RetreatPanel:
	case Kind::ComboDisplay:
	case Kind::StageResults:
	case Kind::BattleDialogue:
	case Kind::BattleBackground:
	case Kind::Dungeon:
	case Kind::Combat:
	case Kind::Battlefield:
	case Kind::DungeonTiles:
	case Kind::HelpPanel:
	case Kind::SkillActions:
	case Kind::CreditsPanel:
	case Kind::HeroStatus:
	case Kind::PanelChoices:
	case Kind::EquipmentChange:
	case Kind::SystemMenu:
	case Kind::QuestDialogue:
	case Kind::EquipmentSlots:
	case Kind::SlidingPanel:
	case Kind::ChapterDialogue:
	case Kind::BackPanel:
	case Kind::Panel:
	case Kind::ItemActions:
	case Kind::StatisticsPanel:
	case Kind::RankHistory:
	case Kind::ChoiceMenu:
	case Kind::ReturnToTitle:
	case Kind::Backpack:
	case Kind::SkillsPanel:
	case Kind::AudioPanel:
	case Kind::ItemDetails:
		return WidgetGroupLogic::Tick(Runtime, Self);
	default:
		return WidgetLogic::Tick(Runtime, Self);
	}
}
