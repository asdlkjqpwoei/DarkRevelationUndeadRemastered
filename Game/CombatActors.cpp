#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void ActorEffectLogic::AttachDefaultEffect(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDirectionalEffect(Runtime, Self, Combatant, Text, 0, 0);
}

void ActorEffectLogic::AttachDirectionalEffect(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text, GameValue ActionIndex, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::InitializeBattleSpriteState(
		Runtime, Self, BattleSpriteLogic::GetBattle(Runtime, Combatant), Text);
	Runtime.Field(Self, FieldId::ActorEffectSource) = Combatant;
	Behavior::AnimatedSpriteStartAction(Runtime, Self, ActionIndex);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
}

GameValue ActorEffectLogic::GetSource(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorEffectSource);
}

void ActorEffectLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void ActorEffectLogic::SpawnActorEffect(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue Text,
	GameValue OriginX,
	GameValue OriginY,
	GameValue Elevation,
	GameValue ActionIndex,
	GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::InitializeBattleSpriteState(
		Runtime, Self, BattleSpriteLogic::GetBattle(Runtime, Combatant), Text);
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	Runtime.Field(Self, FieldId::ActorEffectSource) = Combatant;
	BattleSpriteLogic::SetElevation(Runtime, Self, Elevation);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, ActionIndex);
	BattleSpriteLogic::FaceDirection(Runtime, Self, Facing);
}

void AttackEffectLogic::ClearActive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::AttackEffectActive) = 0;
}

void AttackEffectLogic::InitializeAttackEffectState(
	Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::AttachDefaultEffect(Runtime, Self, Combatant, Text);
	Runtime.Field(Self, FieldId::AttackEffectActive) = 1;
}

bool AttackEffectLogic::OnHit(Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void AttackEffectLogic::ResolveHits(Engine& Runtime, GameValue Self, GameValue IncomingHitTest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool AttackEffectLogic::ShouldStopAfterHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool AttackEffectLogic::TryHit(Engine& Runtime, GameValue Self, GameValue Hit, GameValue Target)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AttackEffectActive) == 0)
	{
		return false;
	}

	if (Behavior::CombatantCanBeHit(Runtime, Target) == 0)
	{
		return false;
	}

	if (HitTestLogic::IntersectsTarget(Runtime, Hit, Target) == 0)
	{
		return false;
	}

	const GameValue EvasionRoll = GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints);

	if (LongMath::Compare(EvasionRoll,
			Behavior::CombatantEvasionAgainstLevel(
				Runtime, Target, Behavior::CombatantGetLevel(Runtime, ActorEffectLogic::GetSource(Runtime, Self)))) <=
		0)
	{
		CombatantLogic::ShowHitIcon(Runtime, Target);
		return Behavior::AttackEffectShouldStopAfterHit(Runtime, Self);
	}

	const GameValue OnHit = Behavior::AttackEffectOnHit(Runtime,
		Self,
		Target,
		Behavior::CombatantReceiveHit(Runtime, Target, ActorEffectLogic::GetSource(Runtime, Self), Hit));
	return OnHit;
}

bool BattleSpriteLogic::CanAct(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool BattleSpriteLogic::CanTurn(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void BattleSpriteLogic::ChangeTransform(Engine& Runtime, GameValue Self, GameValue TransformMode, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((Enabled != 0) && (Behavior::BattleSpriteCanTurn(Runtime, Self) == 0))
	{
		return;
	}

	AnimatedSpriteLogic::SetTransform(Runtime, Self, TransformMode);
}

void BattleSpriteLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleSpriteIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, Runtime.Field(Self, FieldId::BattleSpriteElevation));
	Behavior::AnimatedSpriteDrawAt(
		Runtime, Self, Context, ScreenX, AdjustedScreenY, AnimatedSpriteLogic::GetTransform(Runtime, Self));
}

void BattleSpriteLogic::FaceDirection(Engine& Runtime, GameValue Self, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::ChangeTransform(Runtime, Self, Facing, 1);
}

GameValue BattleSpriteLogic::FacingAngle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0)
	{
		return 0;
	}

	return 180;
}

GameValue BattleSpriteLogic::GetBattle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleSpriteBattle);
}

GameValue BattleSpriteLogic::GetElevation(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleSpriteElevation);
}

GameValue BattleSpriteLogic::GetHitFlashTicks(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleSpriteHitFlashTicks);
}

GameValue BattleSpriteLogic::GetMoveSpeed(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleSpriteMoveSpeed);
}

void BattleSpriteLogic::InitializeBattleSpriteState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Is(Self, Kind::ActorEffect))
	{
		Runtime.SetSpriteMotion(Self, SpriteMotion::Effect);
	}

	AnimatedSpriteLogic::BindAnimationClip(Runtime, Self, AssetLoaderLogic::FindAnimation(Runtime, Text));
	Runtime.Field(Self, FieldId::BattleSpriteBattle) = Combat;
}

