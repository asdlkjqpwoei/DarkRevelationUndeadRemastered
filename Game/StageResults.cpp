#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void BattleDialogueLogic::AdvanceDialogue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(QuestDialogueLogic::GetDialogueIndex(Runtime, Self)))
	{
		case 1:
		{
			const GameValue Index = IntMath::ShiftRight(
				WidgetLogic::Width(
					Runtime, CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
				1);
			const GameValue Index2 = IntMath::ShiftRight(
				WidgetLogic::Height(
					Runtime, CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
				1);
			const GameValue ScreenX =
				Behavior::WidgetScreenX(
					Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) > Index
				? IntMath::Add(Index, 24)
				: IntMath::Add(Index, -24);

			if (Behavior::WidgetScreenX(Runtime,
					CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) != ScreenX)
			{
				if (Behavior::WidgetScreenX(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) > ScreenX)
				{
					HeroActorLogic::Move(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
						AttackRules::BattleDialogueAdvanceDialogueDeltaX,
						0);

					if (Behavior::WidgetScreenX(Runtime,
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) <
						ScreenX)
					{
						const GameValue Hero =
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
						WidgetLogic::MoveTo(Runtime,
							Hero,
							ScreenX,
							Behavior::WidgetScreenY(Runtime,
								CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))));
					}
				}
				else
				{
					HeroActorLogic::Move(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
						AttackRules::BattleDialogueAdvanceDialogueDeltaXStep2,
						0);

					if (Behavior::WidgetScreenX(Runtime,
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) >
						ScreenX)
					{
						const GameValue Hero =
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
						WidgetLogic::MoveTo(Runtime,
							Hero,
							ScreenX,
							Behavior::WidgetScreenY(Runtime,
								CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))));
					}
				}
			}

			if (Behavior::WidgetScreenY(Runtime,
					CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) != Index2)
			{
				if (Behavior::WidgetScreenY(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) > Index2)
				{
					HeroActorLogic::Move(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
						0,
						AttackRules::BattleDialogueAdvanceDialogueDeltaY);

					if (Behavior::WidgetScreenY(Runtime,
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) < Index2)
					{
						const GameValue Hero =
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
						WidgetLogic::MoveTo(Runtime,
							Hero,
							Behavior::WidgetScreenX(Runtime,
								CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
							Index2);
					}
				}
				else
				{
					HeroActorLogic::Move(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
						0,
						AttackRules::BattleDialogueAdvanceDialogueDeltaYStep2);

					if (Behavior::WidgetScreenY(Runtime,
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) > Index2)
					{
						const GameValue Hero =
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
						WidgetLogic::MoveTo(Runtime,
							Hero,
							Behavior::WidgetScreenX(Runtime,
								CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
							Index2);
					}
				}
			}

			if (Behavior::WidgetScreenX(Runtime,
					CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) != ScreenX)
			{
				return;
			}

			if (Behavior::WidgetScreenY(Runtime,
					CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) != Index2)
			{
				return;
			}

			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 2);
			return;
		}
		case 2:
		{
			GameValue Index = 0;

			while (Index < 32)
			{
				const GameValue MonsterSpawn = Runtime.New(Kind::MonsterSpawn);
				const GameValue EnemyActor = Runtime.Field(Self, FieldId::BattleDialogueEnemyActor);
				const GameValue SpawnOffsetX = GameRandomLogic::NextInRange(Runtime,
					RandomRanges::BattleDialogueAdvanceDialogueMinimum,
					RandomRanges::BattleDialogueAdvanceDialogueMaximum);
				MonsterSpawnLogic::SpawnRelativeToMonster(Runtime,
					MonsterSpawn,
					EnemyActor,
					SpawnOffsetX,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::BattleDialogueAdvanceDialogueMinimumStep2,
						RandomRanges::BattleDialogueAdvanceDialogueMaximumStep2));
				BattleSpriteLogic::SetHitFlashTicks(Runtime, MonsterSpawn, IntMath::ShiftRight(Index, 2));
				BattleSpriteLogic::SetRemainingTicks(Runtime, MonsterSpawn, IntMath::ShiftRight(Index, 2));
				BattlefieldLogic::AddChild(Runtime,
					CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
					MonsterSpawn);
				Index = IntMath::Add(Index, 1);
			}

			SceneLogic::StartShake(
				Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::BattleDialogueAction2, 1);
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 3);
			CombatantLogic::SetDialogueState(Runtime,
				CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
				CombatUnits::BasisPoints);
			Behavior::AnimatedSpriteStartAction(
				Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)), 3);
			const GameValue Hero = CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
			CombatantLogic::ApplyKnockback(Runtime,
				Hero,
				AttackRules::BattleDialogueRecoilSpeed,
				IntMath::Add(BattleSpriteLogic::FacingAngle(Runtime,
								 CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
					180),
				AttackRules::BattleDialogueRecoilDeceleration);
			CombatantLogic::ApplyLaunch(Runtime,
				CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
				AttackRules::BattleDialogueAdvanceDialogueVerticalSpeed,
				AttackRules::BattleDialogueAdvanceDialogueGravity);
			return;
		}
		case 3:
		{
			const GameValue Arena = CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
			WidgetGroupLogic::RemoveChild(Runtime,
				Arena,
				BattlefieldLogic::FindSummon(
					Runtime, CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))));
			const GameValue Arena2 = CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
			BattlefieldLogic::AddChild(Runtime, Arena2, Runtime.Field(Self, FieldId::BattleDialogueEnemyActor));
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 4);
			return;
		}
		case 4:
		{
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 5);
			return;
		}
		case 5:
		{
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 0);
			return;
		}
		case 10:
		{
			for (GameValue Index = 0; Index < 32; Index = IntMath::Add(Index, 1))
			{
				const GameValue SmokeCloud = Runtime.New(Kind::SmokeCloud);
				const GameValue EnemyActor = Runtime.Field(Self, FieldId::BattleDialogueEnemyActor);
				const GameValue ScreenX =
					Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::BattleDialogueEnemyActor));
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::BattleDialogueAdvanceDialogueScreenXMinimum,
						RandomRanges::BattleDialogueAdvanceDialogueScreenXMaximum));
				const GameValue ScreenY =
					Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::BattleDialogueEnemyActor));
				const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::BattleDialogueAdvanceDialogueScreenYMinimum,
						RandomRanges::BattleDialogueAdvanceDialogueScreenYMaximum));
				SmokeCloudLogic::SpawnImmediateCloud(Runtime,
					SmokeCloud,
					EnemyActor,
					AdjustedScreenX,
					AdjustedScreenY,
					0,
					GameRandomLogic::NextInRange(Runtime,
						RandomRanges::BattleDialogueAdvanceDialogueScreenXMinimumStep2,
						RandomRanges::BattleDialogueAdvanceDialogueScreenXMaximumStep2),
					LayoutRules::BattleDialogueAdvanceDialogueSpawnImmediateCloudOriginY);
				BattleSpriteLogic::SetHitFlashTicks(Runtime, SmokeCloud, IntMath::ShiftRight(Index, 2));
				BattleSpriteLogic::SetRemainingTicks(Runtime, SmokeCloud, IntMath::ShiftRight(Index, 2));
				BattlefieldLogic::AddChild(Runtime,
					CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
					SmokeCloud);
			}

			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 11);
			return;
		}
		case 11:
		{
			const GameValue Arena = CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
			WidgetGroupLogic::RemoveChild(Runtime, Arena, Runtime.Field(Self, FieldId::BattleDialogueEnemyActor));
			CombatantLogic::SetDialogueState(
				Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)), 0);
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 12);
			return;
		}
		case 12:
		{
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 0);
			return;
		}
		case 90:
		{
			const GameValue Widget = Runtime.Field(Self, FieldId::BattleDialogueWidget);
			const GameValue ScreenX = Behavior::WidgetScreenX(
				Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)));
			WidgetLogic::MoveTo(Runtime,
				Widget,
				ScreenX,
				Behavior::WidgetScreenY(
					Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))));
			const GameValue Battle = Runtime.Field(Self, FieldId::BattleDialogueBattle);
			CombatLogic::SetWidgetX(Runtime, Battle, Runtime.Field(Self, FieldId::BattleDialogueWidget));
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 91);
			return;
		}
		case 91:
		{
			const GameValue FindSummon = BattlefieldLogic::FindSummon(
				Runtime, CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)));
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, FindSummon);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, FindSummon);

			if (Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) != ScreenX)
			{
				if (Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) > ScreenX)
				{
					WidgetLogic::MoveBy(Runtime,
						Runtime.Field(Self, FieldId::BattleDialogueWidget),
						AttackRules::BattleDialogueAdvanceDialogueDeltaXStep3,
						0);

					if (Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) < ScreenX)
					{
						const GameValue Widget = Runtime.Field(Self, FieldId::BattleDialogueWidget);
						WidgetLogic::MoveTo(Runtime,
							Widget,
							ScreenX,
							Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)));
					}
				}
				else
				{
					WidgetLogic::MoveBy(Runtime,
						Runtime.Field(Self, FieldId::BattleDialogueWidget),
						AttackRules::BattleDialogueAdvanceDialogueDeltaXStep4,
						0);

					if (Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) > ScreenX)
					{
						const GameValue Widget = Runtime.Field(Self, FieldId::BattleDialogueWidget);
						WidgetLogic::MoveTo(Runtime,
							Widget,
							ScreenX,
							Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)));
					}
				}
			}

			if (Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) != ScreenY)
			{
				if (Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) > ScreenY)
				{
					WidgetLogic::MoveBy(Runtime,
						Runtime.Field(Self, FieldId::BattleDialogueWidget),
						0,
						AttackRules::BattleDialogueAdvanceDialogueDeltaYStep3);

					if (Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) < ScreenY)
					{
						const GameValue Widget = Runtime.Field(Self, FieldId::BattleDialogueWidget);
						WidgetLogic::MoveTo(Runtime,
							Widget,
							Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)),
							ScreenY);
					}
				}
				else
				{
					WidgetLogic::MoveBy(Runtime,
						Runtime.Field(Self, FieldId::BattleDialogueWidget),
						0,
						AttackRules::BattleDialogueAdvanceDialogueDeltaYStep4);

					if (Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) > ScreenY)
					{
						const GameValue Widget = Runtime.Field(Self, FieldId::BattleDialogueWidget);
						WidgetLogic::MoveTo(Runtime,
							Widget,
							Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)),
							ScreenY);
					}
				}
			}

			if (Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) != ScreenX)
			{
				return;
			}

			if (Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::BattleDialogueWidget)) != ScreenY)
			{
				return;
			}

			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 92);
			return;
		}
		case 92:
		{
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 0);
			return;
		}
		case 100:
		{
			const GameValue FindSummon = BattlefieldLogic::FindSummon(
				Runtime, CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)));
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, FindSummon);
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, FindSummon);

			if (Behavior::WidgetScreenX(Runtime,
					CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) != ScreenX)
			{
				if (Behavior::WidgetScreenX(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) > ScreenX)
				{
					HeroActorLogic::Move(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
						AttackRules::BattleDialogueAdvanceDialogueDeltaXStep3,
						0);

					if (Behavior::WidgetScreenX(Runtime,
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) <
						ScreenX)
					{
						const GameValue Hero =
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
						WidgetLogic::MoveTo(Runtime,
							Hero,
							ScreenX,
							Behavior::WidgetScreenY(Runtime,
								CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))));
					}
				}
				else
				{
					HeroActorLogic::Move(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
						AttackRules::BattleDialogueAdvanceDialogueDeltaXStep4,
						0);

					if (Behavior::WidgetScreenX(Runtime,
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) >
						ScreenX)
					{
						const GameValue Hero =
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
						WidgetLogic::MoveTo(Runtime,
							Hero,
							ScreenX,
							Behavior::WidgetScreenY(Runtime,
								CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))));
					}
				}
			}

			if (Behavior::WidgetScreenY(Runtime,
					CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) != ScreenY)
			{
				if (Behavior::WidgetScreenY(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) > ScreenY)
				{
					HeroActorLogic::Move(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
						0,
						AttackRules::BattleDialogueAdvanceDialogueDeltaYStep3);

					if (Behavior::WidgetScreenY(Runtime,
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) <
						ScreenY)
					{
						const GameValue Hero =
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
						WidgetLogic::MoveTo(Runtime,
							Hero,
							Behavior::WidgetScreenX(Runtime,
								CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
							ScreenY);
					}
				}
				else
				{
					HeroActorLogic::Move(Runtime,
						CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)),
						0,
						AttackRules::BattleDialogueAdvanceDialogueDeltaYStep4);

					if (Behavior::WidgetScreenY(Runtime,
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) >
						ScreenY)
					{
						const GameValue Hero =
							CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
						WidgetLogic::MoveTo(Runtime,
							Hero,
							Behavior::WidgetScreenX(Runtime,
								CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
							ScreenY);
					}
				}
			}

			if (Behavior::WidgetScreenX(Runtime,
					CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) != ScreenX)
			{
				return;
			}

			if (Behavior::WidgetScreenY(Runtime,
					CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))) != ScreenY)
			{
				return;
			}

			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 101);
			return;
		}
		case 101:
		{
			QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void BattleDialogueLogic::ApplyQuestReward(Engine& Runtime, GameValue Self, GameValue Quest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuestDialogueLogic::ApplyQuestReward(Runtime, Self, Quest);

	if (Quest != 89)
	{
		return;
	}

	const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
	const GameValue ChapterScene = Runtime.New(Kind::ChapterScene);
	ChapterSceneLogic::PrepareChapterScene(Runtime, ChapterScene);
	SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, ChapterScene);
	Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
}

