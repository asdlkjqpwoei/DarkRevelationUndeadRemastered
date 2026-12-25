#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

static void DrawArmedHero(Frame& Scope, GameValue Hero, GameValue Context, GameValue Sockets, GameValue Weapon)
{
	Engine& Runtime = Scope.Runtime();
	const GameValue Action = AnimatedSpriteLogic::GetAction(Runtime, Hero);
	const GameValue Facing = AnimatedSpriteLogic::GetTransform(Runtime, Hero);

	const GameValue X = Behavior::WidgetScreenX(Runtime, Hero);
	const GameValue Y = Behavior::WidgetScreenY(Runtime, Hero) - BattleSpriteLogic::GetElevation(Runtime, Hero);
	Scope.SetAnchor({Hero,
		Action,
		Facing,
		X + Runtime.Field(Context, FieldId::DrawingContextOffsetX),
		Y + Runtime.Field(Context, FieldId::DrawingContextOffsetY)});
	HeroActorLogic::Draw(Runtime, Hero, Context);
	const GameValue Body = AnimatedSpriteLogic::GetClip(Runtime, Hero);

	const GameValue FrameIndex = AnimatedSpriteLogic::GetFrame(Runtime, Hero);
	const GameValue Pose = AnimationClipLogic::PoseIndex(Runtime, Body, Action, FrameIndex);
	const GameValue Socket = Runtime.At(Sockets, Pose);
	const GameValue OffsetX = Runtime.At(Socket, 0);
	const GameValue WeaponAction = HeroActorLogic::GetWeaponIconGroup(Runtime, Hero);

	// Record the timing of the whole idle silhouette, including the weapon drawn below.
	if (Action == 0)
	{
		Runtime.RecordPose(Hero,
			{Body,
				int(FrameIndex),
				int(Runtime.Field(Hero, FieldId::AnimatedSpriteElapsedTicks)),
				int(AnimationClipLogic::HoldTicks(Runtime, Body, Action, FrameIndex))});
	}

	OrderedCall(AnimationClipLogic::DrawFrame,
		Runtime,
		{Weapon,
			Context,
			WeaponAction,
			Runtime.At(Socket, 2),
			X + (Facing ? -OffsetX : OffsetX),
			Y + Runtime.At(Socket, 1),
			Facing});
}

void EnergyHeroLogic::AssignSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
	{
		case 10:
		{
			Runtime.Field(Self, FieldId::EnergyHeroFirstSkillActive) = 1;
			return;
		}
		case 11:
		{
			Runtime.Field(Self, FieldId::EnergyHeroSecondSkillActive) = 1;
			return;
		}
		case 12:
		{
			Runtime.Field(Self, FieldId::EnergyHeroThirdSkillActive) = 1;
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue EnergyHeroLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EnergyHeroAttackBoosted) != 0)
	{
		return OrderedCall(GameRandomLogic::ScaleLong,
			Runtime,
			{100 + Runtime.Effect(SkillEffects::SteadyDamage),
				100,
				HeroStatsLogic::GetAttackPower(Runtime, HeroActorLogic::GetStats(Runtime, Self))});
	}

	return HeroStatsLogic::GetAttackPower(Runtime, HeroActorLogic::GetStats(Runtime, Self));
}

bool EnergyHeroLogic::CanBeKnockedBack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			return false;
		}
		case 6:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanBeKnockedBack(Runtime, Self);
		}
	}
}

bool EnergyHeroLogic::CanBeLaunched(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			return false;
		}
		case 6:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanBeLaunched(Runtime, Self);
		}
	}
}

bool EnergyHeroLogic::CanReactToHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			return false;
		}
		case 6:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanReactToHit(Runtime, Self);
		}
	}
}

bool EnergyHeroLogic::CanTurn(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			return false;
		}
		case 6:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanTurn(Runtime, Self);
		}
	}
}

GameValue EnergyHeroLogic::CriticalChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CriticalChance = HeroActorLogic::CriticalChance(Runtime, Self);

	GameValue CriticalChanceBonus = 0;

	if (Runtime.Field(Self, FieldId::EnergyHeroAttackActive) != 0)
	{
		CriticalChanceBonus =
			IntMath::Multiply(HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 7), 0), 100);
	}
	else
	{
		CriticalChanceBonus = 0;
	}

	return LongMath::Add(CriticalChance, CriticalChanceBonus);
}

GameValue EnergyHeroLogic::CriticalMultiplier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CriticalMultiplier = HeroActorLogic::CriticalMultiplier(Runtime, Self);

	GameValue CriticalMultiplierBonus = 0;

	if (Runtime.Field(Self, FieldId::EnergyHeroAttackBoosted) != 0)
	{
		CriticalMultiplierBonus =
			IntMath::Multiply(HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 8), 0), 100);
	}
	else
	{
		CriticalMultiplierBonus = 0;
	}

	return LongMath::Add(CriticalMultiplier, CriticalMultiplierBonus);
}

void EnergyHeroLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawArmedHero(Scope,
		Self,
		Context,
		Runtime.Field(Self, FieldId::EnergyHeroSkillFrames),
		Runtime.Field(Self, FieldId::EnergyHeroAnimationClip));
}

GameValue EnergyHeroLogic::HorizontalBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 2;
}

void EnergyHeroLogic::InitializeHunter(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::InitializeHeroActorState(Runtime, Self, Combat, Runtime.Intern(GameResource::AssetNT22Xma));
	const GameValue SkillFrames = Runtime.Array(Kind::ArrayOfObject, 34);
	Runtime.FillRows(SkillFrames, 0, Kind::ArrayOfByte, GameTables::HunterWeaponSockets);
	Runtime.Field(Self, FieldId::EnergyHeroSkillFrames) = SkillFrames;
	HeroActorLogic::SetActiveHero(Runtime, Self);
	Runtime.Field(Self, FieldId::EnergyHeroAnimationClip) =
		AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetG1Xma));
	AnimationClipLogic::LoadSheets(Runtime, Runtime.Field(Self, FieldId::EnergyHeroAnimationClip));
}

void EnergyHeroLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			return;
		}
		case 6:
		{
			if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
			{
				AnimatedSpriteLogic::SeekFrame(Runtime, Self, 9);
				return;
			}

			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			return;
		}
		default:
		{
			CombatantLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

void EnergyHeroLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex == 1)
			{
				if (Runtime.Field(Self, FieldId::EnergyHeroAttackActive) == 0)
				{
					return;
				}

				AnimatedSpriteLogic::SeekFrame(Runtime, Self, 4);
				return;
			}

			if (FrameIndex == 5)
			{
				AnimatedSpriteLogic::SetElapsedTicks(Runtime, Self, Timing::HunterBowElapsedTicks);
				return;
			}

			if (FrameIndex != 6)
			{
				return;
			}

			const GameValue ArrowAttack = Runtime.New(Kind::ArrowAttack);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self);
			ArrowAttackLogic::LaunchHunterArrow(Runtime,
				ArrowAttack,
				Self,
				ScreenX,
				ScreenY,
				LayoutRules::HunterAction2LaunchHunterArrowHeight,
				Transform,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::HunterAction2ScreenXMinimum, RandomRanges::HunterAction2ScreenXMaximum));
			const GameValue FirstSkillActive = Runtime.Field(Self, FieldId::EnergyHeroFirstSkillActive);
			const GameValue SecondSkillActive = Runtime.Field(Self, FieldId::EnergyHeroSecondSkillActive);
			ArrowAttackLogic::SetHitOptions(Runtime,
				ArrowAttack,
				FirstSkillActive,
				SecondSkillActive,
				Runtime.Field(Self, FieldId::EnergyHeroThirdSkillActive));
			Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), ArrowAttack);

			if (Runtime.Field(Self, FieldId::EnergyHeroAttackActive) == 0)
			{
				return;
			}

			AnimatedSpriteLogic::SetElapsedTicks(Runtime, Self, Timing::HunterBowElapsedTicks);
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				CombatantLogic::ApplyKnockback(Runtime,
					Self,
					AttackRules::HunterAction5RecoilSpeed,
					IntMath::Add(BattleSpriteLogic::FacingAngle(Runtime, Self), 180),
					AttackRules::HunterAction5RecoilDeceleration);
				CombatantLogic::ApplyLaunch(
					Runtime, Self, AttackRules::HunterAction5VerticalSpeed, AttackRules::HunterAction5Gravity);
				return;
			}

			if (FrameIndex != 13)
			{
				if (FrameIndex != 14)
				{
					return;
				}

				SceneLogic::StartShake(
					Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::EnergyHeroAction5, 1);
				return;
			}

			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
			SlashEffectLogic::SpawnDirectionalSlash(Runtime,
				SlashEffect,
				Self,
				AttackRules::HunterSlashOffsetY,
				6,
				AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
			const GameValue ParentGroup2 = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue BladeAttack = Runtime.New(Kind::BladeAttack);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			BladeAttackLogic::SpawnBladeAttack(
				Runtime, BladeAttack, Self, ScreenX, ScreenY, AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup2, BladeAttack);
			return;
		}
		case 6:
		{
			if (FrameIndex == 1)
			{
				CombatantLogic::ApplyLaunch(
					Runtime, Self, AttackRules::HunterAction6VerticalSpeed, AttackRules::HunterAction6Gravity);
				return;
			}

			if (FrameIndex != 6)
			{
				if (FrameIndex != 9)
				{
					return;
				}

				CombatantLogic::ApplyLaunch(
					Runtime, Self, AttackRules::HunterAction6VerticalSpeedStep2, AttackRules::HunterAction6Gravity);
				return;
			}

			CombatantLogic::StopMotion(Runtime, Self);
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue FireAttack = Runtime.New(Kind::FireAttack);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation =
				IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::HunterAction6ElevationOffset);
			FireAttackLogic::SpawnFireAttack(Runtime,
				FireAttack,
				Self,
				ScreenX,
				ScreenY,
				HitElevation,
				AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, FireAttack);

			for (GameValue Index = 0; Index < Runtime.Effect(SkillEffects::FinisherShots) - 1;
				Index = IntMath::Add(Index, 1))
			{
				const GameValue FireAttack2 = Runtime.New(Kind::FireAttack);
				const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue AdjustedScreenX = IntMath::Add(WidgetScreenX2,
					GameRandomLogic::NextInRange(
						Runtime, RandomRanges::HunterAction6ScreenXMinimum, RandomRanges::HunterAction6ScreenXMaximum));
				const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue AdjustedScreenY = IntMath::Add(WidgetScreenY2,
					GameRandomLogic::NextInRange(
						Runtime, RandomRanges::HunterAction6ScreenYMinimum, RandomRanges::HunterAction6ScreenYMaximum));
				const GameValue SecondaryHitElevation = IntMath::Add(
					BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::HunterAction6ElevationOffset);
				FireAttackLogic::SpawnFireAttack(Runtime,
					FireAttack2,
					Self,
					AdjustedScreenX,
					AdjustedScreenY,
					SecondaryHitElevation,
					AnimatedSpriteLogic::GetTransform(Runtime, Self));
				BattleSpriteLogic::SetHitFlashTicks(Runtime,
					FireAttack2,
					IntMath::Add(Timing::HunterFireAttackInitialDelayTicks,
						IntMath::Multiply(Index, Timing::HunterFireAttackSpacingTicks)));
				BattleSpriteLogic::SetRemainingTicks(Runtime,
					FireAttack2,
					IntMath::Add(Timing::HunterFireAttackInitialDelayTicks,
						IntMath::Multiply(Index, Timing::HunterFireAttackSpacingTicks)));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), FireAttack2);
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void EnergyHeroLogic::RefreshSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
	{
		case 10:
		{
			Runtime.Field(Self, FieldId::EnergyHeroFirstSkillActive) = 0;
			return;
		}
		case 11:
		{
			Runtime.Field(Self, FieldId::EnergyHeroSecondSkillActive) = 0;
			return;
		}
		case 12:
		{
			Runtime.Field(Self, FieldId::EnergyHeroThirdSkillActive) = 0;
			return;
		}
		default:
		{
			return;
		}
	}
}