bool BattleSpriteLogic::IsDrawEnabled(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WidgetLogic::IsDrawEnabled(Runtime, Self) == 0)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::BattleSpriteRemainingTicks) <= 0;
}

void BattleSpriteLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
}

void BattleSpriteLogic::SetElevation(Engine& Runtime, GameValue Self, GameValue NewElevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BattleSpriteElevation) = NewElevation;
}

void BattleSpriteLogic::SetHitFlashTicks(Engine& Runtime, GameValue Self, GameValue NewHitFlashTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BattleSpriteHitFlashTicks) = NewHitFlashTicks;
}

void BattleSpriteLogic::SetMoveSpeed(Engine& Runtime, GameValue Self, GameValue MoveSpeed)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BattleSpriteMoveSpeed) = MoveSpeed;
}

void BattleSpriteLogic::SetRemainingTicks(Engine& Runtime, GameValue Self, GameValue NewRemainingTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BattleSpriteRemainingTicks) = NewRemainingTicks;
}

void BattleSpriteLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleSpriteHitFlashTicks) <= 0)
	{
		if (Runtime.Is(Self, Kind::HeroActor))
		{
			Runtime.AdvanceHeroAnimation(Self);
		}
		else
		{
			AnimatedSpriteLogic::Tick(Runtime, Self);
		}

		Behavior::BattleSpriteUpdateActor(Runtime, Self);
		Behavior::BattleSpriteUpdateMotion(Runtime, Self);
	}
	else
	{
		Runtime.Field(Self, FieldId::BattleSpriteHitFlashTicks) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::BattleSpriteHitFlashTicks), 1);
	}

	if (Runtime.Field(Self, FieldId::BattleSpriteRemainingTicks) <= 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::BattleSpriteRemainingTicks) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::BattleSpriteRemainingTicks), 1);
}

void BattleSpriteLogic::UpdateActor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleSpriteLogic::UpdateMotion(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue CombatantLogic::Accuracy(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CombatantLogic::AddSmokeEffect(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatantKnockbackDistance) != 0)
	{
		const GameValue SmokeOffsetX = GameRandomLogic::NextInRange(
			Runtime, RandomRanges::CombatantAddSmokeEffectMinimum, RandomRanges::CombatantAddSmokeEffectMaximum);
		const GameValue RandomOffset = GameRandomLogic::NextInRange(Runtime,
			RandomRanges::CombatantAddSmokeEffectMinimumStep2,
			RandomRanges::CombatantAddSmokeEffectMaximumStep2);

		if ((GameRandomLogic::Absolute(Runtime, Runtime.Field(Self, FieldId::CombatantKnockbackDistance)) >= 4) &&
			(BattleSpriteLogic::GetElevation(Runtime, Self) <= 0))
		{
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue SmokeEffect = Runtime.New(Kind::SmokeEffect);
			const GameValue AdjustedNextInRange = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), SmokeOffsetX);
			SmokeEffectLogic::SpawnImpactSmoke(Runtime,
				SmokeEffect,
				Self,
				AdjustedNextInRange,
				IntMath::Add(Behavior::WidgetScreenY(Runtime, Self), RandomOffset));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SmokeEffect);
		}

		const GameValue KnockbackDistance = Runtime.Field(Self, FieldId::CombatantKnockbackDistance);
		const GameValue ScaledKnockbackDistance = IntMath::ShiftRight(
			IntMath::Multiply(KnockbackDistance,
				GameRandomLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::CombatantKnockbackAngle))),
			10);
		const GameValue KnockbackDistance2 = Runtime.Field(Self, FieldId::CombatantKnockbackDistance);
		const GameValue SmokeOffset = IntMath::ShiftRight(
			IntMath::Multiply(KnockbackDistance2,
				GameRandomLogic::Sine(Runtime, Runtime.Field(Self, FieldId::CombatantKnockbackAngle))),
			11);

		if (Runtime.Field(Self, FieldId::CombatantFreezeTicks) <= 0)
		{
			WidgetLogic::MoveBy(Runtime, Self, ScaledKnockbackDistance, SmokeOffset);
		}

		if ((BattleSpriteLogic::GetElevation(Runtime, Self) <= 0) &&
			(Runtime.Field(Self, FieldId::CombatantKnockbackDistance) > 0))
		{
			const GameValue KnockbackDistance3 = Runtime.Field(Self, FieldId::CombatantKnockbackDistance);
			Runtime.Field(Self, FieldId::CombatantKnockbackDistance) = std::max<GameValue>(
				IntMath::Subtract(KnockbackDistance3, Runtime.Field(Self, FieldId::CombatantKnockbackDeceleration)), 0);
		}
	}

	if (BattleSpriteLogic::GetElevation(Runtime, Self) <= 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::CombatantFreezeTicks) > 0)
	{
		return;
	}

	const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Self);
	BattleSpriteLogic::SetElevation(Runtime,
		Self,
		std::max<GameValue>(0, IntMath::Add(SpriteElevation, Runtime.Field(Self, FieldId::CombatantSmokeWidth))));
	const GameValue SmokeWidth = Runtime.Field(Self, FieldId::CombatantSmokeWidth);
	Runtime.Field(Self, FieldId::CombatantSmokeWidth) =
		IntMath::Subtract(SmokeWidth, Runtime.Field(Self, FieldId::CombatantSmokeHeight));

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) != 3)
	{
		return;
	}

	if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
	{
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 4);
}

