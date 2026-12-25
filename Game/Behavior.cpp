#include "Behavior.h"

void Behavior::AnimatedSpriteDraw(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::LevelUpEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::ActorEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BattleSprite:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::AttackEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::FireBurst:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::ImpactTrail:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::FireTrail:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::FireWave:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BladeWave:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::SlashEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::IceProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::FireSpell:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::MeteorSpell:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossFlame:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::IceBurst:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::IceShard:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::FireBlast:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::SmokeCloud:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossBolt:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossFlameTrail:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::MonsterSpawn:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossDeath:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BlastProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossOrb:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::ChainedOrb:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::FlameSprite:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::OrbProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossSpark:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossStrike:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::ShadowProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemySpawn:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::AreaAttack:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::HeroGlow:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::ArrowAttack:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BladeAttack:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::FireAttack:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::RockEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::HitEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossShot:
		{
			return BossShotLogic::Draw(Runtime, Self, Context);
		}
		case Kind::BossVolley:
		{
			return BossVolleyLogic::Draw(Runtime, Self, Context);
		}
		case Kind::Combatant:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyActor:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern21:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern9:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern23:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern3:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern15:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern20:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern19:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern12:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern6:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern22:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern18:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyPattern0:
		{
			return CombatantLogic::Draw(Runtime, Self, Context);
		}
		case Kind::DirectionPrompt:
		{
			return DirectionPromptLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnemyArrow:
		{
			return EnemyArrowLogic::Draw(Runtime, Self, Context);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::Draw(Runtime, Self, Context);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Draw(Runtime, Self, Context);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::Draw(Runtime, Self, Context);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::Draw(Runtime, Self, Context);
		}
		case Kind::SmokeEffect:
		{
			return SmokeEffectLogic::Draw(Runtime, Self, Context);
		}
		case Kind::SummonSprite:
		{
			return SummonSpriteLogic::Draw(Runtime, Self, Context);
		}
		default:
		{
			return AnimatedSpriteLogic::Draw(Runtime, Self, Context);
		}
	}
}

void Behavior::AnimatedSpriteDrawAt(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TransformMode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
		default:
		{
			return AnimatedSpriteLogic::DrawAt(Runtime, Self, Context, X, Y, TransformMode);
		}
	}
}