void BattleDialogueLogic::LoadDialogue(Engine& Runtime, GameValue Self, GameValue DialogueStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuestDialogueLogic::LoadDialogue(Runtime, Self, DialogueStep);

	if (DialogueStep == 17)
	{
		QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 10);
		return;
	}

	if (DialogueStep == 82)
	{
		const GameValue FindSummon = BattlefieldLogic::FindSummon(
			Runtime, CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)));
		const GameValue Arena = CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
		const GameValue BossSprite = Runtime.New(Kind::BossSprite);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, FindSummon);
		BossSpriteLogic::SpawnBossSprite(
			Runtime, BossSprite, ScreenX, IntMath::Subtract(Behavior::WidgetScreenY(Runtime, FindSummon), 1));
		BattlefieldLogic::AddChild(Runtime, Arena, BossSprite);
		QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 90);
		return;
	}

	if (DialogueStep == 85)
	{
		QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 100);
		Behavior::AnimatedSpriteStartAction(Runtime,
			BattlefieldLogic::FindSummon(
				Runtime, CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
			1);
		return;
	}

	if (DialogueStep != 88)
	{
		return;
	}

	const GameValue EffectLayer =
		CombatLogic::GetEffectLayer(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
	const GameValue ScreenEffect = Runtime.New(Kind::ScreenEffect);
	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(
		Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)));
	ScreenEffectLogic::SpawnScreenEffect(Runtime,
		ScreenEffect,
		WidgetScreenX2,
		Behavior::WidgetScreenY(
			Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))));
	Behavior::WidgetGroupAddChild(Runtime, EffectLayer, ScreenEffect);
}

void BattleDialogueLogic::OnActivate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuestDialogueLogic::OnActivate(Runtime, Self);

	if (Runtime.Field(Self, FieldId::QuestDialogueDialogueStep) == 16)
	{
		const GameValue ArenaCenterX =
			IntMath::ShiftRight(WidgetLogic::Width(Runtime,
									CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
				1);
		const GameValue ArenaCenterY =
			IntMath::ShiftRight(WidgetLogic::Height(Runtime,
									CombatLogic::GetArena(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle))),
				1);
		Runtime.Field(Self, FieldId::BattleDialogueEnemyActor) =
			EnemyActorLogic::SpawnForType(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle), 21, 1);
		WidgetLogic::MoveTo(
			Runtime, Runtime.Field(Self, FieldId::BattleDialogueEnemyActor), ArenaCenterX, ArenaCenterY);
		BattleSpriteLogic::FaceDirection(Runtime, Runtime.Field(Self, FieldId::BattleDialogueEnemyActor), 2);
		QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 1);
		return;
	}

	if (Runtime.Field(Self, FieldId::QuestDialogueDialogueStep) != 81)
	{
		return;
	}

	QuestDialogueLogic::SetDialogueIndex(Runtime, Self, 0);
}

void BattleDialogueLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	Behavior::CombatPrepareEncounter(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
	Behavior::CombatResetPhase(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
}

void BattleDialogueLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuestDialogueLogic::OnTick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::QuestDialogueDialogueStep) != 81)
	{
		return;
	}

	const GameValue BattleLayer =
		CombatLogic::GetBattleLayer(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle));
	const GameValue ScreenX = Behavior::WidgetScreenX(
		Runtime, CombatLogic::GetBattleLayer(Runtime, Runtime.Field(Self, FieldId::BattleDialogueBattle)));
	WidgetLogic::MoveTo(
		Runtime, BattleLayer, ScreenX, IntMath::Subtract(0, QuestDialogueLogic::GetTextProgress(Runtime, Self)));
}

void BattleDialogueLogic::PrepareBattleDialogue(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue DialogueStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuestDialogueLogic::BuildQuestDialogue(Runtime, Self, DialogueStep);
	Runtime.Field(Self, FieldId::BattleDialogueBattle) = Combat;
	const GameValue Widget = Runtime.New(Kind::Widget);
	WidgetLogic::InitializeWidgetState(Runtime, Widget);
	Runtime.Field(Self, FieldId::BattleDialogueWidget) = Widget;
}

void DefeatCountdownLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, ScreenX, ScreenY, Width, WidgetLogic::Height(Runtime, Self));
	DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder =
		Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::DefeatCountdownDrawContentLine1));
	const GameValue Builder2 = Runtime.AppendNumber(Builder,
		Runtime.Divide(Runtime.Field(Self, FieldId::DefeatCountdownRemainingTicks), Timing::CountdownTicksPerSecond));
	const GameValue Text =
		Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameText::DefeatCountdownDrawContentLine2)));
	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX =
		IntMath::Add(WidgetScreenX2, IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1));
	const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text,
		AdjustedScreenX,
		IntMath::Add(WidgetScreenY2, IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 1)),
		3);
}

void DefeatCountdownLogic::PrepareDefeatCountdown(Engine& Runtime, GameValue Self, GameValue IncomingCombat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Behavior::WidgetSetBounds(Runtime,
		Self,
		0,
		LayoutRules::DefeatCountdownPrepareSetBoundsTop,
		GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)),
		LayoutRules::DefeatCountdownPrepareSetBoundsHeight);
	Runtime.Field(Self, FieldId::DefeatCountdownRemainingTicks) = Timing::DefeatCountdownPrepareRemainingTicks;
}

void DefeatCountdownLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::DefeatCountdownRemainingTicks) > 0)
	{
		Runtime.Field(Self, FieldId::DefeatCountdownRemainingTicks) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::DefeatCountdownRemainingTicks), 1);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.Field(Self, FieldId::DefeatCountdownRemainingTicks);
		return;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
	WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
	Behavior::WidgetSetEnabled(Runtime, Self, 0);
	const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
	const GameValue TownScene = Runtime.New(Kind::TownScene);
	TownSceneLogic::PrepareTownScene(Runtime, TownScene);
	SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, TownScene);
	Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
}

bool DungeonMapLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EventType))
	{
		case 1:
		{
			switch (int(ButtonMask))
			{
				case 65536:
				{
					Behavior::PanelStartClosing(Runtime, Self);
					break;
				}
				default:
				{
					break;
				}
			}

			break;
		}
		default:
		{
			break;
		}
	}

	return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void DungeonMapLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::DungeonMap, __FUNCTION__);

	const GameValue RoomLabels = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(RoomLabels,
		0,
		{Runtime.Intern(GameText::DungeonMapInitializeLine1),
			Runtime.Intern(GameText::DungeonMapInitializeLine2),
			Runtime.Intern(GameText::DungeonMapInitializeLine3)});
	Runtime.Static(Kind::DungeonMap, Shared::DungeonMapRoomLabels) = RoomLabels;
}

void DungeonMapLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue WidgetGroup2 = Runtime.New(Kind::WidgetGroup);
	const GameValue ContentWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::DungeonMapOnAttachWidthInset);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		WidgetGroup2,
		LayoutRules::DungeonMapOnAttachGroupBoundsOriginX,
		LayoutRules::DungeonMapOnAttachGroupBoundsOriginY,
		ContentWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::DungeonMapOnAttachHeightInset));
	Runtime.Field(Self, FieldId::DungeonMapWidgetGroup) = WidgetGroup2;
	Behavior::WidgetGroupAddChild(Runtime, Self, WidgetGroup2);
	const GameValue WidgetGroup3 = Runtime.Field(Self, FieldId::DungeonMapWidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::DungeonMapWidgetGroup));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		0,
		0,
		Width,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::DungeonMapWidgetGroup)));
	Behavior::WidgetGroupAddChild(Runtime, WidgetGroup3, PanelBorder);
	const GameValue WidgetGroup4 = Runtime.Field(Self, FieldId::DungeonMapWidgetGroup);
	Behavior::WidgetGroupAddChild(Runtime, WidgetGroup4, Runtime.Field(Self, FieldId::DungeonMapDungeonTiles));
	Runtime.Field(Self, FieldId::DungeonMapAnimatedSprites) = Runtime.Array(
		Kind::ArrayOfObject, Runtime.Length(Runtime.Static(Kind::DungeonMap, Shared::DungeonMapRoomLabels)));

	for (GameValue AnimatedSpriteIndex = 0;
		AnimatedSpriteIndex < Runtime.Length(Runtime.Field(Self, FieldId::DungeonMapAnimatedSprites));
		AnimatedSpriteIndex = IntMath::Add(AnimatedSpriteIndex, 1))
	{
		const GameValue AnimatedSprites = Runtime.Field(Self, FieldId::DungeonMapAnimatedSprites);
		const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
		AnimatedSpriteLogic::BindAnimationClip(Runtime,
			AnimatedSprite,
			AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetMiniiconXma)));
		Runtime.At(AnimatedSprites, AnimatedSpriteIndex) = AnimatedSprite;
		const GameValue AnimatedSprite2 =
			Runtime.At(Runtime.Field(Self, FieldId::DungeonMapAnimatedSprites), AnimatedSpriteIndex);
		WidgetLogic::MoveTo(Runtime,
			AnimatedSprite2,
			LayoutRules::DungeonMapOnAttachMoveToTargetX,
			IntMath::Add(160, IntMath::Multiply(AnimatedSpriteIndex, LayoutRules::DungeonMapOnAttachSlotSpacing)));
		Behavior::AnimatedSpriteStartAction(Runtime,
			Runtime.At(Runtime.Field(Self, FieldId::DungeonMapAnimatedSprites), AnimatedSpriteIndex),
			AnimatedSpriteIndex);
		const GameValue WidgetGroup5 = Runtime.Field(Self, FieldId::DungeonMapWidgetGroup);
		Behavior::WidgetGroupAddChild(Runtime,
			WidgetGroup5,
			Runtime.At(Runtime.Field(Self, FieldId::DungeonMapAnimatedSprites), AnimatedSpriteIndex));
	}

	for (GameValue LabelIndex = 0;
		LabelIndex < Runtime.Length(Runtime.Static(Kind::DungeonMap, Shared::DungeonMapRoomLabels));
		LabelIndex = IntMath::Add(LabelIndex, 1))
	{
		const GameValue WidgetGroup5 = Runtime.Field(Self, FieldId::DungeonMapWidgetGroup);
		const GameValue Label = Runtime.New(Kind::Label);
		const GameValue RoomLabel =
			Runtime.At(Runtime.Static(Kind::DungeonMap, Shared::DungeonMapRoomLabels), LabelIndex);
		LabelLogic::InitializeLabelState(Runtime,
			Label,
			RoomLabel,
			LayoutRules::DungeonMapOnAttachLabelOriginX,
			IntMath::Add(160, IntMath::Multiply(LabelIndex, LayoutRules::DungeonMapOnAttachSlotSpacing)),
			6,
			Palette::Copper,
			Palette::Parchment,
			1);
		Behavior::WidgetGroupAddChild(Runtime, WidgetGroup5, Label);
	}

	const GameValue Width2 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::DungeonMapDungeonTiles));
	const GameValue Height = WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::DungeonMapDungeonTiles));
	const GameValue DungeonTiles = Runtime.Field(Self, FieldId::DungeonMapDungeonTiles);
	const GameValue ScaledWidth = IntMath::ShiftRight(
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::DungeonMapWidgetGroup)), Width2), 1);
	WidgetLogic::MoveTo(
		Runtime, DungeonTiles, ScaledWidth, IntMath::Add(8, IntMath::ShiftRight(IntMath::Subtract(144, Height), 1)));
}

void DungeonMapLogic::PrepareDungeonMap(Engine& Runtime, GameValue Self, GameValue DungeonTiles)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::DungeonMapDungeonTiles) = DungeonTiles;
}

void FloorCombatLogic::ChangeRoom(Engine& Runtime, GameValue Self, GameValue ExitDirection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatStageIndex) >= 180)
	{
		return;
	}

	Runtime.Field(Self, FieldId::CombatStageIndex) = IntMath::Add(Runtime.Field(Self, FieldId::CombatStageIndex), 1);
	SaveGameLogic::UnlockDifficulty(Runtime, Runtime.Field(Self, FieldId::CombatStageIndex));
	CombatLogic::AddScreenFade(Runtime, Self, ExitDirection);
	const GameValue MapBanner = Runtime.Field(Self, FieldId::CombatMapBanner);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::FloorCombatChangeRoomLine1));
	const GameValue Builder2 =
		Runtime.AppendNumber(Builder, IntMath::Add(Runtime.Field(Self, FieldId::CombatStageIndex), 1));
	MapBannerLogic::SetMapName(Runtime,
		MapBanner,
		Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameText::FloorCombatChangeRoomLine2))));
}

void FloorCombatLogic::LoadBattlefield(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StageIndex = Runtime.Field(Self, FieldId::CombatStageIndex) == 0 ? 4 : 5;
	const GameValue AdjustedStageIndex =
		IntMath::Add(Runtime.At(Runtime.At(CombatLogic::GetBattlefieldData(Runtime), StageIndex), 0), 8);
	const GameValue AdjustedStageIndex2 =
		IntMath::Subtract(Runtime.At(Runtime.At(CombatLogic::GetBattlefieldData(Runtime), StageIndex), 1), 16);
	const GameValue BattleBackground = Runtime.New(Kind::BattleBackground);
	BattleBackgroundLogic::InitializeBattleBackgroundState(Runtime, BattleBackground, Self, StageIndex, 1);
	Runtime.Field(Self, FieldId::CombatBattleBackground) = BattleBackground;
	const GameValue BattleLayer = Runtime.Field(Self, FieldId::CombatBattleLayer);
	Behavior::WidgetGroupAddChild(Runtime, BattleLayer, Runtime.Field(Self, FieldId::CombatBattleBackground));
	const GameValue BackdropType =
		BattleBackgroundLogic::BackdropType(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground));
	const GameValue StripAt =
		LayerViewportLogic::GetStripAt(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), BackdropType);
	const GameValue WidgetGroup = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		WidgetGroup,
		0,
		AdjustedStageIndex,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		AdjustedStageIndex2);
	Runtime.Field(Self, FieldId::CombatEnemyLayer) = WidgetGroup;
	Behavior::WidgetGroupAddChild(Runtime, StripAt, WidgetGroup);
	const GameValue StripAt2 =
		LayerViewportLogic::GetStripAt(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), BackdropType);
	const GameValue Battlefield = Runtime.New(Kind::Battlefield);
	BattlefieldLogic::InitializeBattlefieldState(Runtime,
		Battlefield,
		0,
		AdjustedStageIndex,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		AdjustedStageIndex2);
	Runtime.Field(Self, FieldId::CombatArena) = Battlefield;
	Behavior::WidgetGroupAddChild(Runtime, StripAt2, Battlefield);
	const GameValue StripAt3 =
		LayerViewportLogic::GetStripAt(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), BackdropType);
	const GameValue EffectLayer = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		EffectLayer,
		0,
		AdjustedStageIndex,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		AdjustedStageIndex2);
	Runtime.Field(Self, FieldId::CombatEffectLayer) = EffectLayer;
	Behavior::WidgetGroupAddChild(Runtime, StripAt3, EffectLayer);
}