void CombatantLogic::ApplyFreeze(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::CombatantCanBeFrozen(Runtime, Self) == 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::CombatantFreezeTicks) = Timing::CombatantApplyFreezeFreezeTicks;
}

void CombatantLogic::ApplyKnockback(
	Engine& Runtime, GameValue Self, GameValue PushSpeed, GameValue PushAngle, GameValue Deceleration)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PushSpeed == 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::CombatantKnockbackDistance) = PushSpeed;
	Runtime.Field(Self, FieldId::CombatantKnockbackAngle) = PushAngle;
	Runtime.Field(Self, FieldId::CombatantKnockbackDeceleration) = Deceleration;
}

void CombatantLogic::ApplyLaunch(Engine& Runtime, GameValue Self, GameValue VerticalSpeed, GameValue Gravity)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (VerticalSpeed == 0)
	{
		return;
	}

	BattleSpriteLogic::SetElevation(Runtime,
		Self,
		GameRandomLogic::Maximum(
			Runtime, 0, IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), VerticalSpeed)));
	Runtime.Field(Self, FieldId::CombatantSmokeWidth) = VerticalSpeed;
	Runtime.Field(Self, FieldId::CombatantSmokeHeight) = Gravity;
}

void CombatantLogic::ApplyStun(Engine& Runtime, GameValue Self, GameValue StunTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::CombatantCanBeStunned(Runtime, Self) == 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::CombatantStunTicks) = StunTicks;
}

GameValue CombatantLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::BaseResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::CalculateDamage(Engine& Runtime, GameValue Target, GameValue Hit)
{
	Frame Scope(Runtime, Target, __FUNCTION__);

	struct DamageChannel
	{
		FieldId::Index Amount;
		AttributeReader Resistance;
	};

	static constexpr DamageChannel Channels[] = {{FieldId::HitTestBaseDamage, Behavior::CombatantBaseResistance},
		{FieldId::HitTestFireDamage, Behavior::CombatantFireResistance},
		{FieldId::HitTestIceDamage, Behavior::CombatantIceResistance},
		{FieldId::HitTestLightningDamage, Behavior::CombatantLightningResistance}};

	GameValue Total = 0;

	// Each channel rounds independently. A missing channel never invokes its resistance callback.
	for (const DamageChannel& Channel : Channels)
	{
		if (Runtime.Field(Hit, Channel.Amount) <= 0)
		{
			continue;
		}

		const GameValue Resistance = Channel.Resistance(Runtime, Target);
		const GameValue Multiplier = LongMath::Subtract(CombatUnits::BasisPoints, Resistance);
		const GameValue IncomingDamage = Runtime.Field(Hit, Channel.Amount);
		const GameValue Damage =
			GameRandomLogic::ScaleLong(Runtime, Multiplier, CombatUnits::BasisPoints, IncomingDamage);
		Total = LongMath::Add(Total, Damage);
	}

	return Total;
}

GameValue CombatantLogic::CalculateReduction(Engine& Runtime, GameValue DefenseRating)
{
	Frame Scope(Runtime, Kind::Combatant, __FUNCTION__);

	const GameValue ScaledDefense = LongMath::Multiply(DefenseRating, CombatUnits::BasisPoints);
	return int32_t(
		Runtime.Divide(ScaledDefense, LongMath::Add(DefenseRating, CombatRules::DefenseHalfReduction), true));
}

bool CombatantLogic::CanAct(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatantDialogueState) > 0)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::CombatantStunTicks) > 0)
	{
		return false;
	}

	return BattleSpriteLogic::GetElevation(Runtime, Self) <= 0;
}

bool CombatantLogic::CanBeFrozen(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatantLogic::CanBeHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (LongMath::Compare(Behavior::CombatantHealth(Runtime, Self), 0) > 0)
	{
		return true;
	}

	return BattleSpriteLogic::GetElevation(Runtime, Self) > 0;
}

bool CombatantLogic::CanBeKnockedBack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatantLogic::CanBeLaunched(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatantLogic::CanBeStunned(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatantLogic::CanMove(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::CombatantCanAct(Runtime, Self) == 0)
	{
		return false;
	}

	if ((AnimatedSpriteLogic::GetAction(Runtime, Self) != 0) && (AnimatedSpriteLogic::GetAction(Runtime, Self) != 1))
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::CombatantFreezeTicks) <= 0;
}

bool CombatantLogic::CanReactToHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatantLogic::CanStartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::CombatantCanAct(Runtime, Self) == 0)
	{
		return false;
	}

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 0)
	{
		return true;
	}

	return AnimatedSpriteLogic::GetAction(Runtime, Self) == 1;
}