void Behavior::AnimatedSpriteOnActionFinished(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::LevelUpEffect:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::AttackEffect:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::SmokeEffect:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::ImpactTrail:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::SlashEffect:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::FireSpell:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossFlame:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::IceBurst:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::FireBlast:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::SmokeCloud:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossFlameTrail:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::MonsterSpawn:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossDeath:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BlastProjectile:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::ChainedOrb:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::OrbProjectile:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::ShadowProjectile:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyProjectile:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemySpawn:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::AreaAttack:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::HeroGlow:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::HitEffect:
		{
			return ActorEffectLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::ArrowAttack:
		{
			return ArrowAttackLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BattleSprite:
		{
			return BattleSpriteLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BladeAttack:
		{
			return BladeAttackLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BladeWave:
		{
			return BladeWaveLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossBolt:
		{
			return BossBoltLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossOrb:
		{
			return BossOrbLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossShot:
		{
			return BossShotLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossSpark:
		{
			return BossSparkLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossSprite:
		{
			return BossSpriteLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossStrike:
		{
			return BossStrikeLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::BossVolley:
		{
			return BossVolleyLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::CoinSprite:
		{
			return CoinSpriteLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::Combatant:
		{
			return CombatantLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return CombatantLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyArrow:
		{
			return EnemyArrowLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyPattern18Logic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyPattern19Logic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyPattern20Logic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyPattern22Logic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyPattern23Logic::OnActionFinished(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::FireAttack:
		{
			return FireAttackLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::FireBurst:
		{
			return FireBurstLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::FireTrail:
		{
			return FireTrailLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::FireWave:
		{
			return FireWaveLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::FlameSprite:
		{
			return FlameSpriteLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::HeroAura:
		{
			return HeroAuraLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::IceProjectile:
		{
			return IceProjectileLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::IceShard:
		{
			return IceShardLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::MeteorSpell:
		{
			return MeteorSpellLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::OnActionFinished(Runtime, Self);
		}
		case Kind::RockEffect:
		{
			return RockEffectLogic::OnActionFinished(Runtime, Self);
		}
		default:
		{
			return AnimatedSpriteLogic::OnActionFinished(Runtime, Self);
		}
	}
}

void Behavior::AnimatedSpriteOnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BladeWave:
		{
			return BladeWaveLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::BossFlame:
		{
			return BossFlameLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::BossFlameTrail:
		{
			return BossFlameTrailLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::BossShot:
		{
			return BossShotLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::BossStrike:
		{
			return BossStrikeLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::BossVolley:
		{
			return BossVolleyLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyPattern0Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyPattern12Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyPattern15Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyPattern18Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyPattern19Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyPattern20Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyPattern21Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyPattern22Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyPattern23Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyPattern3Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyPattern6Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyPattern9Logic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::FireBlast:
		{
			return FireBlastLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::FireSpell:
		{
			return FireSpellLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::IceBurst:
		{
			return IceBurstLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::IceProjectile:
		{
			return IceProjectileLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::ShadowProjectile:
		{
			return ShadowProjectileLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		default:
		{
			return AnimatedSpriteLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
	}
}

void Behavior::AnimatedSpriteSetTransform(Engine& Runtime, GameValue Self, GameValue Transform)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Combatant:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyActor:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::HeroActor:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::LevelUpEffect:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnergyHero:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::RageHero:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::ManaHero:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::ActorEffect:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BattleSprite:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::AttackEffect:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::SmokeEffect:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::FireBurst:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::ImpactTrail:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::FireTrail:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::FireWave:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BladeWave:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::SlashEffect:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::IceProjectile:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::FireSpell:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::MeteorSpell:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossFlame:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::IceBurst:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::IceShard:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::FireBlast:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::SmokeCloud:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossBolt:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossVolley:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossFlameTrail:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::MonsterSpawn:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossDeath:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BlastProjectile:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossOrb:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::ChainedOrb:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::FlameSprite:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::OrbProjectile:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossSpark:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossStrike:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::ShadowProjectile:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyProjectile:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemySpawn:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BossShot:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyArrow:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::AreaAttack:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::HeroGlow:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::ArrowAttack:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::BladeAttack:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::FireAttack:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::RockEffect:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::HitEffect:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern21:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern9:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern23:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern3:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern15:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern20:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern19:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern12:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern6:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern22:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern18:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		case Kind::EnemyPattern0:
		{
			return BattleSpriteLogic::FaceDirection(Runtime, Self, Transform);
		}
		default:
		{
			return AnimatedSpriteLogic::SetTransform(Runtime, Self, Transform);
		}
	}
}

void Behavior::AnimatedSpriteStartAction(Engine& Runtime, GameValue Self, GameValue Action)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BossStrike:
		{
			return BossStrikeLogic::StartAction(Runtime, Self, Action);
		}
		default:
		{
			return AnimatedSpriteLogic::StartAction(Runtime, Self, Action);
		}
	}
}

void Behavior::AnimatedSpriteTick(Engine& Runtime, GameValue Sprite)
{
	switch (Runtime.ObjectKind(Sprite))
	{
		case Kind::ArrowAttack:
		{
			return ArrowAttackLogic::Tick(Runtime, Sprite);
		}
		case Kind::Combatant:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyActor:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::ActorEffect:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::BattleSprite:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::AttackEffect:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::FireBurst:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::FireTrail:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::FireSpell:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossFlame:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::IceBurst:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::IceShard:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::FireBlast:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossFlameTrail:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::MonsterSpawn:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossDeath:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::BlastProjectile:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::FlameSprite:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossStrike:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::ShadowProjectile:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyProjectile:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemySpawn:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossShot:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::AreaAttack:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::FireAttack:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::HitEffect:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern21:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern9:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern23:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern3:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern15:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern20:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern19:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern12:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern6:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern22:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern18:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyPattern0:
		{
			return BattleSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::BladeAttack:
		{
			return BladeAttackLogic::Tick(Runtime, Sprite);
		}
		case Kind::BladeWave:
		{
			return BladeWaveLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossBolt:
		{
			return BossBoltLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossOrb:
		{
			return BossOrbLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossSpark:
		{
			return BossSparkLogic::Tick(Runtime, Sprite);
		}
		case Kind::BossVolley:
		{
			return BossVolleyLogic::Tick(Runtime, Sprite);
		}
		case Kind::CoinSprite:
		{
			return CoinSpriteLogic::Tick(Runtime, Sprite);
		}
		case Kind::DirectionPrompt:
		{
			return DirectionPromptLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnemyArrow:
		{
			return EnemyArrowLogic::Tick(Runtime, Sprite);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::Tick(Runtime, Sprite);
		}
		case Kind::FireWave:
		{
			return FireWaveLogic::Tick(Runtime, Sprite);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Tick(Runtime, Sprite);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::Tick(Runtime, Sprite);
		}
		case Kind::HeroAura:
		{
			return HeroAuraLogic::Tick(Runtime, Sprite);
		}
		case Kind::HeroGlow:
		{
			return HeroGlowLogic::Tick(Runtime, Sprite);
		}
		case Kind::IceProjectile:
		{
			return IceProjectileLogic::Tick(Runtime, Sprite);
		}
		case Kind::ImpactTrail:
		{
			return ImpactTrailLogic::Tick(Runtime, Sprite);
		}
		case Kind::LevelUpEffect:
		{
			return LevelUpEffectLogic::Tick(Runtime, Sprite);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::Tick(Runtime, Sprite);
		}
		case Kind::MeteorSpell:
		{
			return MeteorSpellLogic::Tick(Runtime, Sprite);
		}
		case Kind::ChainedOrb:
		{
			return OrbProjectileLogic::Tick(Runtime, Sprite);
		}
		case Kind::OrbProjectile:
		{
			return OrbProjectileLogic::Tick(Runtime, Sprite);
		}
		case Kind::RockEffect:
		{
			return RockEffectLogic::Tick(Runtime, Sprite);
		}
		case Kind::SlashEffect:
		{
			return SlashEffectLogic::Tick(Runtime, Sprite);
		}
		case Kind::SmokeCloud:
		{
			return SmokeCloudLogic::Tick(Runtime, Sprite);
		}
		case Kind::SmokeEffect:
		{
			return SmokeEffectLogic::Tick(Runtime, Sprite);
		}
		case Kind::TownParticle:
		{
			return TownParticleLogic::Tick(Runtime, Sprite);
		}
		default:
		{
			return AnimatedSpriteLogic::Tick(Runtime, Sprite);
		}
	}
}

bool Behavior::AttackEffectOnHit(Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ArrowAttack:
		{
			return ArrowAttackLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BladeAttack:
		{
			return BladeAttackLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BladeWave:
		{
			return BladeWaveLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BossBolt:
		{
			return BossBoltLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BossFlame:
		{
			return BossFlameLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BossFlameTrail:
		{
			return BossFlameTrailLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BossOrb:
		{
			return BossOrbLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BossShot:
		{
			return BossShotLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BossSpark:
		{
			return BossSparkLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::BossVolley:
		{
			return BossVolleyLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::ChainedOrb:
		{
			return ChainedOrbLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyArrow:
		{
			return EnemyArrowLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::FireAttack:
		{
			return FireAttackLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::FireBlast:
		{
			return FireBlastLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::FireSpell:
		{
			return FireSpellLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::FireWave:
		{
			return FireWaveLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::IceBurst:
		{
			return IceBurstLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::IceProjectile:
		{
			return IceProjectileLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::IceShard:
		{
			return IceShardLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::MeteorSpell:
		{
			return MeteorSpellLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::OrbProjectile:
		{
			return OrbProjectileLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::ShadowProjectile:
		{
			return ShadowProjectileLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		default:
		{
			return AttackEffectLogic::OnHit(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
	}
}

bool Behavior::AttackEffectShouldStopAfterHit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ArrowAttack:
		{
			return ArrowAttackLogic::ShouldStopAfterHit(Runtime, Self);
		}
		default:
		{
			return AttackEffectLogic::ShouldStopAfterHit(Runtime, Self);
		}
	}
}

bool Behavior::BattleSpriteCanTurn(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Combatant:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::CanTurn(Runtime, Self);
		}
		default:
		{
			return BattleSpriteLogic::CanTurn(Runtime, Self);
		}
	}
}

bool Behavior::BattleSpriteIsDrawEnabled(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::FlameSprite:
		{
			return FlameSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::ImpactTrail:
		{
			return SlashEffectLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::SlashEffect:
		{
			return SlashEffectLogic::IsDrawEnabled(Runtime, Self);
		}
		default:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
	}
}

void Behavior::BattleSpriteSetMoveSpeed(Engine& Runtime, GameValue Self, GameValue MoveSpeed)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ChainedOrb:
		{
			return OrbProjectileLogic::SetMoveSpeed(Runtime, Self, MoveSpeed);
		}
		case Kind::OrbProjectile:
		{
			return OrbProjectileLogic::SetMoveSpeed(Runtime, Self, MoveSpeed);
		}
		default:
		{
			return BattleSpriteLogic::SetMoveSpeed(Runtime, Self, MoveSpeed);
		}
	}
}

void Behavior::BattleSpriteUpdateActor(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::UpdateActor(Runtime, Self);
		}
		default:
		{
			return BattleSpriteLogic::UpdateActor(Runtime, Self);
		}
	}
}

void Behavior::BattleSpriteUpdateMotion(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Combatant:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return CombatantLogic::AddSmokeEffect(Runtime, Self);
		}
		default:
		{
			return BattleSpriteLogic::UpdateMotion(Runtime, Self);
		}
	}
}

void Behavior::ChoiceListActivate(Engine& Runtime, GameValue Self, GameValue SelectedLabel)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ChoiceMenu:
		{
			return ChoiceMenuLogic::Activate(Runtime, Self, SelectedLabel);
		}
		case Kind::ItemActions:
		{
			return ItemActionsLogic::Activate(Runtime, Self, SelectedLabel);
		}
		case Kind::SkillActions:
		{
			return SkillActionsLogic::HandleSkillChoice(Runtime, Self, SelectedLabel);
		}
		case Kind::StageChoices:
		{
			return StageChoicesLogic::Activate(Runtime, Self, SelectedLabel);
		}
		case Kind::TownChoices:
		{
			return TownChoicesLogic::Activate(Runtime, Self, SelectedLabel);
		}
		default:
		{
			return ChoiceListLogic::Activate(Runtime, Self, SelectedLabel);
		}
	}
}

void Behavior::ChoiceListSelectionChanged(
	Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::TownChoices:
		{
			return ChoiceMenuLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
		}
		case Kind::SkillActions:
		{
			return ChoiceMenuLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
		}
		case Kind::ItemActions:
		{
			return ChoiceMenuLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
		}
		case Kind::ChoiceMenu:
		{
			return ChoiceMenuLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
		}
		case Kind::PanelChoices:
		{
			return PanelChoicesLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
		}
		case Kind::StageChoices:
		{
			return StageChoicesLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
		}
		default:
		{
			return ChoiceListLogic::SelectionChanged(Runtime, Self, PreviousSelection, CurrentSelection);
		}
	}
}

void Behavior::CombatAddDefeatCountdown(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::AddRetreatPanel(Runtime, Self);
		}
		default:
		{
			return CombatLogic::AddDefeatCountdown(Runtime, Self);
		}
	}
}

void Behavior::CombatAddFloatingLabel(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::ShowItemPickup(Runtime, Self, Equipment);
		}
		default:
		{
			return CombatLogic::AddFloatingLabel(Runtime, Self, Equipment);
		}
	}
}

void Behavior::CombatAddScreenFade(Engine& Runtime, GameValue Self, GameValue FadeTicks)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::ChangeRoom(Runtime, Self, FadeTicks);
		}
		case Kind::FloorCombat:
		{
			return FloorCombatLogic::ChangeRoom(Runtime, Self, FadeTicks);
		}
		default:
		{
			return CombatLogic::AddScreenFade(Runtime, Self, FadeTicks);
		}
	}
}

GameValue Behavior::CombatantAccuracy(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::Accuracy(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::Accuracy(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::Accuracy(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::Accuracy(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::Accuracy(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::AttackPower(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::AttackPower(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::AttackPower(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantBaseResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::BaseResistance(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::BaseResistance(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::BaseResistance(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantCalculateDamage(Engine& Runtime, GameValue Target, GameValue Hit)
{
	switch (Runtime.ObjectKind(Target))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::CalculateDamage(Runtime, Target, Hit);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::CalculateDamage(Runtime, Target, Hit);
		}
		default:
		{
			return CombatantLogic::CalculateDamage(Runtime, Target, Hit);
		}
	}
}

bool Behavior::CombatantCanAct(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::IsSkillReady(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::IsSkillReady(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::IsSkillReady(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::IsSkillReady(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CanAct(Runtime, Self);
		}
	}
}

bool Behavior::CombatantCanBeFrozen(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::UsesEarlyEncounterRules(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CanBeFrozen(Runtime, Self);
		}
	}
}

bool Behavior::CombatantCanBeHit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::CanBeHit(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::CanBeHit(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CanBeHit(Runtime, Self);
		}
	}
}

bool Behavior::CombatantCanBeKnockedBack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::CanBeKnockedBack(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::CanBeKnockedBack(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CanBeKnockedBack(Runtime, Self);
		}
	}
}

bool Behavior::CombatantCanBeLaunched(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::IsNormalEnemy(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::CanBeLaunched(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::CanBeLaunched(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::CanBeLaunched(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CanBeLaunched(Runtime, Self);
		}
	}
}

bool Behavior::CombatantCanBeStunned(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::IsEarlyEncounter(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CanBeStunned(Runtime, Self);
		}
	}
}

bool Behavior::CombatantCanMove(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::CanMove(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CanMove(Runtime, Self);
		}
	}
}

bool Behavior::CombatantCanReactToHit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::IsNormalOrIdle(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::CanReactToHit(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::CanReactToHit(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::CanReactToHit(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CanReactToHit(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantCriticalChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::CriticalChance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CriticalChance(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::CriticalChance(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::CriticalChance(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CriticalChance(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantCriticalMultiplier(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::CriticalMultiplier(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::CriticalMultiplier(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantEvasion(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::Evasion(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::Evasion(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::Evasion(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::Evasion(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::Evasion(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantEvasionAgainstLevel(Engine& Runtime, GameValue Self, GameValue AttackerLevel)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
		default:
		{
			return CombatantLogic::EvasionAgainstLevel(Runtime, Self, AttackerLevel);
		}
	}
}

GameValue Behavior::CombatantFireDamage(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::FireDamage(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::FireDamage(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::FireDamage(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::FireDamage(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::FireDamage(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantFireResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyPattern18:
		{
			return EnemyPattern18Logic::FireResistance(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyPattern19Logic::FireResistance(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyPattern20Logic::FireResistance(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyPattern21Logic::FireResistance(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyPattern22Logic::FireResistance(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyPattern23Logic::FireResistance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::FireResistance(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::FireResistance(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::FireResistance(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::FireResistance(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::FireResistance(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantGetLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::GetLevel(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::GetLevel(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::GetLevel(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::GetLevel(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::GetLevel(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::CurrentHealth(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::CurrentHealth(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::CurrentHealth(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::CurrentHealth(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::Health(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantHitHeight(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::HitHeight(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::HitHeight(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::HitHeight(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantHitOffsetX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::HitOffsetX(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::HitOffsetX(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::HitOffsetX(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantHitOffsetY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::HitOffsetY(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::HitOffsetY(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::HitOffsetY(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantIceDamage(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::IceDamage(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::IceDamage(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::IceDamage(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::IceDamage(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::IceDamage(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantIceResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyPattern18:
		{
			return EnemyPattern18Logic::IceResistance(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyPattern19Logic::IceResistance(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyPattern20Logic::IceResistance(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyPattern21Logic::IceResistance(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyPattern22Logic::IceResistance(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyPattern23Logic::IceResistance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::IceResistance(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::IceResistance(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::IceResistance(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::IceResistance(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::IceResistance(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantLightningDamage(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::LightningDamage(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::LightningDamage(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::LightningDamage(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::LightningDamage(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::LightningDamage(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantLightningResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyPattern18:
		{
			return EnemyPattern18Logic::LightningResistance(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyPattern19Logic::LightningResistance(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyPattern20Logic::LightningResistance(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyPattern21Logic::LightningResistance(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyPattern22Logic::LightningResistance(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyPattern23Logic::LightningResistance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::LightningResistance(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::LightningResistance(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::LightningResistance(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::LightningResistance(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::LightningResistance(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantMaxHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::MaximumValue(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::MaximumValue(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::MaximumValue(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::MaximumValue(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::MaxHealth(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantMovementLimitX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::MovementLimitX(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::MovementLimitX(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::MovementLimitX(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantMovementLimitY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::MovementLimitY(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::MovementLimitY(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::MovementLimitY(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantMovementMinimumX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::MovementMinimumX(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::MovementMinimumX(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::MovementMinimumX(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantMovementMinimumY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::MovementMinimumY(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::MovementMinimumY(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::MovementMinimumY(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantNameOffsetX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::NameOffsetX(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::NameOffsetX(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatantNameOffsetY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::NameOffsetY(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::NameOffsetY(Runtime, Self);
		}
	}
}

void Behavior::CombatantOnActionComplete(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::OnActionComplete(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::OnActionComplete(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::OnActionComplete(Runtime, Self);
		}
	}
}

bool Behavior::CombatantOnDamage(Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyPattern12Logic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyPattern18Logic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyPattern22Logic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyPattern23Logic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
		default:
		{
			return CombatantLogic::OnDamage(Runtime, Self, IncomingCombatant, ElapsedTime);
		}
	}
}

GameValue Behavior::CombatantReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
		default:
		{
			return CombatantLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
		}
	}
}

void Behavior::CombatantStartAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnemyPattern18:
		{
			return EnemyPattern18Logic::StartAttack(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyPattern19Logic::StartAttack(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyPattern20Logic::StartAttack(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyPattern21Logic::StartAttack(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyPattern22Logic::StartAttack(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyPattern23Logic::StartAttack(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyPattern3Logic::StartAttack(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::StartAttack(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::StartAttack(Runtime, Self);
		}
		default:
		{
			return CombatantLogic::StartAttack(Runtime, Self);
		}
	}
}

void Behavior::CombatantTakeDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroActor:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		default:
		{
			return CombatantLogic::TakeDamage(Runtime, Self, Damage);
		}
	}
}

void Behavior::CombatAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::Attack(Runtime, Self);
		}
		default:
		{
			return CombatLogic::Attack(Runtime, Self);
		}
	}
}

bool Behavior::CombatCanReturnToTown(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Tutorial:
		{
			return TutorialLogic::CanReturnToTown(Runtime, Self);
		}
		default:
		{
			return CombatLogic::CanReturnToTown(Runtime, Self);
		}
	}
}

void Behavior::CombatCheckChapterDialogue(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::CheckChapterDialogue(Runtime, Self);
		}
		default:
		{
			return CombatLogic::CheckChapterDialogue(Runtime, Self);
		}
	}
}

void Behavior::CombatCollectCoinDrop(Engine& Runtime, GameValue Self, GameValue CoinDrop)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::ShowCoinPickup(Runtime, Self, CoinDrop);
		}
		default:
		{
			return CombatLogic::CollectCoinDrop(Runtime, Self, CoinDrop);
		}
	}
}

void Behavior::CombatCreateExits(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::CreateExits(Runtime, Self);
		}
		default:
		{
			return CombatLogic::CreateExits(Runtime, Self);
		}
	}
}

void Behavior::CombatDropCoins(Engine& Runtime, GameValue Self, GameValue DropOrigin, GameValue CoinCount)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::DropCoins(Runtime, Self, DropOrigin, CoinCount);
		}
		default:
		{
			return CombatLogic::DropCoins(Runtime, Self, DropOrigin, CoinCount);
		}
	}
}

void Behavior::CombatLoadBattlefield(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::LoadBattlefield(Runtime, Self);
		}
		case Kind::FloorCombat:
		{
			return FloorCombatLogic::LoadBattlefield(Runtime, Self);
		}
		case Kind::Tutorial:
		{
			return TutorialLogic::LoadBattlefield(Runtime, Self);
		}
		default:
		{
			return CombatLogic::LoadBattlefield(Runtime, Self);
		}
	}
}

void Behavior::CombatOnEnemyDefeated(Engine& Runtime, GameValue Self, GameValue IncomingEnemyActor)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::OnEnemyDefeated(Runtime, Self, IncomingEnemyActor);
		}
		default:
		{
			return CombatLogic::OnEnemyDefeated(Runtime, Self, IncomingEnemyActor);
		}
	}
}

void Behavior::CombatPlaceDroppedItem(
	Engine& Runtime, GameValue Self, GameValue IncomingPoint, GameValue IncomingEquipment)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::PlaceDroppedItem(Runtime, Self, IncomingPoint, IncomingEquipment);
		}
		default:
		{
			return CombatLogic::PlaceDroppedItem(Runtime, Self, IncomingPoint, IncomingEquipment);
		}
	}
}

void Behavior::CombatPlaceEnemies(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::PlaceEnemies(Runtime, Self);
		}
		case Kind::FloorCombat:
		{
			return FloorCombatLogic::PlaceEnemies(Runtime, Self);
		}
		default:
		{
			return CombatLogic::PlaceEnemies(Runtime, Self);
		}
	}
}

void Behavior::CombatPrepareEncounter(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::AddQuestDialogue(Runtime, Self);
		}
		case Kind::Tutorial:
		{
			return TutorialLogic::PrepareEncounter(Runtime, Self);
		}
		default:
		{
			return CombatLogic::PrepareEncounter(Runtime, Self);
		}
	}
}

void Behavior::CombatResetPhase(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::AddStageResults(Runtime, Self);
		}
		default:
		{
			return CombatLogic::ResetPhase(Runtime, Self);
		}
	}
}

void Behavior::CombatSetupBattleHud(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::SetupBattleHud(Runtime, Self);
		}
		case Kind::FloorCombat:
		{
			return FloorCombatLogic::SetupBattleHud(Runtime, Self);
		}
		case Kind::Tutorial:
		{
			return TutorialLogic::SetupBattleHud(Runtime, Self);
		}
		default:
		{
			return CombatLogic::SetupBattleHud(Runtime, Self);
		}
	}
}

void Behavior::CombatSpawnHero(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Dungeon:
		{
			return DungeonLogic::SpawnHero(Runtime, Self);
		}
		case Kind::FloorCombat:
		{
			return FloorCombatLogic::SpawnHero(Runtime, Self);
		}
		case Kind::Tutorial:
		{
			return TutorialLogic::AddDirectionPrompt(Runtime, Self);
		}
		default:
		{
			return CombatLogic::SpawnHero(Runtime, Self);
		}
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
		{
			return RegionRendererLogic::DrawRegion(
				Runtime, Self, SourceBitmap, SourceX, SourceY, Width, Height, Transform, X, Y, Anchor);
		}
		default:
		{
			return DrawingContextLogic::DrawRegion(
				Runtime, Self, SourceBitmap, SourceX, SourceY, Width, Height, Transform, X, Y, Anchor);
		}
	}
}

void Behavior::EnemyProjectileResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ChainedOrb:
		{
			return ChainedOrbLogic::ResolveHits(Runtime, Self, HitTest);
		}
		default:
		{
			return EnemyProjectileLogic::ResolveHits(Runtime, Self, HitTest);
		}
	}
}

GameValue Behavior::GaugeSegmentDigitHeight(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::GaugeFill:
		{
			return GaugeFillLogic::DigitHeight(Runtime, Self);
		}
		case Kind::GaugeLeft:
		{
			return GaugeLeftLogic::DigitHeight(Runtime, Self);
		}
		case Kind::GaugeRight:
		{
			return GaugeRightLogic::DigitHeight(Runtime, Self);
		}
		default:
		{
			return GaugeSegmentLogic::DigitHeight(Runtime, Self);
		}
	}
}

GameValue Behavior::GaugeSegmentDigitWidth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::GaugeFill:
		{
			return GaugeFillLogic::DigitWidth(Runtime, Self);
		}
		case Kind::GaugeLeft:
		{
			return GaugeLeftLogic::DigitWidth(Runtime, Self);
		}
		case Kind::GaugeRight:
		{
			return GaugeRightLogic::DigitWidth(Runtime, Self);
		}
		default:
		{
			return GaugeSegmentLogic::DigitWidth(Runtime, Self);
		}
	}
}

void Behavior::GaugeSegmentDrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::GaugeFill:
		{
			return GaugeFillLogic::DrawContent(Runtime, Self, Context, X, Y, DigitIndex);
		}
		case Kind::GaugeLeft:
		{
			return GaugeLeftLogic::DrawContent(Runtime, Self, Context, X, Y, DigitIndex);
		}
		case Kind::GaugeRight:
		{
			return GaugeRightLogic::DrawContent(Runtime, Self, Context, X, Y, DigitIndex);
		}
		default:
		{
			return GaugeSegmentLogic::DrawContent(Runtime, Self, Context, X, Y, DigitIndex);
		}
	}
}

void Behavior::HeroActorAddLevelUpEffect(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ManaHero:
		{
			return ManaHeroLogic::LevelUp(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::AddLevelUpEffect(Runtime, Self);
		}
	}
}

void Behavior::HeroActorAssignSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::AssignSkill(Runtime, Self, IncomingHeroSkill);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::AssignSkill(Runtime, Self, IncomingHeroSkill);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::AssignSkill(Runtime, Self, IncomingHeroSkill);
		}
		default:
		{
			return HeroActorLogic::AssignSkill(Runtime, Self, IncomingHeroSkill);
		}
	}
}

GameValue Behavior::HeroActorAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::AttackPower(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::AttackPower(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::AttackPower(Runtime, Self);
		}
	}
}

GameValue Behavior::HeroActorCalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ManaHero:
		{
			return ManaHeroLogic::CalculateDamage(Runtime, Self, Hit);
		}
		default:
		{
			return HeroActorLogic::CalculateDamage(Runtime, Self, Hit);
		}
	}
}

GameValue Behavior::HeroActorCriticalChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::CriticalChance(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::CriticalChance(Runtime, Self);
		}
	}
}

GameValue Behavior::HeroActorFireResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::RageHero:
		{
			return RageHeroLogic::FireResistance(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::FireResistance(Runtime, Self);
		}
	}
}

GameValue Behavior::HeroActorHorizontalBonus(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::HorizontalBonus(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::HorizontalBonus(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::HorizontalBonus(Runtime, Self);
		}
	}
}

GameValue Behavior::HeroActorIceResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::RageHero:
		{
			return RageHeroLogic::IceResistance(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::IceResistance(Runtime, Self);
		}
	}
}

GameValue Behavior::HeroActorLightningResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::RageHero:
		{
			return RageHeroLogic::LightningResistance(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::LightningResistance(Runtime, Self);
		}
	}
}

void Behavior::HeroActorRefreshSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::RefreshSkill(Runtime, Self, IncomingHeroSkill);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::RefreshSkill(Runtime, Self, IncomingHeroSkill);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::RefreshSkill(Runtime, Self, IncomingHeroSkill);
		}
		default:
		{
			return HeroActorLogic::RefreshSkill(Runtime, Self, IncomingHeroSkill);
		}
	}
}

void Behavior::HeroActorUseSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::UseSkill(Runtime, Self, IncomingHeroSkill);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::UseSkill(Runtime, Self, IncomingHeroSkill);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::UseSkill(Runtime, Self, IncomingHeroSkill);
		}
		default:
		{
			return HeroActorLogic::UseSkill(Runtime, Self, IncomingHeroSkill);
		}
	}
}

void Behavior::ItemCellSetItem(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AppraisalPreview:
		{
			return AppraisalPreviewLogic::ShowItem(Runtime, Self, Equipment);
		}
		case Kind::ItemSummary:
		{
			return ItemSummaryLogic::SetItem(Runtime, Self, Equipment);
		}
		case Kind::TradePreview:
		{
			return TradePreviewLogic::ShowItem(Runtime, Self, Equipment);
		}
		case Kind::UpgradePreview:
		{
			return UpgradePreviewLogic::ShowItem(Runtime, Self, Equipment);
		}
		default:
		{
			return ItemCellLogic::SetItem(Runtime, Self, Equipment);
		}
	}
}

void Behavior::LabelDraw(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::FloatingLabel:
		{
			return FloatingLabelLogic::Draw(Runtime, Self, Context);
		}
		default:
		{
			return LabelLogic::Draw(Runtime, Self, Context);
		}
	}
}

void Behavior::PanelOnActivate(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleDialogue:
		{
			return BattleDialogueLogic::OnActivate(Runtime, Self);
		}
		case Kind::QuestDialogue:
		{
			return QuestDialogueLogic::OnActivate(Runtime, Self);
		}
		default:
		{
			return PanelLogic::OnActivate(Runtime, Self);
		}
	}
}

void Behavior::PanelOnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AppraisalShop:
		{
			return AppraisalShopLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::AudioPanel:
		{
			return AudioPanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::EquipmentShop:
		{
			return EquipmentShopLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::EquipmentSlots:
		{
			return EquipmentSlotsLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::GambleShop:
		{
			return GambleShopLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::HeroSelect:
		{
			return HeroSelectLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::RetreatPanel:
		{
			return RetreatPanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::SkillsPanel:
		{
			return SkillsPanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::StatisticsPanel:
		{
			return StatisticsPanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::SystemMenu:
		{
			return SystemMenuLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		case Kind::UpgradeShop:
		{
			return UpgradeShopLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
		default:
		{
			return PanelLogic::OnChoice(Runtime, Self, SourceMenu, SelectedLabel);
		}
	}
}

void Behavior::PanelOnSelection(Engine& Runtime, GameValue Self, GameValue IncomingChoiceList, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EquipmentSlots:
		{
			return EquipmentSlotsLogic::OnSelection(Runtime, Self, IncomingChoiceList, Index);
		}
		case Kind::StagePreview:
		{
			return StagePreviewLogic::OnSelection(Runtime, Self, IncomingChoiceList, Index);
		}
		default:
		{
			return PanelLogic::OnSelection(Runtime, Self, IncomingChoiceList, Index);
		}
	}
}

void Behavior::PanelStartClosing(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::RetreatPanel:
		{
			return RetreatPanelLogic::SetPhase(Runtime, Self);
		}
		case Kind::StageResults:
		{
			return StageResultsLogic::SetPhase(Runtime, Self);
		}
		default:
		{
			return PanelLogic::SetPhase(Runtime, Self);
		}
	}
}

void Behavior::PictureDraw(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MenuIcon:
		{
			return MenuIconLogic::Draw(Runtime, Self, Context);
		}
		default:
		{
			return PictureLogic::Draw(Runtime, Self, Context);
		}
	}
}

void Behavior::QuestDialogueApplyQuestReward(Engine& Runtime, GameValue Self, GameValue Quest)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleDialogue:
		{
			return BattleDialogueLogic::ApplyQuestReward(Runtime, Self, Quest);
		}
		default:
		{
			return QuestDialogueLogic::ApplyQuestReward(Runtime, Self, Quest);
		}
	}
}

void Behavior::QuestDialogueLoadDialogue(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleDialogue:
		{
			return BattleDialogueLogic::LoadDialogue(Runtime, Self, Index);
		}
		default:
		{
			return QuestDialogueLogic::LoadDialogue(Runtime, Self, Index);
		}
	}
}

void Behavior::QuestDialogueOnDialogueFinished(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleDialogue:
		{
			return BattleDialogueLogic::AdvanceDialogue(Runtime, Self);
		}
		default:
		{
			return QuestDialogueLogic::OnDialogueFinished(Runtime, Self);
		}
	}
}

bool Behavior::SceneHandleInput(Engine& Runtime, GameValue Scene, GameValue EventType, GameValue ButtonMask)
{
	switch (Runtime.ObjectKind(Scene))
	{
		case Kind::ChapterScene:
		{
			return ChapterSceneLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
		}
		case Kind::Prologue:
		{
			return PrologueLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
		}
		default:
		{
			return SceneLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
		}
	}
}

void Behavior::SceneOnEnter(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleScene:
		{
			return BattleSceneLogic::EnterBattle(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return ChapterSceneLogic::OnEnter(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return HeroSceneLogic::OnEnter(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return PrologueLogic::StartStory(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::ShowTitle(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return TownSceneLogic::EnterTown(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return WorldSceneLogic::OnEnter(Runtime, Self);
		}
		default:
		{
			return SceneLogic::OnEnter(Runtime, Self);
		}
	}
}

void Behavior::SceneOnFadeComplete(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleScene:
		{
			return BattleSceneLogic::OnFadeComplete(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return HeroSceneLogic::OnFadeComplete(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return TownSceneLogic::OnFadeComplete(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return WorldSceneLogic::OnFadeComplete(Runtime, Self);
		}
		default:
		{
			return SceneLogic::OnFadeComplete(Runtime, Self);
		}
	}
}

void Behavior::SceneOnLeave(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleScene:
		{
			return BattleSceneLogic::LeaveBattle(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return GameSceneLogic::OnLeave(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return GameSceneLogic::OnLeave(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return GameSceneLogic::OnLeave(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return GameSceneLogic::OnLeave(Runtime, Self);
		}
		case Kind::GameScene:
		{
			return GameSceneLogic::OnLeave(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return PrologueLogic::OnLeave(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return TownSceneLogic::LeaveTown(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return WorldSceneLogic::OnLeave(Runtime, Self);
		}
		default:
		{
			return SceneLogic::OnLeave(Runtime, Self);
		}
	}
}

void Behavior::SceneOnResume(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleScene:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		case Kind::GameScene:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return GameSceneLogic::OnResume(Runtime, Self);
		}
		default:
		{
			return SceneLogic::OnResume(Runtime, Self);
		}
	}
}

void Behavior::SceneOnSuspend(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleScene:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		case Kind::GameScene:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return GameSceneLogic::OnSuspend(Runtime, Self);
		}
		default:
		{
			return SceneLogic::OnSuspend(Runtime, Self);
		}
	}
}

void Behavior::ScreenFadeDrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TileInset)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::SceneTransition:
		{
			return SceneTransitionLogic::DrawContent(Runtime, Self, Context, X, Y, TileInset);
		}
		default:
		{
			return ScreenFadeLogic::DrawContent(Runtime, Self, Context, X, Y, TileInset);
		}
	}
}

void Behavior::ScreenFadeFinishFade(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::SceneTransition:
		{
			return SceneTransitionLogic::FinishFade(Runtime, Self);
		}
		default:
		{
			return ScreenFadeLogic::FinishFade(Runtime, Self);
		}
	}
}

void Behavior::ShopPanelPositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EquipmentShop:
		{
			return EquipmentShopLogic::PositionStockCursor(Runtime, Self, StockIndex);
		}
		case Kind::GambleShop:
		{
			return GambleShopLogic::PositionStockCursor(Runtime, Self, StockIndex);
		}
		case Kind::Warehouse:
		{
			return WarehouseLogic::PositionStockCursor(Runtime, Self, StockIndex);
		}
		default:
		{
			return ShopPanelLogic::PositionStockCursor(Runtime, Self, StockIndex);
		}
	}
}

void Behavior::ShopPanelSelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AppraisalShop:
		{
			return AppraisalShopLogic::SelectCell(Runtime, Self, CellIndex);
		}
		case Kind::EquipmentShop:
		{
			return EquipmentShopLogic::SelectCell(Runtime, Self, CellIndex);
		}
		case Kind::GambleShop:
		{
			return GambleShopLogic::SelectCell(Runtime, Self, CellIndex);
		}
		case Kind::UpgradeShop:
		{
			return UpgradeShopLogic::SelectCell(Runtime, Self, CellIndex);
		}
		default:
		{
			return ShopPanelLogic::SelectCell(Runtime, Self, CellIndex);
		}
	}
}

void Behavior::SkillLabelSetSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::SkillCostLabel:
		{
			return SkillCostLabelLogic::SetSkill(Runtime, Self, HeroSkill);
		}
		default:
		{
			return SkillLabelLogic::SetSkill(Runtime, Self, HeroSkill);
		}
	}
}

void Behavior::TileViewportSetTileMap(Engine& Runtime, GameValue Self, GameValue TileMap)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DungeonTiles:
		{
			return DungeonTilesLogic::SetMap(Runtime, Self, TileMap);
		}
		default:
		{
			return TileViewportLogic::SetTileMap(Runtime, Self, TileMap);
		}
	}
}

GameValue Behavior::WidgetBottomEdge(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::LayerViewport:
		{
			return LayerViewportLogic::BottomEdge(Runtime, Self);
		}
		case Kind::BattleBackground:
		{
			return LayerViewportLogic::BottomEdge(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::BottomEdge(Runtime, Self);
		}
	}
}

void Behavior::WidgetDraw(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AnimatedSprite:
		{
			return AnimatedSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownParticle:
		{
			return AnimatedSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroAura:
		{
			return AnimatedSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::CoinSprite:
		{
			return AnimatedSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossSprite:
		{
			return AnimatedSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AppraisalPreview:
		{
			return AppraisalPreviewLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AttributeWidget:
		{
			return AttributeWidgetLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BagTab:
		{
			return BagTabLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BattleHotbar:
		{
			return BattleHotbarLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::LevelUpEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ActorEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BattleSprite:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AttackEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FireBurst:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ImpactTrail:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FireTrail:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FireWave:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BladeWave:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SlashEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::IceProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FireSpell:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::MeteorSpell:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossFlame:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::IceBurst:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::IceShard:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FireBlast:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SmokeCloud:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossBolt:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossFlameTrail:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::MonsterSpawn:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossDeath:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BlastProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossOrb:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ChainedOrb:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FlameSprite:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::OrbProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossSpark:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossStrike:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ShadowProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyProjectile:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemySpawn:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AreaAttack:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroGlow:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ArrowAttack:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BladeAttack:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FireAttack:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::RockEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HitEffect:
		{
			return BattleSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossShot:
		{
			return BossShotLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BossVolley:
		{
			return BossVolleyLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Combatant:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyActor:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern21:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern9:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern23:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern3:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern15:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern20:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern19:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern12:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern6:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern22:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern18:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyPattern0:
		{
			return CombatantLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ComboDisplay:
		{
			return ComboDisplayLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::CursorFlash:
		{
			return CursorFlashLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::DirectionPrompt:
		{
			return DirectionPromptLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnemyArrow:
		{
			return EnemyArrowLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EquipmentSlot:
		{
			return EquipmentSlotLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EquippedCell:
		{
			return EquippedCellLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ExitGate:
		{
			return ExitGateLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ExperienceBar:
		{
			return ExperienceBarLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FloatingLabel:
		{
			return FloatingLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FramedItemCell:
		{
			return FramedItemCellLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GaugeFill:
		{
			return GaugeSegmentLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GaugeLeft:
		{
			return GaugeSegmentLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GaugeRight:
		{
			return GaugeSegmentLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GaugeSegment:
		{
			return GaugeSegmentLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AnimatedGauge:
		{
			return GaugeSegmentLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GoldDisplay:
		{
			return GoldDisplayLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GroundLabel:
		{
			return GroundLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HealthBar:
		{
			return HealthBarLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroMarker:
		{
			return HeroMarkerLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ItemCell:
		{
			return ItemCellLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ItemIcon:
		{
			return ItemIconLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ItemPreviewCell:
		{
			return ItemPreviewCellLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ItemSummary:
		{
			return ItemSummaryLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Label:
		{
			return LabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::LayerViewport:
		{
			return LayerViewportLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BattleBackground:
		{
			return LayerViewportLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::LevelIndicator:
		{
			return LevelIndicatorLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::LootMessage:
		{
			return LootMessageLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::MapBanner:
		{
			return MapBannerLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::MenuIcon:
		{
			return MenuIconLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Notification:
		{
			return NotificationLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::PanelBorder:
		{
			return PanelBorderLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Paragraph:
		{
			return ParagraphLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroStatsText:
		{
			return ParagraphLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::PauseDialog:
		{
			return PauseDialogLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Picture:
		{
			return PictureLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BattleDialogue:
		{
			return QuestDialogueLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::QuestDialogue:
		{
			return QuestDialogueLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Scene:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BattleScene:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroScene:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ChapterScene:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SoundPrompt:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownScene:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::WorldScene:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GameScene:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Prologue:
		{
			return SceneLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SceneTransition:
		{
			return SceneTransitionLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ScreenEffect:
		{
			return ScreenEffectLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ScreenFade:
		{
			return ScreenFadeLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SelectionBorder:
		{
			return SelectionBorderLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillCostLabel:
		{
			return SkillCostLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillLabel:
		{
			return SkillLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillLevelLabel:
		{
			return SkillLevelLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SmokeEffect:
		{
			return SmokeEffectLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StageName:
		{
			return StageNameLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StatComparison:
		{
			return StatComparisonLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StatLine:
		{
			return StatLineLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroStatLine:
		{
			return StatLineLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StatWidget:
		{
			return StatWidgetLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SummonSprite:
		{
			return SummonSpriteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TargetMarker:
		{
			return TargetMarkerLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TitleArrow:
		{
			return TitleArrowLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TitleBanner:
		{
			return TitleBannerLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownCloud:
		{
			return TownCloudLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownLabel:
		{
			return TownLabelLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownMap:
		{
			return TownMapLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TradePreview:
		{
			return TradePreviewLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Tutorial:
		{
			return TutorialLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::UpgradePreview:
		{
			return UpgradePreviewLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BackgroundStrip:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::WidgetGroup:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ChoiceList:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TileViewport:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ShopPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownDialogue:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Warehouse:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownChoices:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EquipmentShop:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::UpgradeShop:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AppraisalShop:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::PotionShop:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GambleShop:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownView:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownController:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TitleMenu:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StageChoices:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StagePreview:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FloorPicker:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::WorldMap:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::WorldOverlay:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroSelect:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroPortrait:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillGauge:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroRecordPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::UpgradeStats:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AttributeBar:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroLevelBar:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::LootLayer:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::PotionButton:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BattleHud:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::DungeonMap:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::RetreatPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StageResults:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Dungeon:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::DefeatCountdown:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Combat:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Battlefield:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FloorCombat:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::DungeonTiles:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HelpPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillActions:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::CreditsPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroStatus:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::PanelChoices:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EquipmentChange:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SystemMenu:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EquipmentSlots:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SlidingPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ChapterDialogue:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GameMenu:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BackPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Panel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ItemActions:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StatisticsPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::RankHistory:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ChoiceMenu:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ReturnToTitle:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Backpack:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillsPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AudioPanel:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ItemDetails:
		{
			return WidgetGroupLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::WorldRoute:
		{
			return WorldRouteLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
		default:
		{
			return WidgetLogic::Draw(Runtime, Self, IncomingDrawingContext);
		}
	}
}

GameValue Behavior::WidgetGroupAddChild(Engine& Runtime, GameValue Self, GameValue Widget)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleScene:
		{
			return BattleSceneLogic::AddChild(Runtime, Self, Widget);
		}
		case Kind::Battlefield:
		{
			return BattlefieldLogic::AddChild(Runtime, Self, Widget);
		}
		default:
		{
			return WidgetGroupLogic::AddChild(Runtime, Self, Widget);
		}
	}
}

void Behavior::WidgetGroupChildAdded(Engine& Runtime, GameValue Self, GameValue IncomingWidget)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Battlefield:
		{
			return BattlefieldLogic::ChildAdded(Runtime, Self, IncomingWidget);
		}
		default:
		{
			return WidgetGroupLogic::ChildAdded(Runtime, Self, IncomingWidget);
		}
	}
}

void Behavior::WidgetGroupChildRemoved(Engine& Runtime, GameValue Self, GameValue IncomingWidget)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Battlefield:
		{
			return BattlefieldLogic::ChildRemoved(Runtime, Self, IncomingWidget);
		}
		default:
		{
			return WidgetGroupLogic::ChildRemoved(Runtime, Self, IncomingWidget);
		}
	}
}

void Behavior::WidgetGroupDrawChildren(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BackgroundStrip:
		{
			return BackgroundStripLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::HeroPortrait:
		{
			return HeroPortraitLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::TownDialogue:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::TownPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::PotionShop:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::StagePreview:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::FloorPicker:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::HeroSelect:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::DungeonMap:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::RetreatPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::StageResults:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::BattleDialogue:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::HelpPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::CreditsPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::HeroStatus:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::EquipmentChange:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::SystemMenu:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::QuestDialogue:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::EquipmentSlots:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::SlidingPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::ChapterDialogue:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::GameMenu:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::BackPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::Panel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::StatisticsPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::RankHistory:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::ReturnToTitle:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::Backpack:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::SkillsPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::AudioPanel:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::ItemDetails:
		{
			return PanelLogic::DrawChildren(Runtime, Self, Context);
		}
		case Kind::ShopPanel:
		{
			return ShopPanelLogic::DrawFooter(Runtime, Self, Context);
		}
		case Kind::Warehouse:
		{
			return ShopPanelLogic::DrawFooter(Runtime, Self, Context);
		}
		case Kind::EquipmentShop:
		{
			return ShopPanelLogic::DrawFooter(Runtime, Self, Context);
		}
		case Kind::UpgradeShop:
		{
			return ShopPanelLogic::DrawFooter(Runtime, Self, Context);
		}
		case Kind::AppraisalShop:
		{
			return ShopPanelLogic::DrawFooter(Runtime, Self, Context);
		}
		case Kind::GambleShop:
		{
			return ShopPanelLogic::DrawFooter(Runtime, Self, Context);
		}
		default:
		{
			return WidgetGroupLogic::DrawChildren(Runtime, Self, Context);
		}
	}
}

void Behavior::WidgetGroupDrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AttributeBar:
		{
			return AttributeBarLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BackgroundStrip:
		{
			return BackgroundStripLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BattleHotbar:
		{
			return BattleHotbarLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ChapterScene:
		{
			return ChapterSceneLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownChoices:
		{
			return ChoiceMenuLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillActions:
		{
			return ChoiceMenuLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ItemActions:
		{
			return ChoiceMenuLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ChoiceMenu:
		{
			return ChoiceMenuLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Tutorial:
		{
			return CombatLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Dungeon:
		{
			return CombatLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Combat:
		{
			return CombatLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::FloorCombat:
		{
			return CombatLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::DefeatCountdown:
		{
			return DefeatCountdownLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::DungeonTiles:
		{
			return DungeonTilesLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EquipmentSlots:
		{
			return EquipmentSlotsLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroLevelBar:
		{
			return HeroLevelBarLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroRecordPanel:
		{
			return HeroRecordPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::LootLayer:
		{
			return LootLayerLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::PanelChoices:
		{
			return PanelChoicesLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::PotionButton:
		{
			return PotionButtonLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Prologue:
		{
			return PrologueLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ShopPanel:
		{
			return ShopPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Warehouse:
		{
			return ShopPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EquipmentShop:
		{
			return ShopPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::UpgradeShop:
		{
			return ShopPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::AppraisalShop:
		{
			return ShopPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::GambleShop:
		{
			return ShopPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillGauge:
		{
			return SkillGaugeLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::DungeonMap:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::RetreatPanel:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::HeroStatus:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::EquipmentChange:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SystemMenu:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SlidingPanel:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::BackPanel:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StatisticsPanel:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::RankHistory:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::Backpack:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SkillsPanel:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::ItemDetails:
		{
			return SlidingPanelLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::StageChoices:
		{
			return StageChoicesLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TileViewport:
		{
			return TileViewportLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TitleMenu:
		{
			return TitleMenuLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::TownView:
		{
			return TownViewLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::UpgradeStats:
		{
			return UpgradeStatsLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		case Kind::WorldMap:
		{
			return WorldMapLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
		default:
		{
			return WidgetGroupLogic::DrawContent(Runtime, Self, IncomingDrawingContext);
		}
	}
}

void Behavior::WidgetGroupOnTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleDialogue:
		{
			return BattleDialogueLogic::OnTick(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return ChapterSceneLogic::OnTick(Runtime, Self);
		}
		case Kind::Dungeon:
		{
			return CombatLogic::Tick(Runtime, Self);
		}
		case Kind::Combat:
		{
			return CombatLogic::Tick(Runtime, Self);
		}
		case Kind::FloorCombat:
		{
			return CombatLogic::Tick(Runtime, Self);
		}
		case Kind::ComboDisplay:
		{
			return ComboDisplayLogic::OnTick(Runtime, Self);
		}
		case Kind::FloorPicker:
		{
			return FloorPickerLogic::OnTick(Runtime, Self);
		}
		case Kind::HeroPortrait:
		{
			return HeroPortraitLogic::OnTick(Runtime, Self);
		}
		case Kind::LootLayer:
		{
			return LootLayerLogic::OnTick(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return PrologueLogic::OnTick(Runtime, Self);
		}
		case Kind::QuestDialogue:
		{
			return QuestDialogueLogic::OnTick(Runtime, Self);
		}
		case Kind::ShopPanel:
		{
			return ShopPanelLogic::Tick(Runtime, Self);
		}
		case Kind::Warehouse:
		{
			return ShopPanelLogic::Tick(Runtime, Self);
		}
		case Kind::EquipmentShop:
		{
			return ShopPanelLogic::Tick(Runtime, Self);
		}
		case Kind::UpgradeShop:
		{
			return ShopPanelLogic::Tick(Runtime, Self);
		}
		case Kind::AppraisalShop:
		{
			return ShopPanelLogic::Tick(Runtime, Self);
		}
		case Kind::GambleShop:
		{
			return ShopPanelLogic::Tick(Runtime, Self);
		}
		case Kind::DungeonMap:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::RetreatPanel:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::HeroStatus:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::EquipmentChange:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::SystemMenu:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::EquipmentSlots:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::SlidingPanel:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::BackPanel:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::StatisticsPanel:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::RankHistory:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::Backpack:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::SkillsPanel:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::ItemDetails:
		{
			return SlidingPanelLogic::OnTick(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::OnTick(Runtime, Self);
		}
		case Kind::StagePreview:
		{
			return StagePreviewLogic::OnTick(Runtime, Self);
		}
		case Kind::StageResults:
		{
			return StageResultsLogic::ShowResults(Runtime, Self);
		}
		case Kind::TitleMenu:
		{
			return TitleMenuLogic::OnTick(Runtime, Self);
		}
		case Kind::TownDialogue:
		{
			return TownDialogueLogic::Tick(Runtime, Self);
		}
		case Kind::Tutorial:
		{
			return TutorialLogic::Tick(Runtime, Self);
		}
		default:
		{
			return WidgetGroupLogic::OnTick(Runtime, Self);
		}
	}
}

bool Behavior::WidgetHandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AppraisalShop:
		{
			return AppraisalShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::AudioPanel:
		{
			return AudioPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Backpack:
		{
			return BackpackLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ChapterDialogue:
		{
			return ChapterDialogueLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ChapterScene:
		{
			return ChapterSceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ChoiceList:
		{
			return ChoiceListLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::PanelChoices:
		{
			return ChoiceListLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::SkillActions:
		{
			return ChoiceMenuLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ItemActions:
		{
			return ChoiceMenuLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ChoiceMenu:
		{
			return ChoiceMenuLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Combat:
		{
			return CombatLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::FloorCombat:
		{
			return CombatLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::CreditsPanel:
		{
			return CreditsPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Dungeon:
		{
			return DungeonLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::DungeonMap:
		{
			return DungeonMapLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::EquipmentChange:
		{
			return EquipmentChangeLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::EquipmentShop:
		{
			return EquipmentShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::EquipmentSlots:
		{
			return EquipmentSlotsLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::FloorPicker:
		{
			return FloorPickerLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::GambleShop:
		{
			return GambleShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::GameMenu:
		{
			return GameMenuLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::HelpPanel:
		{
			return HelpPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::HeroSelect:
		{
			return HeroSelectLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::HeroStatus:
		{
			return HeroStatusLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Notification:
		{
			return NotificationLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::PauseDialog:
		{
			return PauseDialogLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::PotionShop:
		{
			return PotionShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Prologue:
		{
			return PrologueLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::BattleDialogue:
		{
			return QuestDialogueLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::QuestDialogue:
		{
			return QuestDialogueLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::RankHistory:
		{
			return RankHistoryLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ReturnToTitle:
		{
			return ReturnToTitleLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Scene:
		{
			return SceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::BattleScene:
		{
			return SceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::HeroScene:
		{
			return SceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TownScene:
		{
			return SceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::WorldScene:
		{
			return SceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::GameScene:
		{
			return SceneLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ScreenFade:
		{
			return ScreenFadeLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::SceneTransition:
		{
			return ScreenFadeLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ShopPanel:
		{
			return ShopPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::SkillsPanel:
		{
			return SkillsPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::RetreatPanel:
		{
			return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::SystemMenu:
		{
			return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::SlidingPanel:
		{
			return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::BackPanel:
		{
			return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::StatisticsPanel:
		{
			return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ItemDetails:
		{
			return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::StageChoices:
		{
			return StageChoicesLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::StageResults:
		{
			return StageResultsLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TitleMenu:
		{
			return TitleMenuLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TownChoices:
		{
			return TownChoicesLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TownMap:
		{
			return TownMapLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Tutorial:
		{
			return TutorialLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::UpgradeShop:
		{
			return UpgradeShopLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Warehouse:
		{
			return WarehouseLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::BackgroundStrip:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::WidgetGroup:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TileViewport:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::LayerViewport:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TownDialogue:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TownPanel:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TownView:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::TownController:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::StagePreview:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::WorldOverlay:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::HeroPortrait:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::SkillGauge:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::HeroRecordPanel:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::UpgradeStats:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::AttributeBar:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::HeroLevelBar:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::LootLayer:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ExitGate:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::PotionButton:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::BattleHotbar:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::BattleHud:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::ComboDisplay:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::BattleBackground:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::DefeatCountdown:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Battlefield:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::DungeonTiles:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::Panel:
		{
			return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		case Kind::WorldMap:
		{
			return WorldMapLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
		default:
		{
			return WidgetLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
		}
	}
}

bool Behavior::WidgetIsDrawEnabled(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleHotbar:
		{
			return BattleHotbarLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::Combatant:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::LevelUpEffect:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BattleSprite:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::AttackEffect:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::SmokeEffect:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::FireBurst:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::FireTrail:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::FireWave:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BladeWave:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::IceProjectile:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::FireSpell:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::MeteorSpell:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossFlame:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::IceBurst:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::IceShard:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::FireBlast:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::SmokeCloud:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossBolt:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossVolley:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossFlameTrail:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::MonsterSpawn:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossDeath:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BlastProjectile:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossOrb:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::ChainedOrb:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::OrbProjectile:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossSpark:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossStrike:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::ShadowProjectile:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyProjectile:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemySpawn:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BossShot:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyArrow:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::AreaAttack:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::HeroGlow:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::ArrowAttack:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::BladeAttack:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::FireAttack:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::RockEffect:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::HitEffect:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return BattleSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::FlameSprite:
		{
			return FlameSpriteLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::ImpactTrail:
		{
			return SlashEffectLogic::IsDrawEnabled(Runtime, Self);
		}
		case Kind::SlashEffect:
		{
			return SlashEffectLogic::IsDrawEnabled(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::IsDrawEnabled(Runtime, Self);
		}
	}
}

bool Behavior::WidgetIsEnabled(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HeroStatLine:
		{
			return HeroStatLineLogic::IsEnabled(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::IsEnabled(Runtime, Self);
		}
	}
}

bool Behavior::WidgetIsVisible(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::FlameSprite:
		{
			return FlameSpriteLogic::IsVisible(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::IsVisible(Runtime, Self);
		}
	}
}

void Behavior::WidgetOnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AnimatedSprite:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::TownParticle:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::HeroAura:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::Combatant:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyActor:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::CoinSprite:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::LevelUpEffect:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::DirectionPrompt:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ActorEffect:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BattleSprite:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::AttackEffect:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::SmokeEffect:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FireBurst:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ImpactTrail:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FireTrail:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FireWave:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BladeWave:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::SlashEffect:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::IceProjectile:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FireSpell:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::MeteorSpell:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossFlame:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::IceBurst:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::IceShard:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FireBlast:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::SmokeCloud:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossBolt:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::SummonSprite:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossVolley:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossFlameTrail:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::MonsterSpawn:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossSprite:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossDeath:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BlastProjectile:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossOrb:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ChainedOrb:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FlameSprite:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::OrbProjectile:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossSpark:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossStrike:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ShadowProjectile:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyProjectile:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemySpawn:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BossShot:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyArrow:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::AreaAttack:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::HeroGlow:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ArrowAttack:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BladeAttack:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FireAttack:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::RockEffect:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::HitEffect:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern21:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern9:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern23:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern3:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern15:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern20:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern19:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern12:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern6:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern22:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern18:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnemyPattern0:
		{
			return AnimatedSpriteLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::AppraisalShop:
		{
			return AppraisalShopLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::AudioPanel:
		{
			return AudioPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BackPanel:
		{
			return BackPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::Backpack:
		{
			return BackpackLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BattleHud:
		{
			return BattleHudLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ChapterDialogue:
		{
			return ChapterDialogueLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::Tutorial:
		{
			return CombatLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::Dungeon:
		{
			return CombatLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::Combat:
		{
			return CombatLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FloorCombat:
		{
			return CombatLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::CreditsPanel:
		{
			return CreditsPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::DungeonMap:
		{
			return DungeonMapLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EquipmentChange:
		{
			return EquipmentChangeLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EquipmentShop:
		{
			return EquipmentShopLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EquipmentSlots:
		{
			return EquipmentSlotsLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::FloorPicker:
		{
			return FloorPickerLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::GambleShop:
		{
			return GambleShopLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::GameMenu:
		{
			return GameMenuLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::HelpPanel:
		{
			return HelpPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::EnergyHero:
		{
			return HeroActorLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ManaHero:
		{
			return HeroActorLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::HeroSelect:
		{
			return HeroSelectLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::HeroStatus:
		{
			return HeroStatusLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ItemDetails:
		{
			return ItemDetailsLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::LayerViewport:
		{
			return LayerViewportLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::BattleBackground:
		{
			return LayerViewportLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::LootLayer:
		{
			return LootLayerLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::PotionShop:
		{
			return PotionShopLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::RankHistory:
		{
			return RankHistoryLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::RetreatPanel:
		{
			return RetreatPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ReturnToTitle:
		{
			return ReturnToTitleLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::ShopPanel:
		{
			return ShopPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::SkillsPanel:
		{
			return SkillsPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::StagePreview:
		{
			return StagePreviewLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::StageResults:
		{
			return StageResultsLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::StatisticsPanel:
		{
			return StatisticsPanelLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::SystemMenu:
		{
			return SystemMenuLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::TileViewport:
		{
			return TileViewportLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::DungeonTiles:
		{
			return TileViewportLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::TitleMenu:
		{
			return TitleMenuLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::TownController:
		{
			return TownControllerLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::TownDialogue:
		{
			return TownDialogueLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::UpgradeShop:
		{
			return UpgradeShopLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::Warehouse:
		{
			return WarehouseLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		case Kind::WorldOverlay:
		{
			return WorldOverlayLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
		default:
		{
			return WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
		}
	}
}

void Behavior::WidgetOnDetach(Engine& Runtime, GameValue Self, GameValue IncomingWidgetGroup)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleDialogue:
		{
			return BattleDialogueLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::ChapterDialogue:
		{
			return ChapterDialogueLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::Tutorial:
		{
			return CombatLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::Combat:
		{
			return CombatLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::FloorCombat:
		{
			return CombatLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::Dungeon:
		{
			return DungeonLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::GameMenu:
		{
			return GameMenuLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::LayerViewport:
		{
			return LayerViewportLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::BattleBackground:
		{
			return LayerViewportLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::StageResults:
		{
			return StageResultsLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::TileViewport:
		{
			return TileViewportLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::DungeonTiles:
		{
			return TileViewportLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::TitleMenu:
		{
			return TitleMenuLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::TownController:
		{
			return TownControllerLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::TownView:
		{
			return TownViewLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::WorldMap:
		{
			return WorldMapLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		case Kind::WorldOverlay:
		{
			return WorldOverlayLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
		default:
		{
			return WidgetLogic::OnDetach(Runtime, Self, IncomingWidgetGroup);
		}
	}
}

void Behavior::WidgetOnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Combatant:
		{
			return CombatantLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::HeroActor:
		{
			return CombatantLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnergyHero:
		{
			return CombatantLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::ManaHero:
		{
			return CombatantLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern21:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern9:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern23:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern3:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern15:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern20:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern19:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern12:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern6:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern22:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern18:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::EnemyPattern0:
		{
			return EnemyActorLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::RageHero:
		{
			return RageHeroLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::TownMap:
		{
			return TownMapLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		case Kind::WorldRoute:
		{
			return WorldRouteLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
		default:
		{
			return WidgetLogic::OnMove(Runtime, Self, DeltaX, DeltaY);
		}
	}
}

GameValue Behavior::WidgetParentScene(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Scene:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::BattleScene:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::GameScene:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return SceneLogic::ParentScene(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::ParentScene(Runtime, Self);
		}
	}
}

GameValue Behavior::WidgetRightEdge(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::LayerViewport:
		{
			return LayerViewportLogic::RightEdge(Runtime, Self);
		}
		case Kind::BattleBackground:
		{
			return LayerViewportLogic::RightEdge(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::RightEdge(Runtime, Self);
		}
	}
}

GameValue Behavior::WidgetScreenX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Scene:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::BattleScene:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::GameScene:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return SceneLogic::ScreenX(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::ScreenX(Runtime, Self);
		}
	}
}

GameValue Behavior::WidgetScreenY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BattleHotbar:
		{
			return BattleHotbarLogic::ScreenY(Runtime, Self);
		}
		case Kind::Scene:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::BattleScene:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::GameScene:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return SceneLogic::ScreenY(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::ScreenY(Runtime, Self);
		}
	}
}

void Behavior::WidgetSetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Combatant:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyActor:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::HeroActor:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnergyHero:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::RageHero:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::ManaHero:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern21:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern9:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern23:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern3:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern15:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern20:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern19:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern12:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern6:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern22:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern18:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::EnemyPattern0:
		{
			return CombatantLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::LootLayer:
		{
			return LootLayerLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::TownMap:
		{
			return TownMapLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::WorldRoute:
		{
			return WorldRouteLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		default:
		{
			return WidgetLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
	}
}

void Behavior::WidgetSetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::PanelChoices:
		{
			return PanelChoicesLogic::SetEnabled(Runtime, Self, Enabled);
		}
		default:
		{
			return WidgetLogic::SetEnabled(Runtime, Self, Enabled);
		}
	}
}

void Behavior::WidgetTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::GaugeFill:
		{
			return AnimatedGaugeLogic::Tick(Runtime, Self);
		}
		case Kind::AnimatedGauge:
		{
			return AnimatedGaugeLogic::Tick(Runtime, Self);
		}
		case Kind::AnimatedSprite:
		{
			return AnimatedSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::SummonSprite:
		{
			return AnimatedSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BossSprite:
		{
			return AnimatedSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::ArrowAttack:
		{
			return ArrowAttackLogic::Tick(Runtime, Self);
		}
		case Kind::Combatant:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BattleSprite:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::AttackEffect:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::FireBurst:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::FireTrail:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::FireSpell:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BossFlame:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::IceBurst:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::IceShard:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::FireBlast:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BossFlameTrail:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::MonsterSpawn:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BossDeath:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BlastProjectile:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::FlameSprite:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BossStrike:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::ShadowProjectile:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyProjectile:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemySpawn:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BossShot:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::AreaAttack:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::FireAttack:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::HitEffect:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern21:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern9:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern23:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern3:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern15:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern20:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern19:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern12:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern6:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern22:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern18:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyPattern0:
		{
			return BattleSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::BladeAttack:
		{
			return BladeAttackLogic::Tick(Runtime, Self);
		}
		case Kind::BladeWave:
		{
			return BladeWaveLogic::Tick(Runtime, Self);
		}
		case Kind::BossBolt:
		{
			return BossBoltLogic::Tick(Runtime, Self);
		}
		case Kind::BossOrb:
		{
			return BossOrbLogic::Tick(Runtime, Self);
		}
		case Kind::BossSpark:
		{
			return BossSparkLogic::Tick(Runtime, Self);
		}
		case Kind::BossVolley:
		{
			return BossVolleyLogic::Tick(Runtime, Self);
		}
		case Kind::CoinSprite:
		{
			return CoinSpriteLogic::Tick(Runtime, Self);
		}
		case Kind::CursorFlash:
		{
			return CursorFlashLogic::Tick(Runtime, Self);
		}
		case Kind::DefeatCountdown:
		{
			return DefeatCountdownLogic::Tick(Runtime, Self);
		}
		case Kind::DirectionPrompt:
		{
			return DirectionPromptLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyArrow:
		{
			return EnemyArrowLogic::Tick(Runtime, Self);
		}
		case Kind::EnergyHero:
		{
			return EnergyHeroLogic::Tick(Runtime, Self);
		}
		case Kind::ExitGate:
		{
			return ExitGateLogic::Tick(Runtime, Self);
		}
		case Kind::FireWave:
		{
			return FireWaveLogic::Tick(Runtime, Self);
		}
		case Kind::FloatingLabel:
		{
			return FloatingLabelLogic::Tick(Runtime, Self);
		}
		case Kind::FloorCombat:
		{
			return FloorCombatLogic::Tick(Runtime, Self);
		}
		case Kind::GameMenu:
		{
			return GameMenuLogic::Tick(Runtime, Self);
		}
		case Kind::GroundLabel:
		{
			return GroundLabelLogic::Tick(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Tick(Runtime, Self);
		}
		case Kind::RageHero:
		{
			return HeroActorLogic::Tick(Runtime, Self);
		}
		case Kind::HeroAura:
		{
			return HeroAuraLogic::Tick(Runtime, Self);
		}
		case Kind::HeroGlow:
		{
			return HeroGlowLogic::Tick(Runtime, Self);
		}
		case Kind::HeroMarker:
		{
			return HeroMarkerLogic::Tick(Runtime, Self);
		}
		case Kind::IceProjectile:
		{
			return IceProjectileLogic::Tick(Runtime, Self);
		}
		case Kind::ImpactTrail:
		{
			return ImpactTrailLogic::Tick(Runtime, Self);
		}
		case Kind::LevelUpEffect:
		{
			return LevelUpEffectLogic::Tick(Runtime, Self);
		}
		case Kind::ManaHero:
		{
			return ManaHeroLogic::Tick(Runtime, Self);
		}
		case Kind::MenuIcon:
		{
			return MenuIconLogic::Tick(Runtime, Self);
		}
		case Kind::MeteorSpell:
		{
			return MeteorSpellLogic::Tick(Runtime, Self);
		}
		case Kind::Notification:
		{
			return NotificationLogic::Tick(Runtime, Self);
		}
		case Kind::ChainedOrb:
		{
			return OrbProjectileLogic::Tick(Runtime, Self);
		}
		case Kind::OrbProjectile:
		{
			return OrbProjectileLogic::Tick(Runtime, Self);
		}
		case Kind::Paragraph:
		{
			return ParagraphLogic::Tick(Runtime, Self);
		}
		case Kind::HeroStatsText:
		{
			return ParagraphLogic::Tick(Runtime, Self);
		}
		case Kind::RockEffect:
		{
			return RockEffectLogic::Tick(Runtime, Self);
		}
		case Kind::Scene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::BattleScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::HeroScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::ChapterScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::TownScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::WorldScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::GameScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::Prologue:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::SceneTransition:
		{
			return SceneTransitionLogic::Tick(Runtime, Self);
		}
		case Kind::ScreenFade:
		{
			return ScreenFadeLogic::Tick(Runtime, Self);
		}
		case Kind::SlashEffect:
		{
			return SlashEffectLogic::Tick(Runtime, Self);
		}
		case Kind::SmokeCloud:
		{
			return SmokeCloudLogic::Tick(Runtime, Self);
		}
		case Kind::SmokeEffect:
		{
			return SmokeEffectLogic::Tick(Runtime, Self);
		}
		case Kind::StageName:
		{
			return StageNameLogic::Tick(Runtime, Self);
		}
		case Kind::TargetMarker:
		{
			return TargetMarkerLogic::Tick(Runtime, Self);
		}
		case Kind::TownCloud:
		{
			return TownCloudLogic::Tick(Runtime, Self);
		}
		case Kind::TownLabel:
		{
			return TownLabelLogic::Tick(Runtime, Self);
		}
		case Kind::TownParticle:
		{
			return TownParticleLogic::Tick(Runtime, Self);
		}
		case Kind::BackgroundStrip:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::WidgetGroup:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ChoiceList:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::TileViewport:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::LayerViewport:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ShopPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::TownDialogue:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::Warehouse:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::TownPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::TownChoices:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::EquipmentShop:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::UpgradeShop:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::AppraisalShop:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::PotionShop:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::GambleShop:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::TownView:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::TownController:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::TitleMenu:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::StageChoices:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::StagePreview:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::FloorPicker:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::WorldMap:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::WorldOverlay:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::HeroSelect:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::HeroPortrait:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::SkillGauge:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::HeroRecordPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::UpgradeStats:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::AttributeBar:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::HeroLevelBar:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::LootLayer:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::Tutorial:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::PotionButton:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::BattleHotbar:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::BattleHud:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::DungeonMap:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::RetreatPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ComboDisplay:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::StageResults:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::BattleDialogue:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::BattleBackground:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::Dungeon:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::Combat:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::Battlefield:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::DungeonTiles:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::HelpPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::SkillActions:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::CreditsPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::HeroStatus:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::PanelChoices:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::EquipmentChange:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::SystemMenu:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::QuestDialogue:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::EquipmentSlots:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::SlidingPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ChapterDialogue:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::BackPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::Panel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ItemActions:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::StatisticsPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::RankHistory:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ChoiceMenu:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ReturnToTitle:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::Backpack:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::SkillsPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::AudioPanel:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ItemDetails:
		{
			return WidgetGroupLogic::Tick(Runtime, Self);
		}
		default:
		{
			return WidgetLogic::Tick(Runtime, Self);
		}
	}
}