void EnergyHeroLogic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroActorLogic::IsSkillReady(Runtime, Self) == 0)
	{
		return;
	}

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 0 || ActionId == 1)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	return;
}

void EnergyHeroLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::Tick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::EnergyHeroAttackActive) == 0 &&
		Runtime.Field(Self, FieldId::EnergyHeroAttackBoosted) == 0)
	{
		const GameValue Override = Runtime.RecoveryOverride(1);

		if (Override >= 0)
		{
			Runtime.Field(Self, FieldId::EnergyHeroEnergyTicks) = 0;
			HeroActorLogic::RestoreResource(Runtime, Self, Override);
			return;
		}

		if (Runtime.Field(Self, FieldId::EnergyHeroEnergyTicks) > 0)
		{
			Runtime.Field(Self, FieldId::EnergyHeroEnergyTicks) =
				IntMath::Subtract(Runtime.Field(Self, FieldId::EnergyHeroEnergyTicks), 1);
			return;
		}

		Runtime.Field(Self, FieldId::EnergyHeroEnergyTicks) = CombatRules::HunterRecoveryInterval;
		HeroActorLogic::RestoreResource(Runtime, Self, CombatRules::HunterEnergyRecovery);
		return;
	}

	if (!Runtime.Options().FreeSkills && LongMath::Compare(HeroActorLogic::GetResource(Runtime, Self), 0) <= 0)
	{
		Runtime.Field(Self, FieldId::EnergyHeroAttackActive) = 0;
		Runtime.Field(Self, FieldId::EnergyHeroAttackBoosted) = 0;
		return;
	}

	if (Runtime.Field(Self, FieldId::EnergyHeroAttackActive) != 0)
	{
		if (Runtime.Remainder(Runtime.Field(Self, FieldId::EnergyHeroSkillTicks), Timing::HunterSkillPulseInterval) ==
			1)
		{
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue HeroGlow = Runtime.New(Kind::HeroGlow);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::HunterTickScreenXMinimum, RandomRanges::HunterTickScreenXMaximum));
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::HunterTickScreenYMinimum, RandomRanges::HunterTickScreenYMaximum));
			HeroGlowLogic::SpawnHeroGlow(Runtime,
				HeroGlow,
				Self,
				AdjustedScreenX,
				AdjustedScreenY,
				GameRandomLogic::NextBelow(Runtime, RandomRanges::HunterTickScreenXExclusiveMax),
				0);
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, HeroGlow);
		}

		if (!Runtime.Options().FreeSkills)
		{
			HeroActorLogic::SpendResource(
				Runtime, Self, CombatRules::HunterDrainUnit * Runtime.Effect(SkillEffects::RapidDrain));
		}
	}

	if (Runtime.Field(Self, FieldId::EnergyHeroAttackBoosted) != 0)
	{
		if (Runtime.Remainder(Runtime.Field(Self, FieldId::EnergyHeroSkillTicks), Timing::HunterSkillPulseInterval) ==
			0)
		{
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue HeroGlow = Runtime.New(Kind::HeroGlow);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::HunterTickScreenXMinimum, RandomRanges::HunterTickScreenXMaximum));
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::HunterTickScreenYMinimum, RandomRanges::HunterTickScreenYMaximum));
			HeroGlowLogic::SpawnHeroGlow(Runtime,
				HeroGlow,
				Self,
				AdjustedScreenX,
				AdjustedScreenY,
				GameRandomLogic::NextBelow(Runtime, RandomRanges::HunterTickScreenXExclusiveMax),
				1);
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, HeroGlow);
		}

		if (!Runtime.Options().FreeSkills)
		{
			HeroActorLogic::SpendResource(
				Runtime, Self, CombatRules::HunterDrainUnit * Runtime.Effect(SkillEffects::SteadyDrain));
		}
	}

	Runtime.Field(Self, FieldId::EnergyHeroSkillTicks) =
		IntMath::Add(Runtime.Field(Self, FieldId::EnergyHeroSkillTicks), 1);
}

void EnergyHeroLogic::UseSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill) < 10)
	{
		return;
	}

	if (HeroActorLogic::GetSkillState(Runtime, Self) > 0)
	{
		return;
	}

	const GameValue ScaledSkillValue =
		Runtime.Options().FreeSkills ? 0 : HeroSkillLogic::ScaledSkillValue(Runtime, HeroSkill);

	if (LongMath::Compare(HeroActorLogic::GetResource(Runtime, Self), ScaledSkillValue) < 0)
	{
		const GameValue EffectLayer = CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue FloatingLabel = Runtime.New(Kind::FloatingLabel);
		const GameValue Text = Runtime.Intern(GameText::EnergyHeroUseSkillLine1);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
			GameRandomLogic::NextInRange(
				Runtime, RandomRanges::HunterUseSkillScreenXMinimum, RandomRanges::HunterUseSkillScreenXMaximum));
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue AdjustedScreenY = IntMath::Subtract(
			IntMath::Add(ScreenY,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::HunterUseSkillScreenYMinimum, RandomRanges::HunterUseSkillScreenYMaximum)),
			AttackRules::HunterUseSkillScreenYInset);
		FloatingLabelLogic::ShowDefaultFloatingText(Runtime,
			FloatingLabel,
			Text,
			AdjustedScreenX,
			AdjustedScreenY,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::HunterUseSkillScreenXMinimumStep2,
				RandomRanges::HunterUseSkillScreenXMaximumStep2));
		Behavior::WidgetGroupAddChild(Runtime, EffectLayer, FloatingLabel);
		return;
	}

	switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
	{
		case 16:
		{
			if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
			{
				return;
			}

			const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

			if (ActionId == 0 || ActionId == 1 || ActionId == 2)
			{
				HeroActorLogic::SpendResource(Runtime, Self, ScaledSkillValue);
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
				return;
			}

			return;
		}
		case 17:
		{
			Runtime.Field(Self, FieldId::EnergyHeroAttackActive) = 1;
			HeroActorLogic::SpendResource(Runtime, Self, ScaledSkillValue);
			return;
		}
		case 18:
		{
			Runtime.Field(Self, FieldId::EnergyHeroAttackBoosted) = 1;
			HeroActorLogic::SpendResource(Runtime, Self, ScaledSkillValue);
			return;
		}
		case 19:
		{
			if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
			{
				return;
			}

			const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

			if (ActionId == 0 || ActionId == 1 || ActionId == 2)
			{
				HeroActorLogic::SpendResource(Runtime, Self, ScaledSkillValue);
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 6);
				return;
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void ManaHeroLogic::AssignSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
	{
		case 27:
		{
			Runtime.Field(Self, FieldId::ManaHeroSkillActive) = 1;
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue ManaHeroLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DamagePercent =
		IntMath::Add(100, HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 2), 0));
	return GameRandomLogic::ScaleLong(Runtime, DamagePercent, 100, HeroActorLogic::AttackPower(Runtime, Self));
}

GameValue ManaHeroLogic::CalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Damage = HeroActorLogic::CalculateDamage(Runtime, Self, Hit);

	if (Runtime.Field(Self, FieldId::ManaHeroSkillActive) != 0)
	{
		const GameValue ScaleLong = GameRandomLogic::ScaleLong(
			Runtime, HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 7), 0), 100, Damage);

		if (LongMath::Compare(HeroActorLogic::GetResource(Runtime, Self), ScaleLong) >= 0)
		{
			HeroActorLogic::SpendResource(Runtime, Self, ScaleLong);
			Damage = LongMath::Subtract(Damage,
				GameRandomLogic::ScaleLong(Runtime,
					HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 7), 1),
					100,
					Damage));
		}
	}

	return Damage;
}