bool CombatantLogic::CanTurn(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 0)
	{
		return true;
	}

	return AnimatedSpriteLogic::GetAction(Runtime, Self) == 1;
}

GameValue CombatantLogic::CreateBounds(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bounds = Runtime.New(Kind::Bounds);
	const GameValue BoundsLeft =
		IntMath::Subtract(CombatantLogic::HitLeft(Runtime, Self), AttackRules::CombatantCreateBoundsLeftInset);
	const GameValue BoundsTop =
		IntMath::Subtract(CombatantLogic::HitTop(Runtime, Self), AttackRules::CombatantCreateBoundsTopInset);
	const GameValue RightExtent =
		IntMath::Add(Behavior::CombatantHitOffsetX(Runtime, Self), AttackRules::CombatantCreateBoundsOffsetXOffset);
	BoundsLogic::InitializeBoundsState(Runtime,
		Bounds,
		BoundsLeft,
		BoundsTop,
		RightExtent,
		IntMath::Add(Behavior::CombatantHitOffsetY(Runtime, Self), AttackRules::CombatantCreateBoundsOffsetYOffset));
	return Bounds;
}

GameValue CombatantLogic::CriticalChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::CriticalMultiplier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatRules::EnemyCriticalMultiplier;
}

GameValue CombatantLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Intern(L"");
}

void CombatantLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleSpriteIsDrawEnabled(Runtime, Self) != 0)
	{
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		Scope.FollowWidget(Self, Context, ScreenX, ScreenY);
		DrawingContextLogic::SetColor(Runtime, Context, 0);
		const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, Behavior::CombatantHitOffsetX(Runtime, Self));
		const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, Behavior::CombatantHitOffsetY(Runtime, Self));
		const GameValue HitWidth = IntMath::ShiftLeft(Behavior::CombatantHitOffsetX(Runtime, Self), 1);
		DrawingContextLogic::FillArc(Runtime,
			Context,
			AdjustedScreenX,
			AdjustedScreenY,
			HitWidth,
			IntMath::ShiftLeft(Behavior::CombatantHitOffsetY(Runtime, Self), 1));
		BattleSpriteLogic::Draw(Runtime, Self, Context);
	}

	if (Runtime.Field(Self, FieldId::CombatantStunTicks) > 0)
	{
		const GameValue PrimaryEffect = Runtime.Field(Self, FieldId::CombatantPrimaryEffect);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue AdjustedScreenX = IntMath::Add(ScreenX, Behavior::CombatantNameOffsetX(Runtime, Self));
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue AdjustedScreenY = IntMath::Add(ScreenY, Behavior::CombatantNameOffsetY(Runtime, Self));
		WidgetLogic::MoveTo(Runtime,
			PrimaryEffect,
			AdjustedScreenX,
			IntMath::Subtract(AdjustedScreenY, BattleSpriteLogic::GetElevation(Runtime, Self)));
		Behavior::AnimatedSpriteTick(Runtime, Runtime.Field(Self, FieldId::CombatantPrimaryEffect));
		Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::CombatantPrimaryEffect), Context);
	}

	if (Runtime.Field(Self, FieldId::CombatantFreezeTicks) <= 0)
	{
		return;
	}

	Runtime.Field(Self, FieldId::CombatantFreezeTicks) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::CombatantFreezeTicks), 1);
	const GameValue SecondaryEffect = Runtime.Field(Self, FieldId::CombatantSecondaryEffect);
	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, SecondaryEffect, WidgetScreenX2, Behavior::WidgetScreenY(Runtime, Self));
	Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::CombatantSecondaryEffect), Context);
}

GameValue CombatantLogic::Evasion(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::EvasionAgainstLevel(Engine& Runtime, GameValue Self, GameValue AttackerLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::CombatantEvasion(Runtime, Self);
}

GameValue CombatantLogic::Experience(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::FireDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::GetFreezeTicks(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatantFreezeTicks);
}

GameValue CombatantLogic::GetLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatantLevel);
}

void CombatantLogic::Heal(Engine& Runtime, GameValue Self, GameValue Amount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MaxHealth = Behavior::CombatantMaxHealth(Runtime, Self);
	const GameValue MathMinFromLongLong =
		std::min<GameValue>(MaxHealth, LongMath::Add(Runtime.Field(Self, FieldId::CombatantHealth), Amount));
	Runtime.Field(Self, FieldId::CombatantHealth) = MathMinFromLongLong;
}

GameValue CombatantLogic::Health(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatantHealth);
}

GameValue CombatantLogic::HitHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::HitLeft(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	return IntMath::Subtract(ScreenX, Behavior::CombatantHitOffsetX(Runtime, Self));
}

GameValue CombatantLogic::HitOffsetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::HitOffsetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::HitTop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	return IntMath::Subtract(ScreenY, Behavior::CombatantHitOffsetY(Runtime, Self));
}