void FloorCombatLogic::PlaceEnemies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FirstLevel = IntMath::Add(Runtime.Field(Self, FieldId::CombatStageIndex), 1);
	const GameValue LastLevel = IntMath::Add(Runtime.Field(Self, FieldId::CombatStageIndex), 1);
	const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, 3);
	GameValue Index = 0;

	while (Index < 3)
	{
		Runtime.At(Bytes, Index) =
			int8_t(GameRandomLogic::NextBelow(Runtime, RandomRanges::FloorCombatPlaceEnemiesExclusiveMax));
		Index = int8_t(IntMath::Add(Index, 1));
	}

	const GameValue LevelCount = IntMath::Subtract(LastLevel, FirstLevel);
	const GameValue Table = Runtime.Matrix(Kind::ArrayOfLong, {3, LevelCount});
	const GameValue Table2 = Runtime.Matrix(Kind::ArrayOfLong, {3, LevelCount});
	const GameValue Table3 = Runtime.Matrix(Kind::ArrayOfLong, {3, LevelCount});

	for (GameValue ByteIndex = 0; ByteIndex < 3; ByteIndex = IntMath::Add(ByteIndex, 1))
	{
		const GameValue EncounterIndex = Runtime.At(Bytes, ByteIndex);
		const GameValue Encounter =
			Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEncounters), EncounterIndex);
		const GameValue ScaledEncounter = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionPlacement), CombatUnits::BasisPoints);
		Runtime.At(Table, ByteIndex) = EnemyActorLogic::BuildFirstPath(Runtime,
			ScaledEncounter,
			IntMath::Multiply(
				Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnPosition), CombatUnits::BasisPoints),
			FirstLevel,
			LastLevel);
		const GameValue ScaledEncounter2 = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnType), CombatUnits::BasisPoints);
		Runtime.At(Table2, ByteIndex) = EnemyActorLogic::BuildSecondPath(Runtime,
			ScaledEncounter2,
			IntMath::Multiply(Runtime.Field(Encounter, FieldId::EncounterDefinitionWaveType), CombatUnits::BasisPoints),
			FirstLevel,
			LastLevel);
		const GameValue ScaledEncounter3 = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnGroup), CombatUnits::BasisPoints);
		Runtime.At(Table3, ByteIndex) = EnemyActorLogic::BuildThirdPath(Runtime,
			ScaledEncounter3,
			IntMath::Multiply(
				Runtime.Field(Encounter, FieldId::EncounterDefinitionWaveGroup), CombatUnits::BasisPoints),
			FirstLevel,
			LastLevel);
	}

	for (GameValue Index2 = 0; Index2 < 8; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue EncounterSlot =
			GameRandomLogic::NextBelow(Runtime, RandomRanges::FloorCombatPlaceEnemiesExclusiveMaxStep2);
		const GameValue EnemyLevel = IntMath::Add(Runtime.Field(Self, FieldId::CombatStageIndex), 1);
		const GameValue EncounterIndex = Runtime.At(Bytes, EncounterSlot);
		const GameValue SpawnForType = EnemyActorLogic::SpawnForType(
			Runtime, Self, EncounterIndex, IntMath::Add(Runtime.Field(Self, FieldId::CombatStageIndex), 1));
		const GameValue Element = Runtime.At(Runtime.At(Table, EncounterSlot), 0);
		const GameValue Element2 = Runtime.At(Runtime.At(Table2, EncounterSlot), 0);
		EnemyActorLogic::SetCombatStats(
			Runtime, SpawnForType, EnemyLevel, Element, Element2, Runtime.At(Runtime.At(Table3, EncounterSlot), 0));
		const GameValue SpawnX = GameRandomLogic::NextInRange(Runtime,
			RandomRanges::FloorCombatPlaceEnemiesMinimum,
			IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
				LayoutRules::FloorCombatPlaceEnemiesWidthInset));
		WidgetLogic::MoveTo(Runtime,
			SpawnForType,
			SpawnX,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::FloorCombatPlaceEnemiesMinimumStep2,
				IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
					LayoutRules::FloorCombatPlaceEnemiesHeightInset)));
		BattleSpriteLogic::SetHitFlashTicks(Runtime,
			SpawnForType,
			IntMath::Add(
				Timing::EnemySpawnInitialDelayTicks, IntMath::Multiply(Index2, Timing::EnemySpawnSpacingTicks)));
		BattleSpriteLogic::SetRemainingTicks(Runtime,
			SpawnForType,
			IntMath::Add(
				Timing::EnemySpawnInitialDelayTicks, IntMath::Multiply(Index2, Timing::EnemySpawnSpacingTicks)));
		BattlefieldLogic::AddChild(Runtime, Runtime.Field(Self, FieldId::CombatArena), SpawnForType);
	}
}

void FloorCombatLogic::PrepareFloorCombat(Engine& Runtime, GameValue Self, GameValue StageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::PrepareBattle(Runtime, Self, StageIndex);
}

void FloorCombatLogic::SetupBattleHud(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::SetupBattleHud(Runtime, Self);
	const GameValue MapBanner = Runtime.Field(Self, FieldId::CombatMapBanner);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::FloorCombatChangeRoomLine1));
	const GameValue Builder2 =
		Runtime.AppendNumber(Builder, IntMath::Add(Runtime.Field(Self, FieldId::CombatStageIndex), 1));
	MapBannerLogic::SetMapName(Runtime,
		MapBanner,
		Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameText::FloorCombatChangeRoomLine2))));
}

void FloorCombatLogic::SpawnHero(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatHero) == 0)
	{
		Runtime.Field(Self, FieldId::CombatHero) = HeroActorLogic::CreateCurrentHero(Runtime, Self);
		const GameValue Arena = Runtime.Field(Self, FieldId::CombatArena);
		BattlefieldLogic::AddChild(Runtime, Arena, Runtime.Field(Self, FieldId::CombatHero));
	}

	for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
	{
		const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
		Behavior::HeroActorAssignSkill(Runtime, Hero, SaveGameLogic::ReadSkill(Runtime, Index));
	}

	const GameValue Hero2 = Runtime.Field(Self, FieldId::CombatHero);
	const GameValue ArenaCenterX =
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1);
	WidgetLogic::MoveTo(Runtime,
		Hero2,
		ArenaCenterX,
		IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
	CombatLogic::CreateDirectionPrompt(
		Runtime, Self, HeroActorLogic::HeroScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero)));
}

void FloorCombatLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (!Behavior::WidgetIsEnabled(Runtime, Self))
	{
		return;
	}

	// Finish all death callbacks and loot grants before replacing the arena being traversed.
	WidgetGroupLogic::Tick(Runtime, Self);

	if (CombatLogic::IsFadeActive(Runtime, Self) && !Runtime.Field(Self, FieldId::CombatDefeatRecorded))
	{
		Runtime.Field(Self, FieldId::CombatFadeActive) = 0;
		Behavior::CombatAddScreenFade(
			Runtime, Self, GameRandomLogic::NextBelow(Runtime, RandomRanges::FloorCombatFadeDirections));
	}
}

void RetreatPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::RetreatPanel, __FUNCTION__);

	const GameValue Choices = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.Fill(Choices, 0, {Runtime.Intern(GameText::RetreatPanelInitializeLine1)});
	Runtime.Static(Kind::RetreatPanel, Shared::RetreatPanelChoices) = Choices;
}

void RetreatPanelLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue InnerWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::RetreatPanelOnAttachWidthInset);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::RetreatPanelOnAttachPanelBorderOriginX,
		LayoutRules::RetreatPanelOnAttachPanelBorderOriginY,
		InnerWidth,
		IntMath::Subtract(
			IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::RetreatPanelOnAttachHeightInsetStep2),
			LayoutRules::RetreatPanelOnAttachHeightInset));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue Paragraph = Runtime.New(Kind::Paragraph);
	const GameValue Text = Runtime.Intern(GameText::RetreatPanelOnAttachLine1);
	ParagraphLogic::WrapParagraphToBounds(Runtime,
		Paragraph,
		Text,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::RetreatPanelOnAttachWidthInsetStep2),
		Layout::RetreatWrapWidth);
	Runtime.Field(Self, FieldId::RetreatPanelParagraph) = Paragraph;
	Behavior::WidgetGroupAddChild(Runtime, Self, Paragraph);
	const GameValue ChoiceMenu = Runtime.New(Kind::ChoiceMenu);
	const GameValue Choices = Runtime.Static(Kind::RetreatPanel, Shared::RetreatPanelChoices);
	const GameValue InnerHeight =
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::RetreatPanelOnAttachHeightInsetStep2);
	ChoiceMenuLogic::BuildPositionedMenu(Runtime,
		ChoiceMenu,
		Self,
		Choices,
		LayoutRules::RetreatPanelOnAttachPositionedMenuOriginX,
		InnerHeight,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::RetreatPanelOnAttachWidthInset),
		LayoutRules::RetreatPanelOnAttachPositionedMenuMenuHeight);
	Runtime.Field(Self, FieldId::RetreatPanelChoiceMenu) = ChoiceMenu;
	Behavior::WidgetGroupAddChild(Runtime, Self, ChoiceMenu);
	ChoiceMenuLogic::ClearPendingChoice(Runtime, Runtime.Field(Self, FieldId::RetreatPanelChoiceMenu));
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::RetreatPanelParagraph),
		LayoutRules::RetreatPanelOnAttachMoveToTargetX,
		LayoutRules::RetreatPanelOnAttachMoveToTargetY);
}

void RetreatPanelLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue Choice)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.HasSuffix(Choice, Runtime.At(Runtime.Static(Kind::RetreatPanel, Shared::RetreatPanelChoices), 0)) == 0)
	{
		return;
	}

	const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
	const GameValue TownScene = Runtime.New(Kind::TownScene);
	TownSceneLogic::PrepareTownScene(Runtime, TownScene);
	SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, TownScene);
	Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
}

void RetreatPanelLogic::PrepareRetreatPanel(Engine& Runtime, GameValue Self, GameValue IncomingCombat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
}

void RetreatPanelLogic::SetPhase(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void StageResultsLogic::AddCursorFlash(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::StageResultsSelectedReward) = Index;
	const GameValue ParentGroup =
		WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

	if (ParentGroup == Runtime.Field(Self, FieldId::StageResultsLeftPanel))
	{
		const GameValue Selection = Runtime.Field(Self, FieldId::StageResultsSelection);
		WidgetLogic::SetBoundsFromRectangle(Runtime,
			Selection,
			LootMessageLogic::CreateBounds(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLeftRewards), Index)));
	}
	else
	{
		const GameValue ParentGroup2 =
			WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

		if (ParentGroup2 == Runtime.Field(Self, FieldId::StageResultsRightPanel))
		{
			const GameValue Selection = Runtime.Field(Self, FieldId::StageResultsSelection);
			WidgetLogic::SetBoundsFromRectangle(Runtime,
				Selection,
				LootMessageLogic::CreateBounds(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageResultsRightRewards), Index)));
		}
		else
		{
			const GameValue ParentGroup3 =
				WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

			if (ParentGroup3 == Runtime.Field(Self, FieldId::StageResultsCursorPanel))
			{
				const GameValue Selection = Runtime.Field(Self, FieldId::StageResultsSelection);
				const GameValue CursorLeft =
					IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::StageResultsLabel)),
						LayoutRules::StageResultsAddCursorFlashScreenXInset);
				Behavior::WidgetSetBounds(Runtime,
					Selection,
					CursorLeft,
					IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::StageResultsLabel)),
						LayoutRules::StageResultsAddCursorFlashScreenYInset),
					LayoutRules::StageResultsAddCursorFlashSetBoundsWidth,
					LayoutRules::StageResultsAddCursorFlashSetBoundsHeight);
			}
		}
	}

	const GameValue ParentGroup4 =
		WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));
	const GameValue CursorFlash = Runtime.New(Kind::CursorFlash);
	CursorFlashLogic::BuildCursorFlash(Runtime, CursorFlash, Runtime.Field(Self, FieldId::StageResultsSelection));
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup4, CursorFlash);
}

bool StageResultsLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (!Behavior::WidgetIsVisible(Runtime, Self) || Runtime.Field(Self, FieldId::StageResultsCurrentAction) != 5)
	{
		return false;
	}

	switch (int(EventType))
	{
		case 1:
		{
			const int ButtonCode = int(ButtonMask);

			if (ButtonCode == 1 || ButtonCode == 2048)
			{
				const GameValue ParentGroup =
					WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

				if (ParentGroup == Runtime.Field(Self, FieldId::StageResultsRightPanel))
				{
					const GameValue LeftPanel = Runtime.Field(Self, FieldId::StageResultsLeftPanel);
					Behavior::WidgetGroupAddChild(
						Runtime, LeftPanel, Runtime.Field(Self, FieldId::StageResultsSelection));
					StageResultsLogic::AddCursorFlash(
						Runtime, Self, Runtime.Field(Self, FieldId::StageResultsSelectedReward));
					return false;
				}

				const GameValue ParentGroup2 =
					WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

				if (ParentGroup2 != Runtime.Field(Self, FieldId::StageResultsCursorPanel))
				{
					return false;
				}

				const GameValue RightPanel = Runtime.Field(Self, FieldId::StageResultsRightPanel);
				Behavior::WidgetGroupAddChild(Runtime, RightPanel, Runtime.Field(Self, FieldId::StageResultsSelection));
				StageResultsLogic::AddCursorFlash(Runtime, Self, 1);
				return false;
			}
			else if (ButtonCode == 2 || ButtonCode == 131072)
			{
				const GameValue ParentGroup =
					WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

				if (ParentGroup == Runtime.Field(Self, FieldId::StageResultsLeftPanel))
				{
					const GameValue RightPanel = Runtime.Field(Self, FieldId::StageResultsRightPanel);
					Behavior::WidgetGroupAddChild(
						Runtime, RightPanel, Runtime.Field(Self, FieldId::StageResultsSelection));
					StageResultsLogic::AddCursorFlash(
						Runtime, Self, Runtime.Field(Self, FieldId::StageResultsSelectedReward));
					return false;
				}

				const GameValue ParentGroup2 =
					WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

				if (ParentGroup2 != Runtime.Field(Self, FieldId::StageResultsRightPanel))
				{
					return false;
				}

				const GameValue CursorPanel = Runtime.Field(Self, FieldId::StageResultsCursorPanel);
				Behavior::WidgetGroupAddChild(
					Runtime, CursorPanel, Runtime.Field(Self, FieldId::StageResultsSelection));
				StageResultsLogic::AddCursorFlash(Runtime, Self, 0);
				return false;
			}
			else if (ButtonCode == 4 || ButtonCode == 8192)
			{
				const GameValue ParentGroup =
					WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

				if (ParentGroup != Runtime.Field(Self, FieldId::StageResultsLeftPanel))
				{
					const GameValue ParentGroup2 =
						WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

					if (ParentGroup2 != Runtime.Field(Self, FieldId::StageResultsRightPanel))
					{
						return false;
					}
				}

				if (Runtime.Field(Self, FieldId::StageResultsSelectedReward) <= 0)
				{
					StageResultsLogic::AddCursorFlash(Runtime, Self, 3);
					return false;
				}

				StageResultsLogic::AddCursorFlash(
					Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::StageResultsSelectedReward), 1));
				return false;
			}
			else if (ButtonCode == 8 || ButtonCode == 32768)
			{
				const GameValue ParentGroup =
					WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

				if (ParentGroup != Runtime.Field(Self, FieldId::StageResultsLeftPanel))
				{
					const GameValue ParentGroup2 =
						WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

					if (ParentGroup2 != Runtime.Field(Self, FieldId::StageResultsRightPanel))
					{
						return false;
					}
				}

				if (Runtime.Field(Self, FieldId::StageResultsSelectedReward) >= 3)
				{
					StageResultsLogic::AddCursorFlash(Runtime, Self, 0);
					return false;
				}

				StageResultsLogic::AddCursorFlash(
					Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::StageResultsSelectedReward), 1));
				return false;
			}
			else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
			{
				const GameValue ParentGroup =
					WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

				if (ParentGroup == Runtime.Field(Self, FieldId::StageResultsLeftPanel))
				{
					if (Runtime.Field(Self, FieldId::StageResultsSelectionActive) == 0)
					{
						const GameValue LeftRewards = Runtime.Field(Self, FieldId::StageResultsLeftRewards);

						if (LootMessageLogic::CheckEquipmentB(Runtime,
								Runtime.At(LeftRewards, Runtime.Field(Self, FieldId::StageResultsSelectedReward))) != 0)
						{
							return false;
						}

						const GameValue LeftRewards2 = Runtime.Field(Self, FieldId::StageResultsLeftRewards);
						LootMessageLogic::AddNotification(Runtime,
							Runtime.At(LeftRewards2, Runtime.Field(Self, FieldId::StageResultsSelectedReward)));
						Runtime.Field(Self, FieldId::StageResultsSelectionActive) = 1;
						const GameValue Selection = Runtime.Field(Self, FieldId::StageResultsSelection);
						const GameValue LeftRewards3 = Runtime.Field(Self, FieldId::StageResultsLeftRewards);
						WidgetLogic::SetBoundsFromRectangle(Runtime,
							Selection,
							LootMessageLogic::CreateBounds(Runtime,
								Runtime.At(LeftRewards3, Runtime.Field(Self, FieldId::StageResultsSelectedReward))));
						return false;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue Notification = Runtime.New(Kind::Notification);
					NotificationLogic::ShowMessage(
						Runtime, Notification, Runtime.Intern(GameText::StageResultsHandleInputLine1));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
				}
				else
				{
					const GameValue ParentGroup2 =
						WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

					if (ParentGroup2 == Runtime.Field(Self, FieldId::StageResultsRightPanel))
					{
						if (Runtime.Field(Self, FieldId::StageResultsConfirmed) != 0)
						{
							const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue Notification = Runtime.New(Kind::Notification);
							NotificationLogic::ShowMessage(
								Runtime, Notification, Runtime.Intern(GameText::StageResultsHandleInputLine2));
							Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
							return false;
						}

						const GameValue RightRewards = Runtime.Field(Self, FieldId::StageResultsRightRewards);

						if (LootMessageLogic::CheckEquipmentB(Runtime,
								Runtime.At(RightRewards, Runtime.Field(Self, FieldId::StageResultsSelectedReward))) !=
							0)
						{
							return false;
						}

						const GameValue RightRewards2 = Runtime.Field(Self, FieldId::StageResultsRightRewards);
						LootMessageLogic::AddNotification(Runtime,
							Runtime.At(RightRewards2, Runtime.Field(Self, FieldId::StageResultsSelectedReward)));
						Runtime.Field(Self, FieldId::StageResultsConfirmed) = 1;
						const GameValue Selection = Runtime.Field(Self, FieldId::StageResultsSelection);
						const GameValue RightRewards3 = Runtime.Field(Self, FieldId::StageResultsRightRewards);
						WidgetLogic::SetBoundsFromRectangle(Runtime,
							Selection,
							LootMessageLogic::CreateBounds(Runtime,
								Runtime.At(RightRewards3, Runtime.Field(Self, FieldId::StageResultsSelectedReward))));
						return false;
					}

					const GameValue ParentGroup3 =
						WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::StageResultsSelection));

					if (ParentGroup3 != Runtime.Field(Self, FieldId::StageResultsCursorPanel))
					{
						return false;
					}

					StageResultsLogic::SetPhase(Runtime, Self);
					const GameValue Progress = SaveGameLogic::ReadProgress(Runtime);
					const GameValue MapWidth =
						DungeonLogic::GetMapWidth(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon));
					ProgressDataLogic::RecordCompletion(Runtime,
						Progress,
						MapWidth,
						DungeonLogic::GetMapHeight(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon)));
					CombatLogic::ReturnToWorldMap(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon));
				}

				return false;
			}
			else
			{
				return false;
			}
		}
		default:
		{
			return false;
		}
	}
}

void StageResultsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StageResults, __FUNCTION__);

	const GameValue Rows = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(Rows,
		0,
		{Runtime.Intern(GameText::GradeD),
			Runtime.Intern(GameText::GradeC),
			Runtime.Intern(GameText::GradeB),
			Runtime.Intern(GameText::GradeA),
			Runtime.Intern(GameText::GradeS)});
	Runtime.Static(Kind::StageResults, Shared::StageResultsResultOrder) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::StageResultsResultOrder);
	Runtime.Static(Kind::StageResults, Shared::StageResultsRewardOrder) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::StageResultsRewardOrder);
	const GameValue RewardOffsets = Runtime.Array(Kind::ArrayOfInt, 5);
	Runtime.WriteRow(RewardOffsets, 0, GameTables::StageResultsRewardOffsets);
	Runtime.Static(Kind::StageResults, Shared::StageResultsRewardOffsets) = RewardOffsets;
}

void StageResultsLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue BackgroundPanel3 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		BackgroundPanel3,
		0,
		LayoutRules::StageResultsOnAttachGroupBoundsOriginY,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::StageResultsOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::StageResultsBackgroundPanel) = BackgroundPanel3;
	Behavior::WidgetGroupAddChild(Runtime, Self, BackgroundPanel3);
	const GameValue RewardPanel5 = Runtime.New(Kind::WidgetGroup);
	const GameValue Height = WidgetLogic::Height(Runtime, Self);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		RewardPanel5,
		0,
		Height,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::StageResultsOnAttachGroupBoundsInitialHeightStep2);
	Runtime.Field(Self, FieldId::StageResultsRewardPanel) = RewardPanel5;
	Behavior::WidgetGroupAddChild(Runtime, Self, RewardPanel5);
	const GameValue RewardPanel = Runtime.Field(Self, FieldId::StageResultsRewardPanel);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		0,
		0,
		Width,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel)));
	Behavior::WidgetGroupAddChild(Runtime, RewardPanel, PanelBorder);
	const GameValue RewardPanel2 = Runtime.Field(Self, FieldId::StageResultsRewardPanel);
	const GameValue LeftPanel4 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		LeftPanel4,
		0,
		0,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::StageResultsOnAttachGroupBoundsInitialHeightStep3);
	Runtime.Field(Self, FieldId::StageResultsLeftPanel) = LeftPanel4;
	Behavior::WidgetGroupAddChild(Runtime, RewardPanel2, LeftPanel4);
	const GameValue RewardPanel3 = Runtime.Field(Self, FieldId::StageResultsRewardPanel);
	const GameValue RightPanel3 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		RightPanel3,
		0,
		LayoutRules::StageResultsOnAttachGroupBoundsOriginYStep2,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::StageResultsOnAttachGroupBoundsInitialHeightStep3);
	Runtime.Field(Self, FieldId::StageResultsRightPanel) = RightPanel3;
	Behavior::WidgetGroupAddChild(Runtime, RewardPanel3, RightPanel3);
	const GameValue RewardPanel4 = Runtime.Field(Self, FieldId::StageResultsRewardPanel);
	const GameValue CursorPanel2 = Runtime.New(Kind::WidgetGroup);
	const GameValue Width2 = WidgetLogic::Width(Runtime, Self);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		CursorPanel2,
		0,
		LayoutRules::StageResultsOnAttachGroupBoundsOriginYStep3,
		Width2,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel)),
			LayoutRules::StageResultsOnAttachWidthInset));
	Runtime.Field(Self, FieldId::StageResultsCursorPanel) = CursorPanel2;
	Behavior::WidgetGroupAddChild(Runtime, RewardPanel4, CursorPanel2);
	const GameValue BackgroundPanel = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
	const GameValue PanelBorder2 = Runtime.New(Kind::PanelBorder);
	const GameValue Width3 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder2,
		0,
		0,
		Width3,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel)));
	Behavior::WidgetGroupAddChild(Runtime, BackgroundPanel, PanelBorder2);
	Runtime.Field(Self, FieldId::StageResultsResultValues) = Runtime.Array(Kind::ArrayOfInt, 4);
	Runtime.Field(Self, FieldId::StageResultsLabels) = Runtime.Array(Kind::ArrayOfObject, 4);

	for (GameValue LabelIndex = 0; LabelIndex < Runtime.Length(Runtime.Field(Self, FieldId::StageResultsLabels));
		LabelIndex = IntMath::Add(LabelIndex, 1))
	{
		const GameValue Labels = Runtime.Field(Self, FieldId::StageResultsLabels);
		const GameValue Label = Runtime.New(Kind::Label);
		LabelLogic::SetPlainLabel(Runtime, Label, Runtime.Intern(L""));
		Runtime.At(Labels, LabelIndex) = Label;
		const GameValue Label2 = Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), LabelIndex);
		WidgetLogic::MoveTo(Runtime,
			Label2,
			LayoutRules::StageResultsOnAttachMoveToTargetX,
			IntMath::Add(16, IntMath::Multiply(LabelIndex, LayoutRules::StageResultsOnAttachSlotSpacing)));
		LabelLogic::SetAnchor(Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), LabelIndex), 6);
		LabelLogic::SetOutlineColor(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), LabelIndex), Palette::Copper);
		LabelLogic::SetTextColor(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), LabelIndex), Palette::Parchment);
	}

	Runtime.Field(Self, FieldId::StageResultsRewardValues) = Runtime.Array(Kind::ArrayOfInt, 4);
	const GameValue RewardValues = Runtime.Field(Self, FieldId::StageResultsRewardValues);
	const GameValue VisitedRoomCount =
		DungeonLogic::VisitedRoomCount(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon));
	Runtime.At(RewardValues, 0) = GameRandomLogic::Scale(Runtime,
		VisitedRoomCount,
		DungeonLogic::RoomCount(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon)),
		100);
	const GameValue RewardValues2 = Runtime.Field(Self, FieldId::StageResultsRewardValues);
	Runtime.At(RewardValues2, 1) =
		CombatLogic::GetEnemiesDefeated(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon));
	const GameValue RewardValues3 = Runtime.Field(Self, FieldId::StageResultsRewardValues);
	Runtime.At(RewardValues3, 2) =
		CombatLogic::GetBestCombo(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon));
	const GameValue RewardValues4 = Runtime.Field(Self, FieldId::StageResultsRewardValues);
	Runtime.At(RewardValues4, 3) =
		CombatLogic::GetHitsTaken(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon));
	Runtime.Field(Self, FieldId::StageResultsInitialValues) = Runtime.Array(Kind::ArrayOfInt, 4);
	GameValue Index = 0;

	while (Index < Runtime.Length(Runtime.Static(Kind::StageResults, Shared::StageResultsResultOrder)))
	{
		const GameValue RewardAmount = Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardValues), 0);

		if (RewardAmount <= Runtime.At(Runtime.Static(Kind::StageResults, Shared::StageResultsResultOrder), Index))
		{
			Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), 0) = Index;
			break;
		}
		else
		{
			Index = IntMath::Add(Index, 1);
		}
	}

	const GameValue InitialValues = Runtime.Field(Self, FieldId::StageResultsInitialValues);
	Runtime.At(InitialValues, 1) = Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), 0);
	GameValue Index2 = 0;

	while (Index2 < Runtime.Length(Runtime.Static(Kind::StageResults, Shared::StageResultsRewardOrder)))
	{
		const GameValue RewardAmount = Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardValues), 2);

		if (RewardAmount <= Runtime.At(Runtime.Static(Kind::StageResults, Shared::StageResultsRewardOrder), Index2))
		{
			Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), 2) = Index2;
			break;
		}
		else
		{
			Index2 = IntMath::Add(Index2, 1);
		}
	}

	GameValue Index3 = 0;

	while (Index3 < Runtime.Length(Runtime.Static(Kind::StageResults, Shared::StageResultsRewardOffsets)))
	{
		const GameValue RewardAmount = Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardValues), 3);

		if (RewardAmount >= Runtime.At(Runtime.Static(Kind::StageResults, Shared::StageResultsRewardOffsets), Index3))
		{
			Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), 3) = Index3;
			break;
		}
		else
		{
			Index3 = IntMath::Add(Index3, 1);
		}
	}

	Runtime.Field(Self, FieldId::StageResultsResultAnimations) = Runtime.Array(Kind::ArrayOfObject, 4);

	for (GameValue AnimatedSpriteIndex = 0;
		AnimatedSpriteIndex < Runtime.Length(Runtime.Field(Self, FieldId::StageResultsResultAnimations));
		AnimatedSpriteIndex = IntMath::Add(AnimatedSpriteIndex, 1))
	{
		const GameValue ResultAnimations = Runtime.Field(Self, FieldId::StageResultsResultAnimations);
		const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
		const GameValue Animation =
			AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetSourceSmallXma));
		AnimatedSpriteLogic::BindClipAtAction(Runtime,
			AnimatedSprite,
			Animation,
			Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), AnimatedSpriteIndex));
		Runtime.At(ResultAnimations, AnimatedSpriteIndex) = AnimatedSprite;
		const GameValue ResultAnimation =
			Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultAnimations), AnimatedSpriteIndex);
		const GameValue ResultX =
			IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel)),
				LayoutRules::StageResultsOnAttachWidthInsetStep2);
		WidgetLogic::MoveTo(Runtime,
			ResultAnimation,
			ResultX,
			IntMath::Add(16, IntMath::Multiply(AnimatedSpriteIndex, LayoutRules::StageResultsOnAttachSlotSpacing)));
	}

	const GameValue CursorAnimation2 = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(Runtime,
		CursorAnimation2,
		AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetSourceBackXma)));
	Runtime.Field(Self, FieldId::StageResultsCursorAnimation) = CursorAnimation2;
	const GameValue CursorAnimation = Runtime.Field(Self, FieldId::StageResultsCursorAnimation);
	const GameValue CursorX =
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel)), 1);
	WidgetLogic::MoveTo(Runtime,
		CursorAnimation,
		CursorX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel)),
			LayoutRules::StageResultsOnAttachHeightInset));
	const GameValue BackgroundPanel2 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
	Behavior::WidgetGroupAddChild(
		Runtime, BackgroundPanel2, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), 0));
	const GameValue InitialValue = Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), 0);
	const GameValue AdjustedReward =
		IntMath::Add(InitialValue, Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), 1));
	const GameValue PartialScore =
		IntMath::Add(AdjustedReward, Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), 2));
	Runtime.Field(Self, FieldId::StageResultsScore) = Runtime.Divide(
		IntMath::Add(
			IntMath::Add(PartialScore, Runtime.At(Runtime.Field(Self, FieldId::StageResultsInitialValues), 3)), 2),
		4);
	const GameValue MainAnimation2 = Runtime.New(Kind::AnimatedSprite);
	const GameValue FindAnimation =
		AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetSourceLargeXma));
	AnimatedSpriteLogic::BindClipAtAction(
		Runtime, MainAnimation2, FindAnimation, Runtime.Field(Self, FieldId::StageResultsScore));
	Runtime.Field(Self, FieldId::StageResultsMainAnimation) = MainAnimation2;
	const GameValue MainAnimation = Runtime.Field(Self, FieldId::StageResultsMainAnimation);
	const GameValue AnimationX =
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel)), 1);
	WidgetLogic::MoveTo(Runtime,
		MainAnimation,
		AnimationX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel)),
			LayoutRules::StageResultsOnAttachHeightInset));
	const GameValue Quotient =
		Runtime.Divide(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel)), 5);
	const GameValue LeftPanel = Runtime.Field(Self, FieldId::StageResultsLeftPanel);
	const GameValue Label3 = Runtime.New(Kind::Label);
	const GameValue Text = Runtime.Intern(GameText::StageResultsOnAttachLine1);
	LabelLogic::InitializeLabelState(Runtime,
		Label3,
		Text,
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel)), 1),
		LayoutRules::StageResultsOnAttachLabelOriginY,
		17,
		Palette::Disabled,
		Palette::LightGray,
		1);
	Behavior::WidgetGroupAddChild(Runtime, LeftPanel, Label3);
	const GameValue RightPanel = Runtime.Field(Self, FieldId::StageResultsRightPanel);
	const GameValue Label4 = Runtime.New(Kind::Label);
	const GameValue Text2 = Runtime.Intern(GameText::StageResultsOnAttachLine2);
	LabelLogic::InitializeLabelState(Runtime,
		Label4,
		Text2,
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel)), 1),
		LayoutRules::StageResultsOnAttachLabelOriginY,
		17,
		Palette::Copper,
		Palette::Parchment,
		1);
	Behavior::WidgetGroupAddChild(Runtime, RightPanel, Label4);
	Runtime.Field(Self, FieldId::StageResultsLeftRewards) = Runtime.Array(Kind::ArrayOfObject, 4);

	for (GameValue LootMessageIndex = 0;
		LootMessageIndex < Runtime.Length(Runtime.Field(Self, FieldId::StageResultsLeftRewards));
		LootMessageIndex = IntMath::Add(LootMessageIndex, 1))
	{
		const GameValue LeftPanel2 = Runtime.Field(Self, FieldId::StageResultsLeftPanel);
		const GameValue LeftRewards = Runtime.Field(Self, FieldId::StageResultsLeftRewards);
		const GameValue LootMessage = Runtime.New(Kind::LootMessage);
		const GameValue Dungeon = Runtime.Field(Self, FieldId::StageResultsDungeon);
		const GameValue Product = IntMath::Multiply(IntMath::Add(LootMessageIndex, 1), Quotient);
		const GameValue StageLowerLevel =
			CombatLogic::StageLowerLevel(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon));
		LootMessageLogic::BuildLootMessage(Runtime,
			LootMessage,
			Dungeon,
			Product,
			GameRandomLogic::NextInRange(Runtime,
				StageLowerLevel,
				CombatLogic::StageUpperLevel(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon))),
			0);
		Runtime.At(LeftRewards, LootMessageIndex) = LootMessage;
		Behavior::WidgetGroupAddChild(Runtime, LeftPanel2, LootMessage);
	}

	Runtime.Field(Self, FieldId::StageResultsRightRewards) = Runtime.Array(Kind::ArrayOfObject, 4);

	for (GameValue CurrentLootMessageIndex = 0;
		CurrentLootMessageIndex < Runtime.Length(Runtime.Field(Self, FieldId::StageResultsRightRewards));
		CurrentLootMessageIndex = IntMath::Add(CurrentLootMessageIndex, 1))
	{
		const GameValue RightPanel2 = Runtime.Field(Self, FieldId::StageResultsRightPanel);
		const GameValue RightRewards = Runtime.Field(Self, FieldId::StageResultsRightRewards);
		const GameValue LootMessage = Runtime.New(Kind::LootMessage);
		const GameValue Dungeon = Runtime.Field(Self, FieldId::StageResultsDungeon);
		const GameValue Product = IntMath::Multiply(IntMath::Add(CurrentLootMessageIndex, 1), Quotient);
		const GameValue StageLowerLevel =
			CombatLogic::StageLowerLevel(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon));
		LootMessageLogic::BuildLootMessage(Runtime,
			LootMessage,
			Dungeon,
			Product,
			GameRandomLogic::NextInRange(Runtime,
				StageLowerLevel,
				CombatLogic::StageUpperLevel(Runtime, Runtime.Field(Self, FieldId::StageResultsDungeon))),
			1);
		Runtime.At(RightRewards, CurrentLootMessageIndex) = LootMessage;
		Behavior::WidgetGroupAddChild(Runtime, RightPanel2, LootMessage);
	}

	const GameValue CursorPanel = Runtime.Field(Self, FieldId::StageResultsCursorPanel);
	const GameValue Label5 = Runtime.New(Kind::Label);
	const GameValue Text3 = Runtime.Intern(GameText::InventoryIdentifyLine3);
	const GameValue LabelX =
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::StageResultsCursorPanel)), 1);
	LabelLogic::InitializeLabelState(Runtime,
		Label5,
		Text3,
		LabelX,
		IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsCursorPanel)), 1),
		3,
		Palette::Copper,
		Palette::Parchment,
		1);
	Runtime.Field(Self, FieldId::StageResultsLabel) = Label5;
	Behavior::WidgetGroupAddChild(Runtime, CursorPanel, Label5);
	const GameValue LeftPanel3 = Runtime.Field(Self, FieldId::StageResultsLeftPanel);
	const GameValue SelectionBorder = Runtime.New(Kind::SelectionBorder);
	SelectionBorderLogic::BuildSelectionBorder(Runtime, SelectionBorder, 0, 0, 0, 0);
	Runtime.Field(Self, FieldId::StageResultsSelection) = SelectionBorder;
	Behavior::WidgetGroupAddChild(Runtime, LeftPanel3, SelectionBorder);
	const GameValue Selection = Runtime.Field(Self, FieldId::StageResultsSelection);
	WidgetLogic::SetBoundsFromRectangle(Runtime,
		Selection,
		LootMessageLogic::CreateBounds(Runtime, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLeftRewards), 0)));
	Runtime.Field(Self, FieldId::StageResultsRewardAnimations) = Runtime.Array(Kind::ArrayOfObject, 3);

	for (GameValue Index4 = 0; Index4 < 3; Index4 = IntMath::Add(Index4, 1))
	{
		const GameValue RewardAnimations = Runtime.Field(Self, FieldId::StageResultsRewardAnimations);
		const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
		AnimatedSpriteLogic::BindAnimationClip(Runtime,
			AnimatedSprite,
			AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetSourceBallXma)));
		Runtime.At(RewardAnimations, Index4) = AnimatedSprite;
		const GameValue RewardAnimation =
			Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardAnimations), Index4);
		const GameValue ScreenX =
			Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::StageResultsCursorAnimation));
		const GameValue AnimationOffset = Runtime.Field(Self, FieldId::StageResultsAnimationOffset);
		const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
			IntMath::ShiftRight(
				IntMath::Multiply(32,
					GameRandomLogic::Cosine(Runtime,
						IntMath::Add(AnimationOffset,
							IntMath::Multiply(Index4, LayoutRules::StageResultsOnAttachSlotSpacingStep2)))),
				10));
		const GameValue ScreenY =
			Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::StageResultsCursorAnimation));
		const GameValue AnimationOffset2 = Runtime.Field(Self, FieldId::StageResultsAnimationOffset);
		WidgetLogic::MoveTo(Runtime,
			RewardAnimation,
			AdjustedScreenX,
			IntMath::Add(ScreenY,
				IntMath::ShiftRight(
					IntMath::Multiply(32,
						GameRandomLogic::Sine(Runtime,
							IntMath::Add(AnimationOffset2,
								IntMath::Multiply(Index4, LayoutRules::StageResultsOnAttachSlotSpacingStep2)))),
					10)));
	}
}

void StageResultsLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	const GameValue HeroRecord = SaveGameLogic::ReadHeroRecord(Runtime);
	HeroRecordLogic::SetRecordCounter(Runtime, HeroRecord, Runtime.Field(Self, FieldId::StageResultsScore));
}

void StageResultsLogic::PrepareStageResults(Engine& Runtime, GameValue Self, GameValue Dungeon)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::StageResultsCurrentAction) = -1;
	Runtime.Field(Self, FieldId::StageResultsDungeon) = Dungeon;
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
}

void StageResultsLogic::SetPhase(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::SetPhase(Runtime, Self);
	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void StageResultsLogic::ShowResults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::StageResultsCurrentAction)))
	{
		case -1:
		{
			if (Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel)) < 0)
			{
				const GameValue BackgroundPanel3 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
				const GameValue ScreenY =
					Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel));
				WidgetLogic::MoveTo(Runtime,
					BackgroundPanel3,
					0,
					GameRandomLogic::Minimum(Runtime,
						0,
						IntMath::Add(ScreenY,
							IntMath::ShiftRight(
								WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsBackgroundPanel)),
								2))));
				return;
			}

			Runtime.Field(Self, FieldId::StageResultsCurrentAction) = 0;
			return;
		}
		case 0:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultValues), 0) < 10)
			{
				const GameValue ResultValues = Runtime.Field(Self, FieldId::StageResultsResultValues);
				Runtime.At(ResultValues, 0) = IntMath::Add(Runtime.At(ResultValues, 0), 1);
				const GameValue Label = Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), 0);
				const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

				const GameValue Builder =
					Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::StageResultsShowResultsLine1));
				const GameValue ResultAmount = Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultValues), 0);
				const GameValue Builder2 = Runtime.AppendNumber(Builder,
					GameRandomLogic::Scale(Runtime,
						ResultAmount,
						10,
						Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardValues), 0)));
				LabelLogic::SetText(Runtime,
					Label,
					Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameText::SpacedPercent))));
				return;
			}

			const GameValue BackgroundPanel3 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel3, Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultAnimations), 0));
			const GameValue BackgroundPanel4 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel4, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), 1));
			Runtime.Field(Self, FieldId::StageResultsCurrentAction) = 1;
			return;
		}
		case 1:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultValues), 1) < 10)
			{
				const GameValue ResultValues = Runtime.Field(Self, FieldId::StageResultsResultValues);
				Runtime.At(ResultValues, 1) = IntMath::Add(Runtime.At(ResultValues, 1), 1);
				const GameValue Label = Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), 1);
				const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

				const GameValue Builder =
					Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::RankHistoryOnAttachLine3));
				const GameValue ResultAmount = Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultValues), 1);
				const GameValue Builder2 = Runtime.AppendNumber(Builder,
					GameRandomLogic::Scale(Runtime,
						ResultAmount,
						10,
						Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardValues), 1)));
				LabelLogic::SetText(Runtime,
					Label,
					Runtime.FinishText(
						Runtime.AppendText(Builder2, Runtime.Intern(GameText::StageResultsShowResultsLine2))));
				return;
			}

			const GameValue BackgroundPanel3 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel3, Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultAnimations), 1));
			const GameValue BackgroundPanel4 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel4, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), 2));
			Runtime.Field(Self, FieldId::StageResultsCurrentAction) = 2;
			return;
		}
		case 2:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultValues), 2) < 10)
			{
				const GameValue ResultValues = Runtime.Field(Self, FieldId::StageResultsResultValues);
				Runtime.At(ResultValues, 2) = IntMath::Add(Runtime.At(ResultValues, 2), 1);
				const GameValue Label = Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), 2);
				const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

				const GameValue Builder =
					Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::StageResultsShowResultsLine3));
				const GameValue ResultAmount = Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultValues), 2);
				const GameValue Builder2 = Runtime.AppendNumber(Builder,
					GameRandomLogic::Scale(Runtime,
						ResultAmount,
						10,
						Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardValues), 2)));
				LabelLogic::SetText(Runtime,
					Label,
					Runtime.FinishText(
						Runtime.AppendText(Builder2, Runtime.Intern(GameText::StageResultsShowResultsLine4))));
				return;
			}

			const GameValue BackgroundPanel3 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel3, Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultAnimations), 2));
			const GameValue BackgroundPanel4 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel4, Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), 3));
			Runtime.Field(Self, FieldId::StageResultsCurrentAction) = 3;
			return;
		}
		case 3:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultValues), 3) < 10)
			{
				const GameValue ResultValues = Runtime.Field(Self, FieldId::StageResultsResultValues);
				Runtime.At(ResultValues, 3) = IntMath::Add(Runtime.At(ResultValues, 3), 1);
				const GameValue Label = Runtime.At(Runtime.Field(Self, FieldId::StageResultsLabels), 3);
				const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

				const GameValue Builder =
					Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::StageResultsShowResultsLine5));
				const GameValue ResultAmount = Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultValues), 3);
				const GameValue Builder2 = Runtime.AppendNumber(Builder,
					GameRandomLogic::Scale(Runtime,
						ResultAmount,
						10,
						Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardValues), 3)));
				LabelLogic::SetText(Runtime,
					Label,
					Runtime.FinishText(
						Runtime.AppendText(Builder2, Runtime.Intern(GameText::StageResultsShowResultsLine6))));
				return;
			}

			const GameValue BackgroundPanel3 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel3, Runtime.At(Runtime.Field(Self, FieldId::StageResultsResultAnimations), 3));
			Runtime.Field(Self, FieldId::StageResultsCurrentAction) = 4;
			const GameValue BackgroundPanel4 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel4, Runtime.Field(Self, FieldId::StageResultsCursorAnimation));
			GameValue Index = 0;

			while (Index < 3)
			{
				const GameValue BackgroundPanel = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
				Behavior::WidgetGroupAddChild(Runtime,
					BackgroundPanel,
					Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardAnimations), Index));
				Index = IntMath::Add(Index, 1);
			}

			const GameValue BackgroundPanel2 = Runtime.Field(Self, FieldId::StageResultsBackgroundPanel);
			Behavior::WidgetGroupAddChild(
				Runtime, BackgroundPanel2, Runtime.Field(Self, FieldId::StageResultsMainAnimation));
			return;
		}
		case 4:
		{
			const GameValue ScreenY =
				Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel));
			const GameValue Height = WidgetLogic::Height(Runtime, Self);

			if (ScreenY > IntMath::Subtract(Height,
							  WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel))))
			{
				const GameValue RewardPanel = Runtime.Field(Self, FieldId::StageResultsRewardPanel);
				const GameValue Height2 = WidgetLogic::Height(Runtime, Self);
				const GameValue AdjustedHeight = IntMath::Subtract(
					Height2, WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel)));
				const GameValue WidgetScreenY2 =
					Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel));
				WidgetLogic::MoveTo(Runtime,
					RewardPanel,
					0,
					std::max<GameValue>(AdjustedHeight,
						IntMath::Subtract(WidgetScreenY2,
							IntMath::ShiftRight(
								WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::StageResultsRewardPanel)),
								2))));
				return;
			}

			Runtime.Field(Self, FieldId::StageResultsCurrentAction) = 5;
			return;
		}
		case 5:
		{
			for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
			{
				const GameValue RewardAnimation =
					Runtime.At(Runtime.Field(Self, FieldId::StageResultsRewardAnimations), Index);
				const GameValue ScreenX =
					Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::StageResultsCursorAnimation));
				const GameValue AnimationOffset = Runtime.Field(Self, FieldId::StageResultsAnimationOffset);
				const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
					IntMath::ShiftRight(IntMath::Multiply(32,
											GameRandomLogic::Cosine(
												Runtime, IntMath::Add(AnimationOffset, IntMath::Multiply(Index, 120)))),
						10));
				const GameValue ScreenY =
					Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::StageResultsCursorAnimation));
				const GameValue AnimationOffset2 = Runtime.Field(Self, FieldId::StageResultsAnimationOffset);
				WidgetLogic::MoveTo(Runtime,
					RewardAnimation,
					AdjustedScreenX,
					IntMath::Add(ScreenY,
						IntMath::ShiftRight(IntMath::Multiply(32,
												GameRandomLogic::Sine(Runtime,
													IntMath::Add(AnimationOffset2, IntMath::Multiply(Index, 120)))),
							10)));
			}

			Runtime.Field(Self, FieldId::StageResultsAnimationOffset) =
				IntMath::Add(Runtime.Field(Self, FieldId::StageResultsAnimationOffset), 10);
			return;
		}
		default:
		{
			return;
		}
	}
}