bool ManaHeroLogic::CanBeKnockedBack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			return false;
		}
		case 6:
		{
			return false;
		}
		case 7:
		{
			return false;
		}
		case 8:
		{
			return false;
		}
		case 9:
		{
			return false;
		}
		case 10:
		{
			return false;
		}
		case 11:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanBeKnockedBack(Runtime, Self);
		}
	}
}

bool ManaHeroLogic::CanBeLaunched(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			return false;
		}
		case 6:
		{
			return false;
		}
		case 7:
		{
			return false;
		}
		case 8:
		{
			return false;
		}
		case 9:
		{
			return false;
		}
		case 10:
		{
			return false;
		}
		case 11:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanBeLaunched(Runtime, Self);
		}
	}
}

bool ManaHeroLogic::CanReactToHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 5:
		{
			return false;
		}
		case 6:
		{
			return false;
		}
		case 7:
		{
			return false;
		}
		case 8:
		{
			return false;
		}
		case 9:
		{
			return false;
		}
		case 10:
		{
			return false;
		}
		case 11:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanReactToHit(Runtime, Self);
		}
	}
}

void ManaHeroLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawArmedHero(Scope,
		Self,
		Context,
		Runtime.Field(Self, FieldId::ManaHeroSkillFrames),
		Runtime.Field(Self, FieldId::ManaHeroAnimationClip));
}

void ManaHeroLogic::InitializeWitch(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::InitializeHeroActorState(Runtime, Self, Combat, Runtime.Intern(GameResource::AssetNT3Xma));
	const GameValue SkillFrames = Runtime.Array(Kind::ArrayOfObject, 24);
	Runtime.FillRows(SkillFrames, 0, Kind::ArrayOfByte, GameTables::WitchWeaponSockets);
	Runtime.Field(Self, FieldId::ManaHeroSkillFrames) = SkillFrames;
	Runtime.Field(Self, FieldId::ManaHeroCastStep) = 0;
	HeroActorLogic::SetActiveHero(Runtime, Self);
	Runtime.Field(Self, FieldId::ManaHeroAnimationClip) =
		AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetF1Xma));
	AnimationClipLogic::LoadSheets(Runtime, Runtime.Field(Self, FieldId::ManaHeroAnimationClip));
}

void ManaHeroLogic::LevelUp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::AddLevelUpEffect(Runtime, Self);
	HeroActorLogic::ResetResource(Runtime, Self);
}

void ManaHeroLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 5 || ActionId == 6 || ActionId == 7 || ActionId == 8 || ActionId == 9 || ActionId == 10 ||
		ActionId == 11)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
		return;
	}
	else
	{
		CombatantLogic::OnActionFinished(Runtime, Self);
		return;
	}
}

bool ManaHeroLogic::OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::OnDamage(Runtime, Self, Attacker, Damage);
	CombatantLogic::SpawnHitEffect(Runtime, Attacker);
	return false;
}

void ManaHeroLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ShardOffsetX = 0;
	GameValue IceBurstOffsetX = 0;

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 2:
		{
			if (FrameIndex != 1)
			{
				return;
			}

			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::WitchAction2FacingOffset
				: AttackRules::WitchAction2FacingOffset;
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation =
				IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::WitchAction2ElevationOffset);
			HeroActorLogic::ProcessHit(Runtime,
				Self,
				HeroActorLogic::BuildPhysicalHit(Runtime,
					Self,
					HitX,
					ScreenY,
					HitElevation,
					AttackRules::WitchAction2HalfWidth,
					AttackRules::WitchAction2LaneRadius,
					AttackRules::WitchAction2VerticalRadius,
					CombatantLogic::ScaleByPercent(Runtime, Self, AttackRules::WitchAction2Percent),
					AttackRules::WitchAction2Knockback,
					0,
					AttackRules::WitchAction2ReactionTicks,
					0));
			return;
		}
		case 5:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0 ? 20 : -20;
			const GameValue AdjustedScreenX = IntMath::Add(ScreenX, Transform);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue FireSpell = Runtime.New(Kind::FireSpell);
			const GameValue FacingAngle = BattleSpriteLogic::FacingAngle(Runtime, Self);
			// Keep one shot on the casting lane even when the rest of the volley spreads out.
			const bool First =
				Runtime.Field(Self, FieldId::ManaHeroCastStep) == Runtime.Effect(SkillEffects::FireballShots) - 1;
			const GameValue Spread = First
				? 0
				: GameRandomLogic::NextInRange(
					  Runtime, RandomRanges::WitchAction5ScreenXMinimum, RandomRanges::WitchAction5ScreenXMaximum);
			FireSpellLogic::SpawnFireSpell(Runtime, FireSpell, Self, AdjustedScreenX, ScreenY, FacingAngle + Spread);
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, FireSpell);
			const GameValue ParentGroup2 = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue ActorEffect = Runtime.New(Kind::ActorEffect);
			const GameValue Text = Runtime.Intern(GameResource::AssetFSJNH1BZXma);
			const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue Transform2 = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0 ? 18 : -18;
			const GameValue AdjustedScreenX2 = IntMath::Add(WidgetScreenX2, Transform2);
			ActorEffectLogic::SpawnActorEffect(Runtime,
				ActorEffect,
				Self,
				Text,
				AdjustedScreenX2,
				IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Self), AttackRules::WitchAction5ScreenYInset),
				0,
				0,
				0);
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup2, ActorEffect);

			if (Runtime.Field(Self, FieldId::ManaHeroCastStep) <= 0)
			{
				return;
			}

			AnimatedSpriteLogic::SeekFrame(Runtime, Self, 0);
			Runtime.Field(Self, FieldId::ManaHeroCastStep) =
				IntMath::Subtract(Runtime.Field(Self, FieldId::ManaHeroCastStep), 1);
			return;
		}
		case 6:
		{
			if (FrameIndex != 3)
			{
				return;
			}

			GameValue Index = 0;

			while (Index < Runtime.Effect(SkillEffects::LavaWaves))
			{
				const GameValue CopyEnemies =
					CombatLogic::CopyEnemies(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
				GameValue Index2 = 0;

				while (Index2 < 8)
				{
					const GameValue BurstAngle = IntMath::Multiply(Index2, 45);
					const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
					const GameValue BurstRadiusX =
						IntMath::Multiply(AttackRules::WitchFireRingSpacing, IntMath::Add(Index, 1));
					const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
						IntMath::ShiftRight(
							IntMath::Multiply(BurstRadiusX, GameRandomLogic::Cosine(Runtime, BurstAngle)), 10));
					const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
					const GameValue BurstRadiusY =
						IntMath::Multiply(AttackRules::WitchFireRingSpacing, IntMath::Add(Index, 1));
					const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
						IntMath::ShiftRight(
							IntMath::Multiply(BurstRadiusY, GameRandomLogic::Sine(Runtime, BurstAngle)), 11));
					const GameValue FireBlast = Runtime.New(Kind::FireBlast);
					FireBlastLogic::SpawnFireBlast(
						Runtime, FireBlast, Self, CopyEnemies, AdjustedScreenX, AdjustedScreenY);
					BattleSpriteLogic::SetHitFlashTicks(
						Runtime, FireBlast, IntMath::Multiply(Index, Timing::FireBlastSpacingTicks));
					BattleSpriteLogic::SetRemainingTicks(
						Runtime, FireBlast, IntMath::Multiply(Index, Timing::FireBlastSpacingTicks));
					Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), FireBlast);
					Index2 = IntMath::Add(Index2, 1);
				}

				Index = IntMath::Add(Index, 1);
			}

			return;
		}
		case 7:
		{
			if (FrameIndex != 3)
			{
				return;
			}

			GameValue Index = 0;

			while (Index < Runtime.Effect(SkillEffects::FrostShots))
			{
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);

				if (AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0)
				{
					ShardOffsetX = IntMath::Multiply(Index, AttackRules::WitchIceShardSpacing);
				}
				else
				{
					ShardOffsetX = IntMath::Multiply(IntMath::Subtract(0, Index), AttackRules::WitchIceShardSpacing);
				}

				const GameValue Index2 = IntMath::Add(ScreenX, ShardOffsetX);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue IceShard = Runtime.New(Kind::IceShard);
				IceShardLogic::SpawnIceShard(
					Runtime, IceShard, Self, Index2, ScreenY, AnimatedSpriteLogic::GetTransform(Runtime, Self));
				BattleSpriteLogic::SetHitFlashTicks(
					Runtime, IceShard, IntMath::Multiply(Index, Timing::IceShardSpacingTicks));
				BattleSpriteLogic::SetRemainingTicks(
					Runtime, IceShard, IntMath::Multiply(Index, Timing::IceShardSpacingTicks));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), IceShard);
				Index = IntMath::Add(Index, 1);
			}

			return;
		}
		case 8:
		{
			if (FrameIndex != 5)
			{
				return;
			}

			GameValue Index = 0;

			while (Index < Runtime.Effect(SkillEffects::FrostSpikes))
			{
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);

				if (AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0)
				{
					IceBurstOffsetX = IntMath::Multiply(Index, AttackRules::WitchIceBurstSpacing);
				}
				else
				{
					IceBurstOffsetX = IntMath::Multiply(IntMath::Subtract(0, Index), AttackRules::WitchIceBurstSpacing);
				}

				const GameValue Index2 = IntMath::Add(ScreenX, IceBurstOffsetX);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue IceBurst = Runtime.New(Kind::IceBurst);
				const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
					GameRandomLogic::NextInRange(
						Runtime, RandomRanges::WitchAction8ScreenYMinimum, RandomRanges::WitchAction8ScreenYMaximum));
				IceBurstLogic::SpawnIceBurst(
					Runtime, IceBurst, Self, Index2, AdjustedScreenY, AnimatedSpriteLogic::GetTransform(Runtime, Self));
				BattleSpriteLogic::SetHitFlashTicks(
					Runtime, IceBurst, IntMath::Multiply(Index, Timing::IceBurstSpacingTicks));
				BattleSpriteLogic::SetRemainingTicks(
					Runtime, IceBurst, IntMath::Multiply(Index, Timing::IceBurstSpacingTicks));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), IceBurst);
				Index = IntMath::Add(Index, 1);
			}

			return;
		}
		case 9:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue InitialAngle = GameRandomLogic::NextBelow(Runtime, RandomRanges::WitchAction9ExclusiveMax);
			GameValue Index = 0;

			while (Index < Runtime.Effect(SkillEffects::StaticOrbs))
			{
				const GameValue IceProjectile = Runtime.New(Kind::IceProjectile);
				const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				IceProjectileLogic::SpawnIceProjectile(Runtime,
					IceProjectile,
					Self,
					ScreenX,
					ScreenY,
					IntMath::Add(InitialAngle, Index * 360 / Runtime.Effect(SkillEffects::StaticOrbs)));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), IceProjectile);
				Index = IntMath::Add(Index, 1);
			}

			return;
		}
		case 10:
		{
			if (FrameIndex != 5)
			{
				return;
			}

			const GameValue BossFlame = Runtime.New(Kind::BossFlame);
			BossFlameLogic::SpawnBossFlame(Runtime, BossFlame, Self, Runtime.Effect(SkillEffects::StormBolts) - 1);
			Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), BossFlame);
			return;
		}
		case 11:
		{
			if (FrameIndex != 9)
			{
				return;
			}

			const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0 ? 135 : 45;

			const GameValue Arena = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue Enemies = Runtime.Field(Arena, FieldId::BattlefieldEnemies);
			const GameValue Width = std::max<GameValue>(1, WidgetLogic::Width(Runtime, Arena));
			const GameValue Height = std::max<GameValue>(1, WidgetLogic::Height(Runtime, Arena));
			std::vector<GameValue> Targets;

			for (GameValue Index = 0; Index < Runtime.Length(Enemies); ++Index)
			{
				const GameValue Enemy = Runtime.At(Enemies, Index);

				if (Behavior::CombatantCanBeHit(Runtime, Enemy))
				{
					Targets.push_back(Enemy);
				}
			}

			for (GameValue Index = 0; Index < Runtime.Effect(SkillEffects::MeteorCount); Index = IntMath::Add(Index, 1))
			{
				const GameValue MeteorSpell = Runtime.New(Kind::MeteorSpell);
				GameValue X = 0;
				GameValue Y = 0;

				if (Targets.empty())
				{
					X = GameRandomLogic::NextBelow(Runtime, Width);
					Y = GameRandomLogic::NextBelow(Runtime, Height);
				}
				else
				{
					const GameValue Target = Targets[Index % Targets.size()];
					X = Behavior::WidgetScreenX(Runtime, Target);
					Y = Behavior::WidgetScreenY(Runtime, Target);

					if (size_t(Index) >= Targets.size())
					{
						X += GameRandomLogic::NextInRange(Runtime,
							RandomRanges::WitchAction11ScreenXMinimum,
							RandomRanges::WitchAction11ScreenXMaximum);
						Y += GameRandomLogic::NextInRange(Runtime,
							RandomRanges::WitchAction11ScreenXMinimumStep2,
							RandomRanges::WitchAction11ScreenXMaximumStep2);
					}
				}

				MeteorSpellLogic::SpawnMeteorSpell(Runtime,
					MeteorSpell,
					Self,
					std::clamp(X, GameValue(0), Width - 1),
					std::clamp(Y, GameValue(0), Height - 1),
					Transform);
				BattleSpriteLogic::SetHitFlashTicks(
					Runtime, MeteorSpell, IntMath::Multiply(Index, Timing::MeteorSpellSpacingTicks));
				BattleSpriteLogic::SetRemainingTicks(
					Runtime, MeteorSpell, IntMath::Multiply(Index, Timing::MeteorSpellSpacingTicks));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), MeteorSpell);
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue ManaHeroLogic::ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::ManaHeroSkillActive) != 0)
	{
		const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
		const GameValue ActorEffect = Runtime.New(Kind::ActorEffect);
		const GameValue Text = Runtime.Intern(GameResource::AssetFSJNL2Xma);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		ActorEffectLogic::SpawnActorEffect(
			Runtime, ActorEffect, Self, Text, ScreenX, ScreenY, 0, 0, AnimatedSpriteLogic::GetTransform(Runtime, Self));
		Behavior::WidgetGroupAddChild(Runtime, ParentGroup, ActorEffect);
	}

	return HeroActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
}

GameValue ManaHeroLogic::RecoveryPerTick(Engine& Runtime, GameValue Stats)
{
	const GameValue Override = Runtime.RecoveryOverride(2);

	if (Override >= 0)
	{
		return Override;
	}

	const GameValue ManaRecovery = IntMath::Add(CombatRules::WitchBaseRecovery,
		IntMath::Multiply(HeroStatsLogic::ThirdAttribute(Runtime, Stats), CombatRules::WitchRecoveryPerIntellect));

	if (HeroSkillLogic::GetLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 3)) > 0)
	{
		return GameRandomLogic::Scale(Runtime,
			IntMath::Add(100, HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 3), 0)),
			100,
			ManaRecovery);
	}

	return ManaRecovery;
}

void ManaHeroLogic::RefreshSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
	{
		case 27:
		{
			Runtime.Field(Self, FieldId::ManaHeroSkillActive) = 0;
			return;
		}
		default:
		{
			return;
		}
	}
}

void ManaHeroLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::Tick(Runtime, Self);
	HeroActorLogic::RestoreResource(Runtime, Self, RecoveryPerTick(Runtime, HeroActorLogic::GetStats(Runtime, Self)));
}

void ManaHeroLogic::UseSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill) < 0)
	{
		return;
	}

	if (HeroActorLogic::GetSkillState(Runtime, Self) > 0)
	{
		return;
	}

	const GameValue ScaledSkillValue =
		Runtime.Options().FreeSkills ? 0 : HeroSkillLogic::ScaledSkillValue(Runtime, HeroSkill);

	if (LongMath::Compare(HeroActorLogic::GetResource(Runtime, Self), ScaledSkillValue) < 0)
	{
		const GameValue EffectLayer = CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
		const GameValue FloatingLabel = Runtime.New(Kind::FloatingLabel);
		const GameValue Text = Runtime.Intern(GameText::ManaHeroUseSkillLine1);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
			GameRandomLogic::NextInRange(
				Runtime, RandomRanges::WitchUseSkillScreenXMinimum, RandomRanges::WitchUseSkillScreenXMaximum));
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue AdjustedScreenY = IntMath::Subtract(
			IntMath::Add(ScreenY,
				GameRandomLogic::NextInRange(
					Runtime, RandomRanges::WitchUseSkillScreenYMinimum, RandomRanges::WitchUseSkillScreenYMaximum)),
			AttackRules::WitchUseSkillScreenYInset);
		FloatingLabelLogic::ShowDefaultFloatingText(Runtime,
			FloatingLabel,
			Text,
			AdjustedScreenX,
			AdjustedScreenY,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::WitchUseSkillScreenXMinimumStep2,
				RandomRanges::WitchUseSkillScreenXMaximumStep2));
		Behavior::WidgetGroupAddChild(Runtime, EffectLayer, FloatingLabel);
		return;
	}

	if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
	{
		return;
	}

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 0 || ActionId == 1 || ActionId == 2)
	{
		switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
		{
			case 20:
			{
				Runtime.Field(Self, FieldId::ManaHeroCastStep) = Runtime.Effect(SkillEffects::FireballShots) - 1;
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
				break;
			}
			case 21:
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 6);
				break;
			}
			case 24:
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 7);
				break;
			}
			case 25:
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 8);
				break;
			}
			case 26:
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 9);
				break;
			}
			case 28:
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 10);
				break;
			}
			case 29:
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 11);
				break;
			}
			default:
			{
				break;
			}
		}

		HeroActorLogic::SpendResource(Runtime, Self, ScaledSkillValue);
		return;
	}

	return;
}