GameValue CombatantLogic::IceDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CombatantLogic::InitializeCombatantState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleSpriteLogic::InitializeBattleSpriteState(Runtime, Self, Combat, Text);
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, AnimatedSprite, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetZTYUNXma)));
	Runtime.Field(Self, FieldId::CombatantPrimaryEffect) = AnimatedSprite;
	const GameValue SecondaryEffect = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(Runtime,
		SecondaryEffect,
		AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetZTICEXma)));
	Runtime.Field(Self, FieldId::CombatantSecondaryEffect) = SecondaryEffect;
}

GameValue CombatantLogic::LightningDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::MaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::MovementLimitX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Subtract(WidgetLogic::Width(Runtime, WidgetLogic::ParentGroup(Runtime, Self)),
		AttackRules::CombatantMovementLimitXWidthInset);
}

GameValue CombatantLogic::MovementLimitY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return WidgetLogic::Height(Runtime, WidgetLogic::ParentGroup(Runtime, Self));
}

GameValue CombatantLogic::MovementMinimumX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 10;
}

GameValue CombatantLogic::MovementMinimumY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::NameOffsetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatantLogic::NameOffsetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CombatantLogic::OnActionComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatantLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 2)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
		return;
	}
	else if (ActionId == 3 || ActionId == 4)
	{
		if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
		{
			return;
		}

		if (Runtime.Field(Self, FieldId::CombatantKnockbackDistance) != 0)
		{
			return;
		}

		if (LongMath::Compare(Behavior::CombatantHealth(Runtime, Self), 0) > 0)
		{
			if (Runtime.Field(Self, FieldId::CombatantDialogueState) > 0)
			{
				Runtime.Field(Self, FieldId::CombatantDialogueState) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::CombatantDialogueState), 1);
				return;
			}

			if (Runtime.Field(Self, FieldId::CombatantStunTicks) > 0)
			{
				Runtime.Field(Self, FieldId::CombatantStunTicks) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::CombatantStunTicks), 1);
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 3);
				return;
			}

			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			return;
		}

		Behavior::CombatantOnActionComplete(Runtime, Self);
		return;
	}
	else
	{
		BattleSpriteLogic::OnActionFinished(Runtime, Self);
		return;
	}
}

bool CombatantLogic::OnDamage(Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void CombatantLogic::OnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WidgetLogic::ParentGroup(Runtime, Self) == 0)
	{
		return;
	}

	WidgetGroupLogic::RequestDepthSort(Runtime, WidgetLogic::ParentGroup(Runtime, Self));
}

void CombatantLogic::ProcessHit(Engine& Runtime, GameValue Self, GameValue IncomingHitTest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue CombatantLogic::ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Damage = Behavior::CombatantCalculateDamage(Runtime, Self, Hit);
	GameValue ResolvedDamage = std::max<GameValue>(CombatUnits::BasisPoints, Damage);

	const bool Critical = HitTestLogic::RollCritical(Runtime, Hit) != 0;

	if (Critical)
	{
		ResolvedDamage = GameRandomLogic::ScaleLong(Runtime,
			Behavior::CombatantCriticalMultiplier(Runtime, HitTestLogic::Attacker(Runtime, Hit)),
			CombatUnits::BasisPoints,
			ResolvedDamage);
	}
	// Only resolved attacks pass this point. Scripted deaths and direct health changes bypass assistance.

	const TrainerOptions& Options = Runtime.Options();
	const bool Protected =
		Options.Invulnerable && Runtime.Is(Self, Kind::HeroActor) && Runtime.Is(Attacker, Kind::EnemyActor);

	if (Protected)
	{
		ResolvedDamage = 0;
	}
	else if (Options.Lethal && Runtime.Is(Attacker, Kind::HeroActor) && Runtime.Is(Self, Kind::EnemyActor))
	{
		ResolvedDamage = std::max(ResolvedDamage, Behavior::CombatantHealth(Runtime, Self));
	}

	if (Critical)
	{
		const GameValue EffectLayer = CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue DamageText = Runtime.NumberText(Runtime.Divide(ResolvedDamage, CombatUnits::BasisPoints, true));
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue DamageLabelX = IntMath::Add(ScreenX,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::CombatantReceiveHitScreenXMinimum,
				RandomRanges::CombatantReceiveHitScreenXMaximum));
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue CombatantHitHeight = Behavior::CombatantHitHeight(Runtime, Self);
		const GameValue GaugeFill = Runtime.New(Kind::GaugeFill);
		GaugeFillLogic::BuildGaugeFill(Runtime, GaugeFill, DamageText, 3, DamageLabelX, ScreenY, CombatantHitHeight);
		Behavior::WidgetGroupAddChild(Runtime, EffectLayer, GaugeFill);
	}
	else
	{
		const GameValue EffectLayer = CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue DamageText = Runtime.NumberText(Runtime.Divide(ResolvedDamage, CombatUnits::BasisPoints, true));
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue DamageLabelX = IntMath::Add(ScreenX,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::CombatantReceiveHitScreenXMinimum,
				RandomRanges::CombatantReceiveHitScreenXMaximum));
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue CombatantHitHeight = Behavior::CombatantHitHeight(Runtime, Self);
		const GameValue AnimatedGauge = Runtime.New(Kind::AnimatedGauge);
		AnimatedGaugeLogic::BuildAnimatedGauge(
			Runtime, AnimatedGauge, DamageText, 3, DamageLabelX, ScreenY, CombatantHitHeight);
		Behavior::WidgetGroupAddChild(Runtime, EffectLayer, AnimatedGauge);
	}

	if (!Protected)
	{
		Behavior::CombatantTakeDamage(Runtime, Self, ResolvedDamage);
	}

	if (Behavior::CombatantCanReactToHit(Runtime, Self) != 0 ||
		LongMath::Compare(Behavior::CombatantHealth(Runtime, Self), 0) <= 0)
	{
		if (Runtime.Field(Hit, FieldId::HitTestReactionDuration) != 0 ||
			LongMath::Compare(Behavior::CombatantHealth(Runtime, Self), 0) <= 0)
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 3);
		}

		const GameValue ReactionDuration = Runtime.Field(Hit, FieldId::HitTestReactionDuration);
		Runtime.Field(Self, FieldId::CombatantDialogueState) = ReactionDuration;

		if (Behavior::CombatantCanBeStunned(Runtime, Self) != 0 &&
			Runtime.Field(Hit, FieldId::HitTestReactionStrength) != 0)
		{
			CombatantLogic::ApplyStun(Runtime, Self, Runtime.Field(Hit, FieldId::HitTestReactionStrength));
		}
	}

	if (Behavior::CombatantCanBeKnockedBack(Runtime, Self) != 0 ||
		LongMath::Compare(Behavior::CombatantHealth(Runtime, Self), 0) <= 0)
	{
		if (Runtime.Field(Hit, FieldId::HitTestKnockback) != 0)
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue PushAngle =
				ScreenX > Behavior::WidgetScreenX(Runtime, HitTestLogic::Attacker(Runtime, Hit)) ? 0 : 180;
			CombatantLogic::ApplyKnockback(Runtime,
				Self,
				Runtime.Field(Hit, FieldId::HitTestKnockback),
				PushAngle,
				CombatRules::KnockbackDeceleration);
		}

		if (Behavior::CombatantCanBeLaunched(Runtime, Self) != 0 &&
			Runtime.Field(Hit, FieldId::HitTestReactionType) != 0)
		{
			CombatantLogic::ApplyLaunch(Runtime,
				Self,
				Runtime.Field(Hit, FieldId::HitTestReactionType),
				AttackRules::CombatantReceiveHitGravity);
		}
	}

	return ResolvedDamage;
}

void CombatantLogic::ResetMotion(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatantKnockbackDistance) = 0;
	Runtime.Field(Self, FieldId::CombatantKnockbackAngle) = 0;
	Runtime.Field(Self, FieldId::CombatantKnockbackDeceleration) = 0;
	Runtime.Field(Self, FieldId::CombatantSmokeHeight) = 0;
	Runtime.Field(Self, FieldId::CombatantSmokeWidth) = 0;
	Runtime.Field(Self, FieldId::CombatantFreezeTicks) = 0;
	Runtime.Field(Self, FieldId::CombatantDialogueState) = 0;
	Runtime.Field(Self, FieldId::CombatantStunTicks) = 0;
}

void CombatantLogic::ResolveHit(Engine& Runtime, GameValue Self, GameValue HitTest, GameValue Combatant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::CombatantCanBeHit(Runtime, Combatant) == 0)
	{
		return;
	}

	if (HitTestLogic::IntersectsTarget(Runtime, HitTest, Combatant) == 0)
	{
		return;
	}

	const GameValue EvasionRoll = GameRandomLogic::NextBelow(Runtime,
		IntMath::Add(CombatUnits::BasisPoints,
			int32_t(LongMath::Multiply(
				Behavior::CombatantAccuracy(Runtime, HitTestLogic::Attacker(Runtime, HitTest)), 10))));

	if (LongMath::Compare(EvasionRoll,
			Behavior::CombatantEvasionAgainstLevel(Runtime, Combatant, Behavior::CombatantGetLevel(Runtime, Self))) <=
		0)
	{
		CombatantLogic::ShowHitIcon(Runtime, Combatant);
		return;
	}

	if (Behavior::CombatantOnDamage(
			Runtime, Self, Combatant, Behavior::CombatantReceiveHit(Runtime, Combatant, Self, HitTest)) == 0)
	{
		return;
	}
}

void CombatantLogic::RestoreHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatantHealth) = Behavior::CombatantMaxHealth(Runtime, Self);
}

GameValue CombatantLogic::ScaleByPercent(Engine& Runtime, GameValue Self, GameValue Percent)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return GameRandomLogic::ScaleLong(Runtime, Percent, 100, Behavior::CombatantAttackPower(Runtime, Self));
}