void RageHeroLogic::AssignSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
	{
		case 6:
		{
			const GameValue EnemyLayer =
				CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, Runtime.Field(Self, FieldId::RageHeroFireWave));
			const GameValue FireWave = Runtime.Field(Self, FieldId::RageHeroFireWave);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			WidgetLogic::MoveTo(Runtime, FireWave, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
			return;
		}
		case 7:
		{
			const GameValue EnemyLayer =
				CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, Runtime.Field(Self, FieldId::RageHeroFireTrail));
			const GameValue FireTrail = Runtime.Field(Self, FieldId::RageHeroFireTrail);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			WidgetLogic::MoveTo(Runtime, FireTrail, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
			return;
		}
		case 8:
		{
			Runtime.Field(Self, FieldId::RageHeroSkillActive) = 1;
			const GameValue EnemyLayer =
				CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, Runtime.Field(Self, FieldId::RageHeroFireBurst));
			const GameValue FireBurst = Runtime.Field(Self, FieldId::RageHeroFireBurst);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			WidgetLogic::MoveTo(Runtime, FireBurst, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
			HeroStatsLogic::Recalculate(Runtime, SaveGameLogic::CurrentHero(Runtime));
			return;
		}
		default:
		{
			return;
		}
	}
}

bool RageHeroLogic::CanBeKnockedBack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 8:
		{
			return false;
		}
		case 9:
		{
			return false;
		}
		case 10:
		{
			return false;
		}
		case 11:
		{
			return false;
		}
		case 12:
		{
			return false;
		}
		case 13:
		{
			return false;
		}
		case 14:
		{
			return false;
		}
		case 15:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanBeKnockedBack(Runtime, Self);
		}
	}
}

bool RageHeroLogic::CanBeLaunched(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 8:
		{
			return false;
		}
		case 9:
		{
			return false;
		}
		case 10:
		{
			return false;
		}
		case 11:
		{
			return false;
		}
		case 12:
		{
			return false;
		}
		case 13:
		{
			return false;
		}
		case 14:
		{
			return false;
		}
		case 15:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanBeLaunched(Runtime, Self);
		}
	}
}

bool RageHeroLogic::CanReactToHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedSpriteLogic::GetAction(Runtime, Self)))
	{
		case 8:
		{
			return false;
		}
		case 9:
		{
			return false;
		}
		case 10:
		{
			return false;
		}
		case 11:
		{
			return false;
		}
		case 12:
		{
			return false;
		}
		case 13:
		{
			return false;
		}
		case 14:
		{
			return false;
		}
		case 15:
		{
			return false;
		}
		default:
		{
			return CombatantLogic::CanReactToHit(Runtime, Self);
		}
	}
}

void RageHeroLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawArmedHero(Scope,
		Self,
		Context,
		Runtime.Field(Self, FieldId::RageHeroSkillFrames),
		Runtime.Field(Self, FieldId::RageHeroAnimationClip));
}

GameValue RageHeroLogic::FireResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FireResistance = HeroActorLogic::FireResistance(Runtime, Self);

	GameValue FireResistanceBonus = 0;

	if (Runtime.Field(Self, FieldId::RageHeroSkillActive) != 0)
	{
		FireResistanceBonus =
			IntMath::Multiply(HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 8), 0), 100);
	}
	else
	{
		FireResistanceBonus = 0;
	}

	return LongMath::Add(FireResistance, FireResistanceBonus);
}

GameValue RageHeroLogic::HorizontalBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 1;
}

GameValue RageHeroLogic::IceResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue IceResistance = HeroActorLogic::IceResistance(Runtime, Self);

	GameValue IceResistanceBonus = 0;

	if (Runtime.Field(Self, FieldId::RageHeroSkillActive) != 0)
	{
		IceResistanceBonus =
			IntMath::Multiply(HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 8), 0), 100);
	}
	else
	{
		IceResistanceBonus = 0;
	}

	return LongMath::Add(IceResistance, IceResistanceBonus);
}

void RageHeroLogic::InitializeKnight(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::InitializeHeroActorState(Runtime, Self, Combat, Runtime.Intern(GameResource::AssetN111Xma));
	const GameValue SkillFrames = Runtime.Array(Kind::ArrayOfObject, 36);
	Runtime.FillRows(SkillFrames, 0, Kind::ArrayOfByte, GameTables::KnightWeaponSockets);
	Runtime.Field(Self, FieldId::RageHeroSkillFrames) = SkillFrames;
	Runtime.Field(Self, FieldId::RageHeroActionStep) = 0;
	HeroActorLogic::SetActiveHero(Runtime, Self);
	Runtime.Field(Self, FieldId::RageHeroAnimationClip) =
		AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJ1Xma));
	AnimationClipLogic::LoadSheets(Runtime, Runtime.Field(Self, FieldId::RageHeroAnimationClip));
	const GameValue FireWave = Runtime.New(Kind::FireWave);
	FireWaveLogic::SpawnFireWave(Runtime, FireWave, Self);
	Runtime.Field(Self, FieldId::RageHeroFireWave) = FireWave;
	const GameValue FireTrail = Runtime.New(Kind::FireTrail);
	FireTrailLogic::SpawnFireTrail(Runtime, FireTrail, Self);
	Runtime.Field(Self, FieldId::RageHeroFireTrail) = FireTrail;
	const GameValue FireBurst = Runtime.New(Kind::FireBurst);
	FireBurstLogic::SpawnFireBurst(Runtime, FireBurst, Self);
	Runtime.Field(Self, FieldId::RageHeroFireBurst) = FireBurst;
}

GameValue RageHeroLogic::LightningResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LightningResistance = HeroActorLogic::LightningResistance(Runtime, Self);

	GameValue LightningResistanceBonus = 0;

	if (Runtime.Field(Self, FieldId::RageHeroSkillActive) != 0)
	{
		LightningResistanceBonus =
			IntMath::Multiply(HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 8), 0), 100);
	}
	else
	{
		LightningResistanceBonus = 0;
	}

	return LongMath::Add(LightningResistance, LightningResistanceBonus);
}

void RageHeroLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 5 || ActionId == 6 || ActionId == 8 || ActionId == 10)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
		return;
	}
	else if (ActionId == 13 || ActionId == 14 || ActionId == 15)
	{
		if (Runtime.Field(Self, FieldId::RageHeroActionStep) <= 0)
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 12);
			return;
		}

		Runtime.Field(Self, FieldId::RageHeroActionStep) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::RageHeroActionStep), 1);
		const GameValue RepeatRoll = GameRandomLogic::NextBelow(Runtime, RandomRanges::KnightAction15EndExclusiveMax);

		if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 13)
		{
			if (RepeatRoll != 0)
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 15);
				return;
			}
		}
		else
		{
			if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 14)
			{
				if (RepeatRoll == 0)
				{
					Behavior::AnimatedSpriteStartAction(Runtime, Self, 13);
					return;
				}

				Behavior::AnimatedSpriteStartAction(Runtime, Self, 15);
				return;
			}

			if (AnimatedSpriteLogic::GetAction(Runtime, Self) != 15)
			{
				return;
			}

			if (RepeatRoll == 0)
			{
				Behavior::AnimatedSpriteStartAction(Runtime, Self, 13);
				return;
			}
		}

		Behavior::AnimatedSpriteStartAction(Runtime, Self, 14);
		return;
	}

	switch (ActionId)
	{
		case 7:
		{
			if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
			{
				return;
			}

			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			return;
		}
		case 9:
		{
			if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
			{
				return;
			}

			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			return;
		}
		case 11:
		{
			const GameValue FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) != 0;
			const GameValue PushStrength = AttackRules::KnightFinisherKnockback;
			const GameValue PushAngle = FacingLeft == 0 ? 0 : 180;
			CombatantLogic::ApplyKnockback(Runtime, Self, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
			Behavior::AnimatedSpriteStartAction(Runtime,
				Self,
				IntMath::Add(13, GameRandomLogic::NextBelow(Runtime, RandomRanges::KnightAction11EndExclusiveMax)));
			return;
		}
		case 12:
		{
			Behavior::AnimatedSpriteStartAction(Runtime, Self, 0);
			return;
		}
		default:
		{
			CombatantLogic::OnActionFinished(Runtime, Self);
			return;
		}
	}
}