void CombatantLogic::SetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WidgetLogic::ParentGroup(Runtime, Self) != 0)
	{
		if (Left < Behavior::CombatantMovementMinimumX(Runtime, Self))
		{
			Left = Behavior::CombatantMovementMinimumX(Runtime, Self);
		}

		if (Left > Behavior::CombatantMovementLimitX(Runtime, Self))
		{
			Left = Behavior::CombatantMovementLimitX(Runtime, Self);
		}

		if (Top < Behavior::CombatantMovementMinimumY(Runtime, Self))
		{
			Top = Behavior::CombatantMovementMinimumY(Runtime, Self);
		}

		if (Top > Behavior::CombatantMovementLimitY(Runtime, Self))
		{
			Top = Behavior::CombatantMovementLimitY(Runtime, Self);
		}
	}

	WidgetLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
}

void CombatantLogic::SetDialogueState(Engine& Runtime, GameValue Self, GameValue NewDialogueState)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatantDialogueState) = NewDialogueState;
}

void CombatantLogic::SetFrame(Engine& Runtime, GameValue Self, GameValue FrameIndex, GameValue TargetFrame)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatantLogic::SetHealth(Engine& Runtime, GameValue Self, GameValue CurrentHealth)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatantHealth) = CurrentHealth;
}

void CombatantLogic::SetLevel(Engine& Runtime, GameValue Self, GameValue NewLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatantLevel) = NewLevel;
}

void CombatantLogic::ShowHitIcon(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
		GameRandomLogic::NextInRange(Runtime,
			RandomRanges::CombatantShowHitIconScreenXMinimum,
			RandomRanges::CombatantShowHitIconScreenXMaximum));
	const GameValue IconBaseline = IntMath::Add(Behavior::WidgetScreenY(Runtime, Self), 1);
	const GameValue IconElevation = IntMath::ShiftRight(Behavior::CombatantHitHeight(Runtime, Self), 1);
	const GameValue MenuIcon = Runtime.New(Kind::MenuIcon);
	MenuIconLogic::BuildMenuIcon(Runtime, MenuIcon, AdjustedScreenX, IconBaseline, IconElevation);
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup, MenuIcon);
}

void CombatantLogic::SpawnHitEffect(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HalfHitRadius = IntMath::ShiftRight(Behavior::CombatantHitOffsetX(Runtime, Self), 1);
	const GameValue HalfHitHeight = IntMath::ShiftRight(Behavior::CombatantHitHeight(Runtime, Self), 1);
	const GameValue HitEffect = Runtime.New(Kind::HitEffect);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(
		ScreenX, GameRandomLogic::NextInRange(Runtime, IntMath::Subtract(0, HalfHitRadius), HalfHitRadius));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Add(
		ScreenY, GameRandomLogic::NextInRange(Runtime, IntMath::Subtract(0, HalfHitHeight), HalfHitHeight));
	HitEffectLogic::SpawnHitEffect(Runtime,
		HitEffect,
		Self,
		AdjustedScreenX,
		IntMath::Subtract(AdjustedScreenY, Behavior::CombatantHitHeight(Runtime, Self)));
	Behavior::WidgetGroupAddChild(
		Runtime, CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self)), HitEffect);
}

void CombatantLogic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatantLogic::CanStartAttack(Runtime, Self) == 0)
	{
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
}

void CombatantLogic::StopMotion(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatantKnockbackDistance) = 0;
	Runtime.Field(Self, FieldId::CombatantKnockbackAngle) = 0;
	Runtime.Field(Self, FieldId::CombatantKnockbackDeceleration) = 0;
	Runtime.Field(Self, FieldId::CombatantSmokeHeight) = 0;
	Runtime.Field(Self, FieldId::CombatantSmokeWidth) = 0;
}

void CombatantLogic::TakeDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MathMaxFromLongLong =
		std::max<GameValue>(0, LongMath::Subtract(Runtime.Field(Self, FieldId::CombatantHealth), Damage));
	Runtime.Field(Self, FieldId::CombatantHealth) = MathMaxFromLongLong;
}

GameValue HitTestLogic::Attacker(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HitTestAttacker);
}

void HitTestLogic::DefineHitVolume(Engine& Runtime,
	GameValue Self,
	GameValue Combatant,
	GameValue CenterX,
	GameValue CenterY,
	GameValue CenterZ,
	GameValue HalfWidth,
	GameValue LaneRadius,
	GameValue VerticalRadius,
	GameValue PhysicalDamage,
	GameValue FireDamage,
	GameValue IceDamage,
	GameValue LightningDamage,
	GameValue DemonBonus,
	GameValue UndeadBonus,
	GameValue Knockback,
	GameValue LaunchSpeed,
	GameValue ReactionTicks,
	GameValue StunTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HitTestAttacker) = Combatant;
	Runtime.Field(Self, FieldId::HitTestLeft) = IntMath::Subtract(CenterX, HalfWidth);
	Runtime.Field(Self, FieldId::HitTestTop) = IntMath::Subtract(CenterY, LaneRadius);
	Runtime.Field(Self, FieldId::HitTestFront) = IntMath::Subtract(CenterZ, VerticalRadius);
	Runtime.Field(Self, FieldId::HitTestWidth) = IntMath::ShiftLeft(HalfWidth, 1);
	Runtime.Field(Self, FieldId::HitTestHeight) = IntMath::ShiftLeft(LaneRadius, 1);
	Runtime.Field(Self, FieldId::HitTestDepth) = IntMath::ShiftLeft(VerticalRadius, 1);
	Runtime.Field(Self, FieldId::HitTestBaseDamage) = PhysicalDamage;
	Runtime.Field(Self, FieldId::HitTestFireDamage) = FireDamage;
	Runtime.Field(Self, FieldId::HitTestIceDamage) = IceDamage;
	Runtime.Field(Self, FieldId::HitTestLightningDamage) = LightningDamage;
	Runtime.Field(Self, FieldId::HitTestDamageModifier) = DemonBonus;
	Runtime.Field(Self, FieldId::HitTestDamageRoll) = UndeadBonus;
	Runtime.Field(Self, FieldId::HitTestKnockback) = Knockback;
	Runtime.Field(Self, FieldId::HitTestReactionType) = LaunchSpeed;
	Runtime.Field(Self, FieldId::HitTestReactionDuration) = ReactionTicks;
	Runtime.Field(Self, FieldId::HitTestReactionStrength) = StunTicks;
}

bool HitTestLogic::IntersectsTarget(Engine& Runtime, GameValue Self, GameValue Combatant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HitLeft = CombatantLogic::HitLeft(Runtime, Combatant);
	const GameValue HitTop = CombatantLogic::HitTop(Runtime, Combatant);
	const GameValue SpriteElevation = BattleSpriteLogic::GetElevation(Runtime, Combatant);
	const GameValue RemainingOwnerId =
		IntMath::Subtract(SpriteElevation, Behavior::CombatantHitHeight(Runtime, Combatant));
	const GameValue ScaledCombatant = IntMath::ShiftLeft(Behavior::CombatantHitOffsetX(Runtime, Combatant), 1);
	const GameValue ScaledCombatant2 = IntMath::ShiftLeft(Behavior::CombatantHitOffsetY(Runtime, Combatant), 1);
	const GameValue ScaledCombatant3 = IntMath::ShiftLeft(Behavior::CombatantHitHeight(Runtime, Combatant), 1);
	const GameValue Width = Runtime.Field(Self, FieldId::HitTestWidth);
	const GameValue Height = Runtime.Field(Self, FieldId::HitTestHeight);
	const GameValue Depth = Runtime.Field(Self, FieldId::HitTestDepth);

	if (ScaledCombatant <= 0)
	{
		return false;
	}

	if (ScaledCombatant2 <= 0)
	{
		return false;
	}

	if (Width <= 0)
	{
		return false;
	}

	if (Height <= 0)
	{
		return false;
	}

	if (ScaledCombatant3 <= 0)
	{
		return false;
	}

	if (Depth <= 0)
	{
		return false;
	}

	const GameValue Left = Runtime.Field(Self, FieldId::HitTestLeft);
	const GameValue Top = Runtime.Field(Self, FieldId::HitTestTop);
	const GameValue Front = Runtime.Field(Self, FieldId::HitTestFront);
	const GameValue AdjustedScaledCombatant = IntMath::Add(ScaledCombatant3, RemainingOwnerId);
	const GameValue AdjustedDepth = IntMath::Add(Depth, Front);
	const GameValue AdjustedScaledCombatant2 = IntMath::Add(ScaledCombatant, HitLeft);
	const GameValue AdjustedScaledCombatant3 = IntMath::Add(ScaledCombatant2, HitTop);
	const GameValue AdjustedWidth = IntMath::Add(Width, Left);
	const GameValue AdjustedHeight = IntMath::Add(Height, Top);

	if ((AdjustedScaledCombatant >= RemainingOwnerId) && (AdjustedScaledCombatant <= Front))
	{
		return false;
	}

	if ((AdjustedDepth >= Front) && (AdjustedDepth <= RemainingOwnerId))
	{
		return false;
	}

	if ((AdjustedScaledCombatant2 >= HitLeft) && (AdjustedScaledCombatant2 <= Left))
	{
		return false;
	}

	if ((AdjustedScaledCombatant3 >= HitTop) && (AdjustedScaledCombatant3 <= Top))
	{
		return false;
	}

	if ((AdjustedWidth >= Left) && (AdjustedWidth <= HitLeft))
	{
		return false;
	}

	if (AdjustedHeight < Top)
	{
		return true;
	}

	return AdjustedHeight > HitTop;
}

bool HitTestLogic::RollCritical(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CriticalRoll = GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints);
	return LongMath::Compare(CriticalRoll,
			   Behavior::CombatantCriticalChance(Runtime, Runtime.Field(Self, FieldId::HitTestAttacker))) <= 0;
}