bool RageHeroLogic::OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::OnDamage(Runtime, Self, Attacker, Damage);
	const GameValue Override = Runtime.RecoveryOverride(0);
	const GameValue RageGain = Override < 0 ? CombatRules::KnightRagePerHit : Override;

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 2 || ActionId == 5 || ActionId == 6)
	{
		BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::KnightOnDamageHitFlashTicks);

		if ((HeroSkillLogic::EffectiveLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 7)) > 0) &&
			(GameRandomLogic::NextBelow(Runtime, CombatUnits::Percent) < Runtime.Effect(SkillEffects::CommandChance)))
		{
			const GameValue HitTest = HeroActorLogic::BuildPhysicalHit(Runtime,
				Self,
				0,
				0,
				0,
				0,
				0,
				0,
				GameRandomLogic::ScaleLong(Runtime,
					HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 7), 0),
					100,
					Damage),
				0,
				0,
				0,
				0);
			Behavior::CombatantReceiveHit(Runtime, Attacker, Self, HitTest);
		}

		HeroActorLogic::RestoreResource(Runtime, Self, RageGain);
	}
	else
	{
		switch (ActionId)
		{
			case 7:
			{
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::KnightOnDamageHitFlashTicksStep2);
				HeroActorLogic::RestoreResource(Runtime, Self, RageGain);
				break;
			}
			case 8:
			{
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::KnightOnDamageHitFlashTicks);
				break;
			}
			case 9:
			{
				BattleSpriteLogic::SetHitFlashTicks(Runtime, Self, AttackRules::KnightOnDamageHitFlashTicksStep2);
				break;
			}
			default:
			{
				break;
			}
		}
	}

	CombatantLogic::SpawnHitEffect(Runtime, Attacker);
	return false;
}

void RageHeroLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 13 || ActionId == 14 || ActionId == 15)
	{
		if (FrameIndex == 0)
		{
			return;
		}

		if (FrameIndex != 1)
		{
			return;
		}

		GameValue ImpactVariant = 0;

		if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 14)
		{
			ImpactVariant = 2;
		}
		else
		{
			if (AnimatedSpriteLogic::GetAction(Runtime, Self) == 15)
			{
				ImpactVariant = 3;
			}
		}

		const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
		const GameValue ImpactTrail = Runtime.New(Kind::ImpactTrail);
		ImpactTrailLogic::SpawnImpactTrail(
			Runtime, ImpactTrail, Self, ImpactVariant, AnimatedSpriteLogic::GetTransform(Runtime, Self));
		Behavior::WidgetGroupAddChild(Runtime, ParentGroup, ImpactTrail);
		const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
			? -AttackRules::KnightAction15FacingOffset
			: AttackRules::KnightAction15FacingOffset;
		const GameValue HeroSkillValue =
			HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 9), 0);
		const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		const GameValue HitElevation =
			IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::KnightAction15ElevationOffset);
		HeroActorLogic::ProcessHit(Runtime,
			Self,
			HeroActorLogic::BuildPhysicalHit(Runtime,
				Self,
				HitX,
				ScreenY,
				HitElevation,
				AttackRules::KnightAction15HalfWidth,
				AttackRules::KnightAction15LaneRadius,
				AttackRules::KnightAction15VerticalRadius,
				CombatantLogic::ScaleByPercent(Runtime, Self, HeroSkillValue),
				0,
				0,
				AttackRules::KnightAction15ReactionTicks,
				0));
		SceneLogic::StartShake(Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::RageHeroAction15, 0);
		return;
	}

	switch (ActionId)
	{
		case 2:
		{
			if (FrameIndex != 1)
			{
				return;
			}

			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
			SlashEffectLogic::SpawnBasicSlash(
				Runtime, SlashEffect, Self, 0, AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::KnightAction2FacingOffset
				: AttackRules::KnightAction2FacingOffset;
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation =
				IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::KnightAction2ElevationOffset);
			HeroActorLogic::ProcessHit(Runtime,
				Self,
				HeroActorLogic::BuildPhysicalHit(Runtime,
					Self,
					HitX,
					ScreenY,
					HitElevation,
					AttackRules::KnightAction2HalfWidth,
					AttackRules::KnightAction2LaneRadius,
					AttackRules::KnightAction2VerticalRadius,
					CombatantLogic::ScaleByPercent(Runtime, Self, AttackRules::KnightAction2Percent),
					AttackRules::KnightAction2Knockback,
					0,
					AttackRules::KnightAction2ReactionTicks,
					0));
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
				const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
				SlashEffectLogic::SpawnBasicSlash(
					Runtime, SlashEffect, Self, 1, AnimatedSpriteLogic::GetTransform(Runtime, Self));
				Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
				return;
			}

			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue ParentGroup2 = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue SlashEffect2 = Runtime.New(Kind::SlashEffect);
			SlashEffectLogic::SpawnBasicSlash(
				Runtime, SlashEffect2, Self, 2, AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup2, SlashEffect2);
			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::KnightAction5FacingOffset
				: AttackRules::KnightAction5FacingOffset;
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation =
				IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::KnightAction5ElevationOffset);
			HeroActorLogic::ProcessHit(Runtime,
				Self,
				HeroActorLogic::BuildPhysicalHit(Runtime,
					Self,
					HitX,
					ScreenY,
					HitElevation,
					AttackRules::KnightAction5HalfWidth,
					AttackRules::KnightAction5LaneRadius,
					AttackRules::KnightAction5VerticalRadius,
					CombatantLogic::ScaleByPercent(Runtime, Self, AttackRules::KnightAction5Percent),
					AttackRules::KnightAction5Knockback,
					0,
					AttackRules::KnightAction5ReactionTicks,
					0));
			return;
		}
		case 6:
		{
			if (FrameIndex != 1)
			{
				return;
			}

			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
			SlashEffectLogic::SpawnBasicSlash(
				Runtime, SlashEffect, Self, 3, AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::KnightAction6FacingOffset
				: AttackRules::KnightAction6FacingOffset;
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HitElevation =
				IntMath::Add(BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::KnightAction6ElevationOffset);
			HeroActorLogic::ProcessHit(Runtime,
				Self,
				HeroActorLogic::BuildPhysicalHit(Runtime,
					Self,
					HitX,
					ScreenY,
					HitElevation,
					AttackRules::KnightAction6HalfWidth,
					AttackRules::KnightAction6LaneRadius,
					AttackRules::KnightAction6VerticalRadius,
					CombatantLogic::ScaleByPercent(Runtime, Self, AttackRules::KnightAction6Percent),
					AttackRules::KnightAction6Knockback,
					AttackRules::KnightAction6LaunchSpeed,
					AttackRules::KnightAction6ReactionTicks,
					0));
			return;
		}
		case 7:
		{
			if (FrameIndex == 1)
			{
				const GameValue FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) != 0;
				const GameValue PushStrength = 4;
				const GameValue PushAngle = FacingLeft == 0 ? 0 : 180;
				CombatantLogic::ApplyKnockback(
					Runtime, Self, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
				CombatantLogic::ApplyLaunch(
					Runtime, Self, AttackRules::KnightAction7VerticalSpeed, AttackRules::KnightAction7Gravity);
				return;
			}

			if (FrameIndex != 4)
			{
				if (FrameIndex != 6)
				{
					return;
				}

				SceneLogic::StartShake(
					Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::RageHeroAction7, 1);
				return;
			}

			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
			SlashEffectLogic::SpawnBasicSlash(
				Runtime, SlashEffect, Self, 4, AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
			const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
				? -AttackRules::KnightAction7FacingOffset
				: AttackRules::KnightAction7FacingOffset;
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			// Stretch the single downswing hit to the ground while keeping its upper edge at sword height.
			const GameValue Elevation = BattleSpriteLogic::GetElevation(Runtime, Self);
			const GameValue HitElevation = AttackRules::KnightAction7ElevationOffset + Elevation / 2;
			const GameValue VerticalRadius = AttackRules::KnightAction7VerticalRadius + (Elevation + 1) / 2;
			HeroActorLogic::ProcessHit(Runtime,
				Self,
				HeroActorLogic::BuildPhysicalHit(Runtime,
					Self,
					HitX,
					ScreenY,
					HitElevation,
					AttackRules::KnightAction7HalfWidth,
					AttackRules::KnightAction7LaneRadius,
					VerticalRadius,
					CombatantLogic::ScaleByPercent(Runtime, Self, AttackRules::KnightAction7Percent),
					AttackRules::KnightAction7Knockback,
					AttackRules::KnightAction7LaunchSpeed,
					AttackRules::KnightAction7ReactionTicks,
					0));
			return;
		}
		case 8:
		{
			const int FrameNumber = int(FrameIndex);

			if (FrameNumber == 3 || FrameNumber == 6 || FrameNumber == 9)
			{
				const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
					? -AttackRules::KnightAction9FacingOffset
					: AttackRules::KnightAction9FacingOffset;
				const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
				const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue HitElevation = IntMath::Add(
					BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::KnightAction9ElevationOffset);
				const GameValue ScaleByPercent =
					CombatantLogic::ScaleByPercent(Runtime, Self, Runtime.Effect(SkillEffects::ChargeDamage));
				// Distribute the configured number of thrusts over the three authored contact frames.
				const int Thrusts = Runtime.Effect(SkillEffects::ChargeHits);
				const int Phase = int(FrameIndex / 3) - 1;
				const int Strikes = Thrusts / 3 + (Phase < Thrusts % 3 ? 1 : 0);

				for (int Strike = 0; Strike < Strikes; ++Strike)
				{
					HeroActorLogic::ProcessHit(Runtime,
						Self,
						HeroActorLogic::BuildPhysicalHit(Runtime,
							Self,
							HitX,
							ScreenY,
							HitElevation,
							AttackRules::KnightAction9HalfWidth,
							AttackRules::KnightAction9LaneRadius,
							AttackRules::KnightAction9VerticalRadius,
							ScaleByPercent,
							IntMath::Subtract(11, FrameIndex),
							0,
							AttackRules::KnightAction9ReactionTicks,
							0));
				}

				return;
			}

			switch (FrameNumber)
			{
				case 1:
				{
					const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
					const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
					SlashEffectLogic::SpawnBasicSlash(
						Runtime, SlashEffect, Self, 1, AnimatedSpriteLogic::GetTransform(Runtime, Self));
					Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
					return;
				}
				case 2:
				{
					const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
					const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
					SlashEffectLogic::SpawnDirectionalSlash(Runtime,
						SlashEffect,
						Self,
						AttackRules::KnightSlashOffsetY,
						6,
						AnimatedSpriteLogic::GetTransform(Runtime, Self));
					Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
					const GameValue FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) != 0;
					const GameValue PushStrength = 12;
					const GameValue PushAngle = FacingLeft == 0 ? 0 : 180;
					CombatantLogic::ApplyKnockback(
						Runtime, Self, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
					return;
				}
				case 13:
				{
					SceneLogic::StartShake(
						Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::RageHeroAction13, 1);
					const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
					const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
					SlashEffectLogic::SpawnBasicSlash(
						Runtime, SlashEffect, Self, 3, AnimatedSpriteLogic::GetTransform(Runtime, Self));
					Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
					const GameValue FacingOffsetX = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 2
						? -AttackRules::KnightAction13FacingOffset
						: AttackRules::KnightAction13FacingOffset;
					const GameValue HeroSkillValue =
						HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 0), 0);
					const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), FacingOffsetX);
					const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
					const GameValue HitElevation = IntMath::Add(
						BattleSpriteLogic::GetElevation(Runtime, Self), AttackRules::KnightAction13ElevationOffset);
					HeroActorLogic::ProcessHit(Runtime,
						Self,
						HeroActorLogic::BuildPhysicalHit(Runtime,
							Self,
							HitX,
							ScreenY,
							HitElevation,
							AttackRules::KnightAction13HalfWidth,
							AttackRules::KnightAction13LaneRadius,
							AttackRules::KnightAction13VerticalRadius,
							CombatantLogic::ScaleByPercent(Runtime, Self, HeroSkillValue),
							AttackRules::KnightAction13Knockback,
							AttackRules::KnightAction13LaunchSpeed,
							AttackRules::KnightAction13ReactionTicks,
							0));
					return;
				}
				default:
				{
					return;
				}
			}
		}
		case 9:
		{
			switch (int(FrameIndex))
			{
				case 1:
				{
					const GameValue FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) != 0;
					const GameValue PushStrength = 8;
					const GameValue PushAngle = FacingLeft == 0 ? 0 : 180;
					CombatantLogic::ApplyKnockback(
						Runtime, Self, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
					CombatantLogic::ApplyLaunch(
						Runtime, Self, AttackRules::KnightAction1VerticalSpeed, AttackRules::KnightAction1Gravity);
					return;
				}
				case 7:
				{
					const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
					const GameValue SlashEffect = Runtime.New(Kind::SlashEffect);
					SlashEffectLogic::SpawnBasicSlash(
						Runtime, SlashEffect, Self, 4, AnimatedSpriteLogic::GetTransform(Runtime, Self));
					Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SlashEffect);
					return;
				}
				case 8:
				{
					const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0 ? 32 : -32;
					GameValue Index = 0;

					while (Index < 24)
					{
						const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
						const GameValue SmokeEffect = Runtime.New(Kind::SmokeEffect);
						const GameValue SmokeX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), Transform);
						const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
						const GameValue SmokeRadialSpeed = GameRandomLogic::NextInRange(
							Runtime, RandomRanges::KnightAction8Minimum, RandomRanges::KnightAction8Maximum);
						SmokeEffectLogic::SpawnGroundSmoke(Runtime,
							SmokeEffect,
							Self,
							SmokeX,
							ScreenY,
							SmokeRadialSpeed,
							IntMath::Multiply(Index, AttackRules::KnightGroundSmokeAngleStep));
						Behavior::WidgetGroupAddChild(Runtime, ParentGroup, SmokeEffect);
						Index = IntMath::Add(Index, 1);
					}

					SceneLogic::StartShake(
						Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::RageHeroAction8, 1);
					CombatantLogic::StopMotion(Runtime, Self);
					BattleSpriteLogic::SetElevation(Runtime, Self, 0);
					const GameValue HeroSkillValue =
						HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 1), 0);
					const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), Transform);
					const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
					HeroActorLogic::ProcessHit(Runtime,
						Self,
						OrderedCall(HeroActorLogic::BuildPhysicalHit,
							Runtime,
							{Self,
								HitX,
								WidgetScreenY2,
								AttackRules::KnightComboImpactCenterZ,
								AttackRules::KnightComboImpactHalfWidth,
								AttackRules::KnightComboImpactLaneRadius,
								AttackRules::KnightComboImpactVerticalRadius,
								CombatantLogic::ScaleByPercent(Runtime, Self, HeroSkillValue),
								0,
								AttackRules::KnightComboImpactLaunchSpeed,
								AttackRules::KnightComboImpactReactionTicks,
								Runtime.Effect(SkillEffects::SmashStun)}));
					return;
				}
				default:
				{
					return;
				}
			}
		}
		case 10:
		{
			if (FrameIndex != 3)
			{
				return;
			}

			const GameValue FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) != 0;
			const GameValue PushStrength = 4;
			const GameValue PushAngle = FacingLeft == 0 ? 0 : 180;
			CombatantLogic::ApplyKnockback(Runtime, Self, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue BladeWave = Runtime.New(Kind::BladeWave);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			BladeWaveLogic::SpawnBladeWave(
				Runtime, BladeWave, Self, ScreenX, ScreenY, AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, BladeWave);
			return;
		}
		case 12:
		{
			if (FrameIndex == 1)
			{
				if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
				{
					return;
				}

				const GameValue FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) != 0;
				const GameValue PushStrength = 4;
				const GameValue PushAngle = FacingLeft == 0 ? 0 : 180;
				CombatantLogic::ApplyKnockback(
					Runtime, Self, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
				CombatantLogic::ApplyLaunch(
					Runtime, Self, AttackRules::KnightAction12VerticalSpeed, AttackRules::KnightAction12Gravity);
				return;
			}

			if (FrameIndex != 4)
			{
				return;
			}

			const GameValue Transform = AnimatedSpriteLogic::GetTransform(Runtime, Self) == 0 ? 32 : -32;
			const GameValue ParentGroup = WidgetLogic::ParentGroup(Runtime, Self);
			const GameValue ImpactTrail = Runtime.New(Kind::ImpactTrail);
			ImpactTrailLogic::SpawnImpactTrail(
				Runtime, ImpactTrail, Self, 4, AnimatedSpriteLogic::GetTransform(Runtime, Self));
			Behavior::WidgetGroupAddChild(Runtime, ParentGroup, ImpactTrail);
			CombatantLogic::StopMotion(Runtime, Self);
			BattleSpriteLogic::SetElevation(Runtime, Self, 0);
			const GameValue HeroSkillValue =
				HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 9), 0);
			const GameValue HitX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), Transform);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			HeroActorLogic::ProcessHit(Runtime,
				Self,
				HeroActorLogic::BuildPhysicalHit(Runtime,
					Self,
					HitX,
					ScreenY,
					AttackRules::KnightAction12PhysicalHitCenterZ,
					AttackRules::KnightAction12HalfWidth,
					AttackRules::KnightAction12LaneRadius,
					AttackRules::KnightAction12VerticalRadius,
					CombatantLogic::ScaleByPercent(Runtime, Self, HeroSkillValue),
					0,
					AttackRules::KnightAction12LaunchSpeed,
					AttackRules::KnightAction12ReactionTicks,
					0));
			SceneLogic::StartShake(
				Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::RageHeroAction12, 1);

			for (GameValue Index = 0; Index < 16; Index = IntMath::Add(Index, 1))
			{
				const GameValue DebrisCenterX = IntMath::Add(Behavior::WidgetScreenX(Runtime, Self), Transform);
				const GameValue RockX = IntMath::Add(DebrisCenterX,
					GameRandomLogic::NextInRange(
						Runtime, RandomRanges::KnightAction12Minimum, RandomRanges::KnightAction12Maximum));
				const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
				const GameValue AdjustedScreenY = IntMath::Add(WidgetScreenY2,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::KnightAction12ScreenYMinimum,
						RandomRanges::KnightAction12ScreenYMaximum));

				for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue SmokeEffect = Runtime.New(Kind::SmokeEffect);
					SmokeEffectLogic::SpawnSmokeEffect(Runtime,
						SmokeEffect,
						Self,
						RockX,
						AdjustedScreenY,
						IntMath::Multiply(Index2, AttackRules::KnightSmokeElevationStep),
						0,
						0);
					BattleSpriteLogic::SetHitFlashTicks(Runtime, SmokeEffect, Index2);
					Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), SmokeEffect);
				}

				const GameValue RockEffect = Runtime.New(Kind::RockEffect);
				const GameValue RockOffsetX =
					GameRandomLogic::NextBelow(Runtime, RandomRanges::KnightAction12ExclusiveMax);
				const GameValue RandomIndex =
					GameRandomLogic::NextBelow(Runtime, RandomRanges::KnightAction12ExclusiveMaxStep2);
				RockEffectLogic::SpawnRockEffect(Runtime,
					RockEffect,
					Self,
					RockX,
					AdjustedScreenY,
					RockOffsetX,
					RandomIndex,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::KnightAction12ScreenYMinimumStep2,
						RandomRanges::KnightAction12ScreenYMaximumStep2));
				BattleSpriteLogic::SetHitFlashTicks(Runtime, RockEffect, IntMath::ShiftRight(Index, 1));
				Behavior::WidgetGroupAddChild(Runtime, WidgetLogic::ParentGroup(Runtime, Self), RockEffect);
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void RageHeroLogic::OnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatantLogic::OnMove(Runtime, Self, DeltaX, DeltaY);

	if (Runtime.Field(Self, FieldId::RageHeroFireTrail) != 0)
	{
		WidgetLogic::MoveTo(Runtime, Runtime.Field(Self, FieldId::RageHeroFireTrail), DeltaX, DeltaY);
	}

	if (Runtime.Field(Self, FieldId::RageHeroFireWave) != 0)
	{
		WidgetLogic::MoveTo(Runtime, Runtime.Field(Self, FieldId::RageHeroFireWave), DeltaX, DeltaY);
	}

	if (Runtime.Field(Self, FieldId::RageHeroFireBurst) == 0)
	{
		return;
	}

	WidgetLogic::MoveTo(Runtime, Runtime.Field(Self, FieldId::RageHeroFireBurst), DeltaX, DeltaY);
}

GameValue RageHeroLogic::ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::RestoreResource(Runtime, Self, CombatRules::KnightRageWhenHit);

	if (HeroSkillLogic::EffectiveLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 5)) > 0)
	{
		const GameValue ValueAtLevel =
			HeroSkillLogic::ValueAtLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 5), 0);
		const GameValue ScaleLong = GameRandomLogic::ScaleLong(
			Runtime, ValueAtLevel, 100, Behavior::HeroActorCalculateDamage(Runtime, Self, Hit));
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
		Behavior::CombatantReceiveHit(Runtime,
			Attacker,
			Self,
			HeroActorLogic::BuildPhysicalHit(Runtime,
				Self,
				ScreenX,
				ScreenY,
				BattleSpriteLogic::GetElevation(Runtime, Self),
				0,
				0,
				0,
				ScaleLong,
				0,
				0,
				0,
				0));
	}

	return HeroActorLogic::ReceiveHit(Runtime, Self, Attacker, Hit);
}

void RageHeroLogic::RefreshSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
	{
		case 6:
		{
			const GameValue EnemyLayer =
				CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			WidgetGroupLogic::RemoveChild(Runtime, EnemyLayer, Runtime.Field(Self, FieldId::RageHeroFireWave));
			return;
		}
		case 7:
		{
			const GameValue EnemyLayer =
				CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			WidgetGroupLogic::RemoveChild(Runtime, EnemyLayer, Runtime.Field(Self, FieldId::RageHeroFireTrail));
			return;
		}
		case 8:
		{
			Runtime.Field(Self, FieldId::RageHeroSkillActive) = 0;
			const GameValue EnemyLayer =
				CombatLogic::GetEnemyLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
			WidgetGroupLogic::RemoveChild(Runtime, EnemyLayer, Runtime.Field(Self, FieldId::RageHeroFireBurst));
			HeroStatsLogic::Recalculate(Runtime, SaveGameLogic::CurrentHero(Runtime));
			return;
		}
		default:
		{
			return;
		}
	}
}

void RageHeroLogic::StartAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroActorLogic::IsSkillReady(Runtime, Self) == 0)
	{
		return;
	}

	const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

	if (ActionId == 0 || ActionId == 1)
	{
		Behavior::AnimatedSpriteStartAction(Runtime, Self, 2);
		return;
	}

	switch (ActionId)
	{
		case 2:
		{
			if (AnimatedSpriteLogic::IsLastFrame(Runtime, Self) == 0)
			{
				return;
			}

			Behavior::AnimatedSpriteStartAction(Runtime, Self, 5);
			const GameValue FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) != 0;
			const GameValue PushStrength = 4;
			const GameValue PushAngle = FacingLeft == 0 ? 0 : 180;
			CombatantLogic::ApplyKnockback(Runtime, Self, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
			return;
		}
		case 5:
		{
			if (AnimatedSpriteLogic::IsLastFrame(Runtime, Self) == 0)
			{
				return;
			}

			Behavior::AnimatedSpriteStartAction(Runtime, Self, 6);
			const GameValue FacingLeft = AnimatedSpriteLogic::GetTransform(Runtime, Self) != 0;
			const GameValue PushStrength = 4;
			const GameValue PushAngle = FacingLeft == 0 ? 0 : 180;
			CombatantLogic::ApplyKnockback(Runtime, Self, PushStrength, PushAngle, CombatRules::KnockbackDeceleration);
			return;
		}
		case 6:
		{
			if (AnimatedSpriteLogic::IsLastFrame(Runtime, Self) == 0)
			{
				return;
			}

			Behavior::AnimatedSpriteStartAction(Runtime, Self, 7);
			return;
		}
		default:
		{
			return;
		}
	}
}

void RageHeroLogic::UseSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill) < 0)
	{
		return;
	}

	if (HeroActorLogic::GetSkillState(Runtime, Self) > 0)
	{
		return;
	}

	const GameValue ScaledSkillValue =
		Runtime.Options().FreeSkills ? 0 : HeroSkillLogic::ScaledSkillValue(Runtime, HeroSkill);

	if (LongMath::Compare(HeroActorLogic::GetResource(Runtime, Self), ScaledSkillValue) >= 0)
	{
		if (BattleSpriteLogic::GetElevation(Runtime, Self) > 0)
		{
			return;
		}

		const int ActionId = int(AnimatedSpriteLogic::GetAction(Runtime, Self));

		if (ActionId == 0 || ActionId == 1 || ActionId == 2 || ActionId == 5 || ActionId == 6 || ActionId == 7)
		{
			switch (int(HeroSkillLogic::GetSkillIndex(Runtime, HeroSkill)))
			{
				case 0:
				{
					Behavior::AnimatedSpriteStartAction(Runtime, Self, 8);
					break;
				}
				case 1:
				{
					Behavior::AnimatedSpriteStartAction(Runtime, Self, 9);
					break;
				}
				case 2:
				{
					Behavior::AnimatedSpriteStartAction(Runtime, Self, 10);
					break;
				}
				case 9:
				{
					Runtime.Field(Self, FieldId::RageHeroActionStep) = Runtime.Effect(SkillEffects::WhirlwindHits) - 1;
					Behavior::AnimatedSpriteStartAction(Runtime, Self, 11);
					break;
				}
				default:
				{
					break;
				}
			}

			HeroActorLogic::SpendResource(Runtime, Self, ScaledSkillValue);
			return;
		}

		return;
	}

	const GameValue EffectLayer = CombatLogic::GetEffectLayer(Runtime, BattleSpriteLogic::GetBattle(Runtime, Self));
	const GameValue FloatingLabel = Runtime.New(Kind::FloatingLabel);
	const GameValue Text = Runtime.Intern(GameText::RageHeroUseSkillLine1);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::KnightUseSkillScreenXMinimum, RandomRanges::KnightUseSkillScreenXMaximum));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Subtract(
		IntMath::Add(ScreenY,
			GameRandomLogic::NextInRange(
				Runtime, RandomRanges::KnightUseSkillScreenYMinimum, RandomRanges::KnightUseSkillScreenYMaximum)),
		AttackRules::KnightUseSkillScreenYInset);
	FloatingLabelLogic::ShowDefaultFloatingText(Runtime,
		FloatingLabel,
		Text,
		AdjustedScreenX,
		AdjustedScreenY,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::KnightUseSkillScreenXMinimumStep2, RandomRanges::KnightUseSkillScreenXMaximumStep2));
	Behavior::WidgetGroupAddChild(Runtime, EffectLayer, FloatingLabel);
}
