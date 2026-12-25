#include "Behavior.h"
#include "MenuFlow.h"
#include "Symbols.h"
#include "IntegerMath.h"

static void GrantCoins(Engine& Runtime, GameValue Combat, GameValue Amount)
{
	SaveGameLogic::AddGold(Runtime, Amount);
	const GameValue Hero = Runtime.Field(Combat, FieldId::CombatHero);
	const GameValue Layer = Runtime.Field(Combat, FieldId::CombatEffectLayer);
	const GameValue Label = Runtime.New(Kind::FloatingLabel);
	const GameValue Text =
		Runtime.String(GameText::RewardReceived + std::to_wstring(Amount) + GameText::RewardGoldUnit);
	const GameValue X = Behavior::WidgetScreenX(Runtime, Hero) +
		GameRandomLogic::NextInRange(Runtime, -LayoutRules::GoldNoticeXRadius, LayoutRules::GoldNoticeXRadius);
	const GameValue Y = Behavior::WidgetScreenY(Runtime, Hero) +
		GameRandomLogic::NextInRange(Runtime, -LayoutRules::GoldNoticeYRadius, LayoutRules::GoldNoticeYRadius) -
		LayoutRules::GoldNoticeHeight;
	const GameValue Duration =
		GameRandomLogic::NextInRange(Runtime, Timing::GoldNoticeMinimumTicks, Timing::GoldNoticeMaximumTicks);
	FloatingLabelLogic::ShowDefaultFloatingText(Runtime, Label, Text, X, Y, Duration);
	Behavior::WidgetGroupAddChild(Runtime, Layer, Label);
}

GameValue BattleSceneLogic::AddChild(Engine& Runtime, GameValue Self, GameValue Widget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return WidgetGroupLogic::AddChild(Runtime, Self, Widget);
}

void BattleSceneLogic::BeginStageBattle(Engine& Runtime, GameValue Self, GameValue StageIndex, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::PrepareGameScene(Runtime, Self);
	Runtime.Field(Self, FieldId::BattleSceneStageIndex) = StageIndex;
	Runtime.Field(Self, FieldId::BattleSceneRoomIndex) = RoomIndex;
}

void BattleSceneLogic::EnterBattle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleSceneStageIndex) == -1)
	{
		MusicPlayerLogic::LoopTrack(Runtime, Runtime.Intern(GameResource::AssetMusicDcMid));
		const GameValue Tutorial = CombatLogic::CreateTutorial(Runtime);
		Runtime.Field(Self, FieldId::BattleSceneCombat) = Tutorial;
		WidgetGroupLogic::AddChild(Runtime, Self, Tutorial);
	}
	else
	{
		if (Runtime.Field(Self, FieldId::BattleSceneStageIndex) == 14)
		{
			MusicPlayerLogic::LoopTrack(Runtime, Runtime.Intern(GameResource::AssetMusicDcMid));
			const GameValue FloorCombat =
				CombatLogic::CreateFloorCombat(Runtime, Runtime.Field(Self, FieldId::BattleSceneRoomIndex));
			Runtime.Field(Self, FieldId::BattleSceneCombat) = FloorCombat;
			WidgetGroupLogic::AddChild(Runtime, Self, FloorCombat);
		}
		else
		{
			const GameValue BattleNames = Runtime.Static(Kind::Combat, Shared::CombatBattleNames);
			const GameValue Stages = Runtime.Static(Kind::GameData, Shared::GameDataStages);
			const GameValue NameCoordinates = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
			const GameValue StageIndexEntry =
				Runtime.At(NameCoordinates, Runtime.Field(Self, FieldId::BattleSceneStageIndex));
			MusicPlayerLogic::LoopTrack(Runtime,
				Runtime.At(BattleNames,
					Runtime.Field(Runtime.At(Stages,
									  Runtime.At(StageIndexEntry, Runtime.Field(Self, FieldId::BattleSceneRoomIndex))),
						FieldId::StageDefinitionPreviewIndex)));
			const GameValue StageIndex = Runtime.Field(Self, FieldId::BattleSceneStageIndex);
			const GameValue Dungeon =
				CombatLogic::CreateDungeon(Runtime, StageIndex, Runtime.Field(Self, FieldId::BattleSceneRoomIndex));
			Runtime.Field(Self, FieldId::BattleSceneCombat) = Dungeon;
			WidgetGroupLogic::AddChild(Runtime, Self, Dungeon);
		}
	}
}

void BattleSceneLogic::LeaveBattle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::OnLeave(Runtime, Self);
	SaveGameLogic::SaveHeroes(Runtime);
}

void BattleSceneLogic::OnFadeComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleSceneStageIndex) == -1)
	{
		if (SaveGameLogic::TownProgress(Runtime) < 0)
		{
			return;
		}

		return;
	}

	if (Runtime.Field(Self, FieldId::BattleSceneStageIndex) >= 14)
	{
		return;
	}

	const GameValue NameCoordinates = Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates);
	const GameValue StageIndexEntry = Runtime.At(NameCoordinates, Runtime.Field(Self, FieldId::BattleSceneStageIndex));

	switch (int(Runtime.At(StageIndexEntry, Runtime.Field(Self, FieldId::BattleSceneRoomIndex))))
	{
		case 2:
		{
			const int ChapterIndex = int(ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

			if (ChapterIndex == 8 || ChapterIndex == 9 || ChapterIndex == 10)
			{
				const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
				QuestDialogueLogic::BuildQuestDialogue(
					Runtime, QuestDialogue, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
				WidgetGroupLogic::AddChild(Runtime, Self, QuestDialogue);
				return;
			}

			return;
		}
		case 10:
		{
			const int ChapterIndex = int(ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

			if (ChapterIndex == 38 || ChapterIndex == 39)
			{
				const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
				QuestDialogueLogic::BuildQuestDialogue(
					Runtime, QuestDialogue, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
				WidgetGroupLogic::AddChild(Runtime, Self, QuestDialogue);
				return;
			}

			return;
		}
		case 11:
		{
			const int ChapterIndex = int(ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

			if (ChapterIndex == 43 || ChapterIndex == 44 || ChapterIndex == 45)
			{
				const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
				QuestDialogueLogic::BuildQuestDialogue(
					Runtime, QuestDialogue, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
				WidgetGroupLogic::AddChild(Runtime, Self, QuestDialogue);
				return;
			}

			return;
		}
		case 22:
		{
			const int ChapterIndex = int(ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

			if (ChapterIndex == 45 || ChapterIndex == 73 || ChapterIndex == 74 || ChapterIndex == 76)
			{
				const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
				QuestDialogueLogic::BuildQuestDialogue(
					Runtime, QuestDialogue, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
				WidgetGroupLogic::AddChild(Runtime, Self, QuestDialogue);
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

void CombatLogic::AddDefeatCountdown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatDefeatRecorded) != 0)
	{
		return;
	}

	const GameValue HeroRecord = SaveGameLogic::ReadHeroRecord(Runtime);
	HeroRecordLogic::SetDefeatCount(Runtime,
		HeroRecord,
		IntMath::Add(HeroRecordLogic::GetDefeatCount(Runtime, SaveGameLogic::ReadHeroRecord(Runtime)), 1));
	const GameValue DefeatCountdown = Runtime.New(Kind::DefeatCountdown);
	DefeatCountdownLogic::PrepareDefeatCountdown(Runtime, DefeatCountdown, Self);
	Behavior::WidgetGroupAddChild(Runtime, Self, DefeatCountdown);
	Runtime.Field(Self, FieldId::CombatDefeatRecorded) = 1;
}

void CombatLogic::AddFloatingLabel(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue EffectLayer = Runtime.Field(Self, FieldId::CombatEffectLayer);
	const GameValue FloatingLabel = Runtime.New(Kind::FloatingLabel);
	const GameValue ItemName = EquipmentLogic::ItemName(Runtime, Equipment);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero));
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
		GameRandomLogic::NextInRange(Runtime,
			RandomRanges::CombatAddFloatingLabelScreenXMinimum,
			RandomRanges::CombatAddFloatingLabelScreenXMaximum));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::CombatHero));
	const GameValue AdjustedScreenY = IntMath::Subtract(IntMath::Add(ScreenY,
															GameRandomLogic::NextInRange(Runtime,
																RandomRanges::CombatAddFloatingLabelScreenYMinimum,
																RandomRanges::CombatAddFloatingLabelScreenYMaximum)),
		LayoutRules::CombatAddFloatingLabelScreenYInset);
	const GameValue DisplayTicks = GameRandomLogic::NextInRange(
		Runtime, RandomRanges::CombatAddFloatingLabelMinimum, RandomRanges::CombatAddFloatingLabelMaximum);
	const GameValue NameColor = EquipmentLogic::NameColor(Runtime, Equipment);
	FloatingLabelLogic::ShowColoredFloatingText(Runtime,
		FloatingLabel,
		ItemName,
		AdjustedScreenX,
		AdjustedScreenY,
		DisplayTicks,
		NameColor,
		EquipmentLogic::OutlineColor(Runtime, Equipment));
	Behavior::WidgetGroupAddChild(Runtime, EffectLayer, FloatingLabel);
}

void CombatLogic::AddScreenFade(Engine& Runtime, GameValue Self, GameValue FadeTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatFadeActive) = 0;
	const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue ScreenFade = Runtime.New(Kind::ScreenFade);
	ScreenFadeLogic::PrepareScreenFade(Runtime, ScreenFade, FadeTicks);
	Behavior::WidgetGroupAddChild(Runtime, ParentScene, ScreenFade);
	Runtime.Field(Self, FieldId::CombatFadeActive) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatBattleLayer));
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatArena));
	Runtime.Field(Self, FieldId::CombatArena) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatEnemyLayer));
	Runtime.Field(Self, FieldId::CombatEnemyLayer) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatEffectLayer));
	Runtime.Field(Self, FieldId::CombatEffectLayer) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground));
	Runtime.Field(Self, FieldId::CombatBattleBackground) = 0;
	Behavior::CombatLoadBattlefield(Runtime, Self);
	Behavior::CombatSpawnHero(Runtime, Self);
	Behavior::CombatPlaceEnemies(Runtime, Self);
	Behavior::CombatCreateExits(Runtime, Self);
	const GameValue Arena = Runtime.Field(Self, FieldId::CombatArena);
	BattlefieldLogic::AddChild(Runtime, Arena, Runtime.Field(Self, FieldId::CombatHero));
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::CombatHero), 0);
}

void CombatLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::CombatantStartAttack(Runtime, Runtime.Field(Self, FieldId::CombatHero));
}

void CombatLogic::BeginDefeat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatPhase) = 1;
	SceneLogic::StartShake(Runtime, Behavior::WidgetParentScene(Runtime, Self), CameraShake::CombatBeginDefeat, 1);
}

bool CombatLogic::CanReturnToTown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void CombatLogic::CheckChapterDialogue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::CollectCoinDrop(Engine& Runtime, GameValue Self, GameValue CoinDrop)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	GrantCoins(Runtime, Self, CombatPointLogic::GetPointType(Runtime, CoinDrop));
}

GameValue CombatLogic::CopyEnemies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return BattlefieldLogic::CopyEnemies(Runtime, Runtime.Field(Self, FieldId::CombatArena));
}

void CombatLogic::CountHitTaken(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue UpdatedHitCount = IntMath::Add(Runtime.Field(Self, FieldId::CombatHitsTaken), 1);
	Runtime.Field(Self, FieldId::CombatHitsTaken) = UpdatedHitCount;
}

void CombatLogic::CreateDirectionPrompt(Engine& Runtime, GameValue Self, GameValue HeroX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatBounds) == 0)
	{
		const GameValue CameraLeft = IntMath::Subtract(
			HeroX, IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)), 1));
		GameValue CameraX = CameraLeft;

		if (CameraLeft < 0)
		{
			CameraX = 0;
		}

		if (CameraX > LayerViewportLogic::RightEdge(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground)))
		{
			CameraX = LayerViewportLogic::RightEdge(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground));
		}

		LayerViewportLogic::ScrollTo(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), CameraX);
		return;
	}

	const GameValue CameraLeft = IntMath::Subtract(
		HeroX, IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)), 1));
	GameValue CameraY = CameraLeft;

	if (CameraLeft < Runtime.Field(Runtime.Field(Self, FieldId::CombatBounds), FieldId::BoundsLeft))
	{
		CameraY = Runtime.Field(Runtime.Field(Self, FieldId::CombatBounds), FieldId::BoundsLeft);
	}

	if (CameraY > BoundsLogic::RightEdge(Runtime, Runtime.Field(Self, FieldId::CombatBounds)))
	{
		CameraY = BoundsLogic::RightEdge(Runtime, Runtime.Field(Self, FieldId::CombatBounds));
	}

	LayerViewportLogic::ScrollTo(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), CameraY);
}

GameValue CombatLogic::CreateDungeon(Engine& Runtime, GameValue StageIndex, GameValue RoomIndex)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	const GameValue Dungeon = Runtime.New(Kind::Dungeon);
	DungeonLogic::PrepareDungeon(Runtime, Dungeon, StageIndex, RoomIndex);
	return Dungeon;
}

void CombatLogic::CreateExits(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue CombatLogic::CreateFloorCombat(Engine& Runtime, GameValue StageIndex)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	const GameValue FloorCombat = Runtime.New(Kind::FloorCombat);
	FloorCombatLogic::PrepareFloorCombat(Runtime, FloorCombat, StageIndex);
	return FloorCombat;
}

GameValue CombatLogic::CreateTutorial(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	const GameValue Tutorial = Runtime.New(Kind::Tutorial);
	TutorialLogic::InitializeTutorialState(Runtime, Tutorial, 0);
	return Tutorial;
}

void CombatLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
}

void CombatLogic::DropCoins(Engine& Runtime, GameValue Self, GameValue DropOrigin, GameValue CoinCount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::DropEquipment(Engine& Runtime, GameValue Self, GameValue EnemyActor, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::CombatPlaceDroppedItem(Runtime, Self, WidgetLogic::GetPosition(Runtime, EnemyActor, 0), Equipment);
}

GameValue CombatLogic::GetArena(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatArena);
}

GameValue CombatLogic::GetBattlefieldData(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	return Runtime.Static(Kind::Combat, Shared::CombatBattlefieldData);
}

GameValue CombatLogic::GetBattleLayer(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatBattleLayer);
}

GameValue CombatLogic::GetBestCombo(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatBestCombo);
}

GameValue CombatLogic::GetEffectLayer(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatEffectLayer);
}

GameValue CombatLogic::GetEnemiesDefeated(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatEnemiesDefeated);
}

GameValue CombatLogic::GetEnemyLayer(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatEnemyLayer);
}

GameValue CombatLogic::GetHero(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatHero);
}

GameValue CombatLogic::GetHitsTaken(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatHitsTaken);
}

GameValue CombatLogic::GetStageIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatStageIndex);
}

void CombatLogic::GrantDefeatRewards(Engine& Runtime, GameValue Self, GameValue EnemyActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	const GameValue Rank = EnemyActorLogic::GetRank(Runtime, EnemyActor);
	const DefeatReward Reward = Rewards::ForRank(Rank);
	const GameValue Gold = Rank >= 0 && Rank < 4
		? IntMath::Multiply(EnemyActorLogic::RollGold(Runtime, EnemyActor), Reward.GoldMultiplier)
		: 0;
	const GameValue Experience = Rank >= 0 && Rank < 4
		? IntMath::Multiply(EnemyActorLogic::Experience(Runtime, EnemyActor), Reward.ExperienceMultiplier)
		: 0;

	bool EncounterDropGranted = false;
	bool LevelDropGranted = false;

	for (int Attempt = 0; Attempt < Reward.Attempts; ++Attempt)
	{
		if (GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints) >= Reward.DropChance)
		{
			continue;
		}

		const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);

		// Each exceptional pool may grant one item per enemy. Failed attempts fall through to the ordinary pool.
		if (!EncounterDropGranted &&
			GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints) < Reward.EncounterChance)
		{
			const GameValue Candidate = EquipmentLogic::GenerateItem(
				Runtime, EnemyActorLogic::GetEncounterIndex(Runtime, EnemyActor), Difficulty);

			if (Candidate)
			{
				EncounterDropGranted = true;
				DropEquipment(Runtime, Self, EnemyActor, Candidate);
				continue;
			}
		}

		const GameValue Level = Behavior::CombatantGetLevel(Runtime, EnemyActor);

		if (!LevelDropGranted && GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints) < Reward.LevelChance)
		{
			const GameValue Candidate = EquipmentLogic::SelectLevelDrop(Runtime, Level, Difficulty);

			if (Candidate)
			{
				LevelDropGranted = true;
				DropEquipment(Runtime, Self, EnemyActor, Candidate);
				continue;
			}
		}

		const GameValue DropBonus = HeroStatsLogic::GetDropRateBonus(Runtime, SaveGameLogic::CurrentHero(Runtime));
		const GameValue OrdinaryDrop = EquipmentLogic::RollClassEquipment(Runtime, Level, DropBonus, Difficulty);

		if (OrdinaryDrop)
		{
			DropEquipment(Runtime, Self, EnemyActor, OrdinaryDrop);
		}
	}

	const GameValue GoldRoll = GameRandomLogic::NextBelow(Runtime, CombatUnits::BasisPoints);
	const bool Boosted = SaveGameLogic::HasRewardBoost(Runtime) != 0;

	if (GoldRoll < Rewards::CoinChance)
	{
		Behavior::CombatDropCoins(
			Runtime, Self, EnemyActor, Boosted ? IntMath::Multiply(Gold, Rewards::BonusGoldMultiplier) : Gold);
	}

	HeroActorLogic::AddExperience(Runtime,
		Runtime.Field(Self, FieldId::CombatHero),
		Boosted ? IntMath::Multiply(Experience, Rewards::BonusExperienceMultiplier) : Experience);
}

bool CombatLogic::HandleInput(Engine& Runtime, GameValue Combat, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Combat, __FUNCTION__);

	if (Runtime.Field(Combat, FieldId::CombatPhase) != 0)
	{
		return WidgetGroupLogic::HandleInput(Runtime, Combat, EventType, ButtonMask);
	}

	GameValue Hero = Runtime.Field(Combat, FieldId::CombatHero);

	if (EventType == 2)
	{
		if (ButtonMask == 1 || ButtonMask == 2048)
		{
			HeroActorLogic::Move(
				Runtime, Hero, 0, -Runtime.MoveDistance(BattleSpriteLogic::GetMoveSpeed(Runtime, Hero), false));
			return false;
		}
		else if (ButtonMask == 2 || ButtonMask == 131072)
		{
			HeroActorLogic::Move(
				Runtime, Hero, 0, Runtime.MoveDistance(BattleSpriteLogic::GetMoveSpeed(Runtime, Hero), false));
			return false;
		}
		else if (ButtonMask == 4 || ButtonMask == 8192 || ButtonMask == 8 || ButtonMask == 32768)
		{
			GameValue Speed = BattleSpriteLogic::GetMoveSpeed(Runtime, Hero);
			const GameValue Distance =
				Runtime.MoveDistance(IntMath::Add(Speed, Behavior::HeroActorHorizontalBonus(Runtime, Hero)), true);
			bool Left = ButtonMask == 4 || ButtonMask == 8192;
			HeroActorLogic::Move(Runtime, Hero, Left ? IntMath::Subtract(0, Distance) : Distance, 0);
			return false;
		}
		else if (ButtonMask == 16 || ButtonMask == 16384)
		{
			Behavior::CombatAttack(Runtime, Combat);
		}
	}
	else if (EventType == 1)
	{
		GameValue Bar = Runtime.Field(Combat, FieldId::CombatSkillBar);
		int Slot = -1;

		switch (ButtonMask)
		{
			case 64:
			{
				GameValue Story = SaveGameLogic::ReadProgress(Runtime);
				GameValue Chapter = ProgressDataLogic::Chapter(Runtime, Story);
				bool Locked = Chapter >= 81 && Runtime.Field(Combat, FieldId::CombatFadeActive) &&
					Runtime.Field(Combat, FieldId::CombatControlsLocked);
				GameValue Menu = Runtime.New(Kind::GameMenu);
				bool CanReturn = !Locked && Behavior::CombatCanReturnToTown(Runtime, Combat);
				GameMenuLogic::BuildGameMenu(Runtime, Menu, CanReturn);
				MenuFlow::Attach(Runtime, Combat, Menu);
				return false;
			}
			case 4096:
			{
				PotionButtonLogic::CycleShortcut(Runtime, Bar);
				return false;
			}
			case 262144:
			{
				Slot = 0;
				break;
			}
			case 1048576:
			{
				Slot = 1;
				break;
			}
			case 524288:
			{
				Slot = 2;
				break;
			}
			case 2097152:
			{
				Slot = 3;
				break;
			}
			default:
			{
				return false;
			}
		}

		GameValue Skill = SaveGameLogic::ReadSkill(Runtime, Slot);
		Behavior::HeroActorUseSkill(Runtime, Hero, Skill);
		PotionButtonLogic::SelectShortcut(Runtime, Bar, Slot);
		return false;
	}

	return WidgetGroupLogic::HandleInput(Runtime, Combat, EventType, ButtonMask);
}

void CombatLogic::IncrementCombo(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ComboDisplayLogic::Increment(Runtime, Runtime.Field(Self, FieldId::CombatComboDisplay));
}

void CombatLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	const GameValue BattlefieldData = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.FillRows(BattlefieldData, 0, Kind::ArrayOfShort, GameTables::CombatBattlefieldData);
	Runtime.Static(Kind::Combat, Shared::CombatBattlefieldData) = BattlefieldData;
	const GameValue BattleNames = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.Fill(BattleNames,
		0,
		{Runtime.Intern(GameResource::AssetMusicSlMid),
			Runtime.Intern(GameResource::AssetMusicDxMid),
			Runtime.Intern(GameResource::AssetMusicYsMid),
			Runtime.Intern(GameResource::AssetMusicRyMid),
			Runtime.Intern(GameResource::AssetMusicSdMid),
			Runtime.Intern(GameResource::AssetMusicDcMid)});
	Runtime.Static(Kind::Combat, Shared::CombatBattleNames) = BattleNames;
}

bool CombatLogic::IsFadeActive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatFadeActive);
}

void CombatLogic::LoadBattlefield(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	Runtime.Field(Self, FieldId::CombatFadeActive) = 0;
	const GameValue BattleLayer = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, BattleLayer);
	Runtime.Field(Self, FieldId::CombatBattleLayer) = BattleLayer;
	Behavior::WidgetGroupAddChild(Runtime, Self, BattleLayer);
	const GameValue SceneOverlay = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, SceneOverlay);
	Runtime.Field(Self, FieldId::CombatSceneOverlay) = SceneOverlay;
	Behavior::WidgetGroupAddChild(Runtime, Self, SceneOverlay);
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetBladeHitXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetSmockXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetCreateMonsterXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetArrowCommXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetEffectBosssiwangXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJbXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetLevelupXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetZTYUNXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetZTICEXma)));
	AnimationClipLogic::LoadSheets(
		Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetGHHOYXma)));

	switch (int(HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime))))
	{
		case 0:
		{
			AnimationClipLogic::LoadSheets(
				Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetDg111Xma)));
			break;
		}
		case 1:
		{
			AnimationClipLogic::LoadSheets(
				Runtime, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetDg111Xma)));
			break;
		}
		default:
		{
			break;
		}
	}

	Behavior::CombatLoadBattlefield(Runtime, Self);
	Behavior::CombatSpawnHero(Runtime, Self);
	Behavior::CombatPlaceEnemies(Runtime, Self);
	Behavior::CombatSetupBattleHud(Runtime, Self);
	Behavior::CombatCreateExits(Runtime, Self);
}

void CombatLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	WidgetGroupLogic::ClearChildren(Runtime, Self);
	Runtime.Field(Self, FieldId::CombatBattleHud) = 0;
	Runtime.Field(Self, FieldId::CombatBattleHotbar) = 0;
	Runtime.Field(Self, FieldId::CombatComboDisplay) = 0;
	Runtime.Field(Self, FieldId::CombatSkillBar) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatArena));
	Runtime.Field(Self, FieldId::CombatArena) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatEnemyLayer));
	Runtime.Field(Self, FieldId::CombatEnemyLayer) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatEffectLayer));
	Runtime.Field(Self, FieldId::CombatEffectLayer) = 0;
	AnimationClipLogic::ReleaseSheets(
		Runtime, AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::CombatHero)));
	Runtime.Field(Self, FieldId::CombatHero) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatBattleLayer));
	Runtime.Field(Self, FieldId::CombatBattleLayer) = 0;
	WidgetGroupLogic::ClearChildren(Runtime, Runtime.Field(Self, FieldId::CombatSceneOverlay));
	Runtime.Field(Self, FieldId::CombatSceneOverlay) = 0;
}

void CombatLogic::OnEnemyDefeated(Engine& Runtime, GameValue Self, GameValue IncomingEnemyActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue UpdatedDefeatCount = IntMath::Add(Runtime.Field(Self, FieldId::CombatEnemiesDefeated), 1);
	Runtime.Field(Self, FieldId::CombatEnemiesDefeated) = UpdatedDefeatCount;

	if (BattlefieldLogic::CountVisibleEnemies(Runtime, Runtime.Field(Self, FieldId::CombatArena)) > 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::CombatFadeActive) != 0)
	{
		return;
	}

	Behavior::CombatPrepareEncounter(Runtime, Self);
	Runtime.Field(Self, FieldId::CombatFadeActive) = 1;
}

void CombatLogic::OnHeroLevelUp(Engine& Runtime, GameValue Self, GameValue HeroActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatBattleHud) == 0)
	{
		return;
	}

	const GameValue BattleHud = Runtime.Field(Self, FieldId::CombatBattleHud);
	BattleHudLogic::SetLevel(Runtime, BattleHud, HeroActorLogic::GetLevel(Runtime, HeroActor));
}

void CombatLogic::PlaceDroppedItem(
	Engine& Runtime, GameValue Self, GameValue IncomingPoint, GameValue IncomingEquipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::PlaceEnemies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::PrepareBattle(Engine& Runtime, GameValue Self, GameValue StageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::CombatStageIndex) = StageIndex;
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
}

void CombatLogic::PrepareEncounter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::RecordCombo(Engine& Runtime, GameValue Self, GameValue ComboCount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatBestCombo) =
		std::max<GameValue>(Runtime.Field(Self, FieldId::CombatBestCombo), ComboCount);
}

void CombatLogic::RefreshShortcuts(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PotionButtonLogic::CycleShortcut(Runtime, Runtime.Field(Self, FieldId::CombatSkillBar));
}

void CombatLogic::ResetPhase(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatPhase) = 0;
}

void CombatLogic::ReturnToWorldMap(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatStageIndex) == 24)
	{
		const int ChapterIndex = int(ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

		if (ChapterIndex == 81 || ChapterIndex == 82 || ChapterIndex == 83 || ChapterIndex == 84 ||
			ChapterIndex == 85 || ChapterIndex == 86 || ChapterIndex == 87 || ChapterIndex == 88 || ChapterIndex == 89)
		{
			const GameValue BattleDialogue = Runtime.New(Kind::BattleDialogue);
			BattleDialogueLogic::PrepareBattleDialogue(Runtime,
				BattleDialogue,
				Self,
				ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
			Behavior::WidgetGroupAddChild(Runtime, Self, BattleDialogue);
			Runtime.Field(Self, FieldId::CombatPhase) = 2;
			return;
		}
		else
		{
			const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
			const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
			const GameValue WorldScene = Runtime.New(Kind::WorldScene);
			WorldSceneLogic::PrepareWorldScene(Runtime, WorldScene);
			SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, WorldScene);
			Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
			return;
		}
	}

	const GameValue WidgetParentScene3 = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue SceneTransition2 = Runtime.New(Kind::SceneTransition);
	const GameValue WorldScene2 = Runtime.New(Kind::WorldScene);
	WorldSceneLogic::PrepareWorldScene(Runtime, WorldScene2);
	SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition2, WorldScene2);
	Behavior::WidgetGroupAddChild(Runtime, WidgetParentScene3, SceneTransition2);
}

void CombatLogic::SetBoundsY(Engine& Runtime, GameValue Self, GameValue Bounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatBounds) = Bounds;
}

void CombatLogic::SetupBattleHud(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BattleHud = Runtime.New(Kind::BattleHud);
	BattleHudLogic::BuildBattleHud(Runtime, BattleHud, Self, Runtime.Field(Self, FieldId::CombatHero));
	Runtime.Field(Self, FieldId::CombatBattleHud) = BattleHud;
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::CombatBattleHud),
		LayoutRules::CombatSetupBattleHudMoveToTargetX,
		LayoutRules::CombatSetupBattleHudMoveToTargetY);
	const GameValue SceneOverlay = Runtime.Field(Self, FieldId::CombatSceneOverlay);
	Behavior::WidgetGroupAddChild(Runtime, SceneOverlay, Runtime.Field(Self, FieldId::CombatBattleHud));
	const GameValue BattleHotbar = Runtime.New(Kind::BattleHotbar);
	BattleHotbarLogic::BuildBattleHotbar(Runtime, BattleHotbar, Self, 0);
	Runtime.Field(Self, FieldId::CombatBattleHotbar) = BattleHotbar;
	const GameValue BattleHotbar2 = Runtime.Field(Self, FieldId::CombatBattleHotbar);
	WidgetLogic::MoveTo(Runtime,
		BattleHotbar2,
		LayoutRules::CombatSetupBattleHudMoveToTargetXStep2,
		IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
			LayoutRules::CombatSetupBattleHudHeightInset));
	const GameValue SceneOverlay2 = Runtime.Field(Self, FieldId::CombatSceneOverlay);
	Behavior::WidgetGroupAddChild(Runtime, SceneOverlay2, Runtime.Field(Self, FieldId::CombatBattleHotbar));
	const GameValue ComboDisplay = Runtime.New(Kind::ComboDisplay);
	ComboDisplayLogic::BuildComboDisplay(Runtime, ComboDisplay, Self);
	Runtime.Field(Self, FieldId::CombatComboDisplay) = ComboDisplay;
	const GameValue ComboDisplay2 = Runtime.Field(Self, FieldId::CombatComboDisplay);
	WidgetLogic::MoveTo(Runtime,
		ComboDisplay2,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::CombatSetupBattleHudWidthInset),
		LayoutRules::CombatSetupBattleHudMoveToTargetYStep2);
	const GameValue SceneOverlay3 = Runtime.Field(Self, FieldId::CombatSceneOverlay);
	Behavior::WidgetGroupAddChild(Runtime, SceneOverlay3, Runtime.Field(Self, FieldId::CombatComboDisplay));
	const GameValue PotionButton = Runtime.New(Kind::PotionButton);
	PotionButtonLogic::BuildPotionButton(Runtime, PotionButton, Self, Runtime.Field(Self, FieldId::CombatHero));
	Runtime.Field(Self, FieldId::CombatSkillBar) = PotionButton;
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::CombatSkillBar),
		LayoutRules::CombatSetupBattleHudMoveToTargetXStep3,
		LayoutRules::CombatSetupBattleHudMoveToTargetYStep3);
	const GameValue SceneOverlay4 = Runtime.Field(Self, FieldId::CombatSceneOverlay);
	Behavior::WidgetGroupAddChild(Runtime, SceneOverlay4, Runtime.Field(Self, FieldId::CombatSkillBar));
	const GameValue MapBanner = Runtime.New(Kind::MapBanner);
	MapBannerLogic::BuildMapBanner(Runtime, MapBanner);
	Runtime.Field(Self, FieldId::CombatMapBanner) = MapBanner;
	const GameValue MapBanner2 = Runtime.Field(Self, FieldId::CombatMapBanner);
	WidgetLogic::MoveTo(Runtime,
		MapBanner2,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::CombatSetupBattleHudWidthInsetStep2),
		LayoutRules::CombatSetupBattleHudMoveToTargetYStep4);
	const GameValue SceneOverlay5 = Runtime.Field(Self, FieldId::CombatSceneOverlay);
	Behavior::WidgetGroupAddChild(Runtime, SceneOverlay5, Runtime.Field(Self, FieldId::CombatMapBanner));
	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(
		Runtime, Picture, Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsMainLeft));
	WidgetLogic::MoveTo(Runtime, Picture, 0, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	PictureLogic::SetAnchor(Runtime, Picture, 36);
	Behavior::WidgetGroupAddChild(Runtime, Runtime.Field(Self, FieldId::CombatSceneOverlay), Picture);
	const GameValue Picture2 = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(
		Runtime, Picture2, Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsMainRight));
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	WidgetLogic::MoveTo(
		Runtime, Picture2, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	PictureLogic::SetAnchor(Runtime, Picture2, 40);
	Behavior::WidgetGroupAddChild(Runtime, Runtime.Field(Self, FieldId::CombatSceneOverlay), Picture2);
}

void CombatLogic::SetWidgetX(Engine& Runtime, GameValue Self, GameValue Widget)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatWidget) = Widget;
}

void CombatLogic::ShowEnemyHealth(Engine& Runtime, GameValue Self, GameValue EnemyActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleHotbarLogic::ShowEnemy(Runtime, Runtime.Field(Self, FieldId::CombatBattleHotbar), EnemyActor);
}

void CombatLogic::SpawnHero(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue CombatLogic::StageLowerLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Stages = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	const GameValue MinimumLevel = Runtime.Field(
		Runtime.At(Stages, Runtime.Field(Self, FieldId::CombatStageIndex)), FieldId::StageDefinitionMinimumLevel);
	return IntMath::Add(
		MinimumLevel, IntMath::Multiply(CombatRules::LevelsPerDifficulty, SaveGameLogic::GetDifficulty(Runtime)));
}

GameValue CombatLogic::StageUpperLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Stages = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	const GameValue MaximumLevel = Runtime.Field(
		Runtime.At(Stages, Runtime.Field(Self, FieldId::CombatStageIndex)), FieldId::StageDefinitionMaximumLevel);
	return IntMath::Add(
		MaximumLevel, IntMath::Multiply(CombatRules::LevelsPerDifficulty, SaveGameLogic::GetDifficulty(Runtime)));
}

void CombatLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatWidget) == 0)
	{
		if (Runtime.Field(Self, FieldId::CombatHero) == 0)
		{
			return;
		}

		CombatLogic::CreateDirectionPrompt(
			Runtime, Self, HeroActorLogic::HeroScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero)));
		return;
	}

	CombatLogic::CreateDirectionPrompt(
		Runtime, Self, Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::CombatWidget)));
}

void DungeonLogic::AddQuestDialogue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DungeonTilesLogic::LoadRoom(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles));

	if (DungeonTilesLogic::IsFirstRoom(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)) != 0)
	{
		return;
	}

	for (GameValue ExitGateIndex = 0; ExitGateIndex < Runtime.Length(Runtime.Field(Self, FieldId::DungeonExitGates));
		ExitGateIndex = IntMath::Add(ExitGateIndex, 1))
	{
		ExitGateLogic::Open(Runtime, Runtime.At(Runtime.Field(Self, FieldId::DungeonExitGates), ExitGateIndex));
	}

	switch (int(Runtime.Field(Self, FieldId::CombatStageIndex)))
	{
		case 5:
		{
			const int ChapterIndex = int(ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

			if (ChapterIndex == 20 || ChapterIndex == 21 || ChapterIndex == 22)
			{
				const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
				const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
				QuestDialogueLogic::BuildQuestDialogue(
					Runtime, QuestDialogue, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
				Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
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

void DungeonLogic::AddRetreatPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatDefeatRecorded) != 0)
	{
		return;
	}

	const GameValue HeroRecord = SaveGameLogic::ReadHeroRecord(Runtime);
	HeroRecordLogic::SetDefeatCount(Runtime,
		HeroRecord,
		IntMath::Add(HeroRecordLogic::GetDefeatCount(Runtime, SaveGameLogic::ReadHeroRecord(Runtime)), 1));
	const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue RetreatPanel = Runtime.New(Kind::RetreatPanel);
	RetreatPanelLogic::PrepareRetreatPanel(Runtime, RetreatPanel, Self);
	Behavior::WidgetGroupAddChild(Runtime, ParentScene, RetreatPanel);
	Runtime.Field(Self, FieldId::CombatDefeatRecorded) = 1;
}

void DungeonLogic::AddStageResults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::CombatPhase) = 0;
	Runtime.Field(Self, FieldId::CombatControlsLocked) = 1;
	const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue StageResults = Runtime.New(Kind::StageResults);
	StageResultsLogic::PrepareStageResults(Runtime, StageResults, Self);
	Behavior::WidgetGroupAddChild(Runtime, ParentScene, StageResults);
}

void DungeonLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue CanAttack = 1;

	for (GameValue ExitGateIndex = 0; ExitGateIndex < Runtime.Length(Runtime.Field(Self, FieldId::DungeonExitGates));
		ExitGateIndex = IntMath::Add(ExitGateIndex, 1))
	{
		if (ExitGateLogic::IsReady(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::DungeonExitGates), ExitGateIndex)) != 0)
		{
			CanAttack = 0;
			DungeonLogic::ChangeRoom(Runtime,
				Self,
				ExitGateLogic::GetGateState(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::DungeonExitGates), ExitGateIndex)));
		}
	}

	if (CanAttack == 0)
	{
		return;
	}

	Behavior::CombatantStartAttack(Runtime, Runtime.Field(Self, FieldId::CombatHero));
}

void DungeonLogic::ChangeRoom(Engine& Runtime, GameValue Self, GameValue ExitDirection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DungeonTilesLogic::MoveRoom(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles), ExitDirection);
	Runtime.Field(Self, FieldId::DungeonExitGates) = 0;
	CombatLogic::AddScreenFade(Runtime, Self, ExitDirection);

	switch (int(ExitDirection))
	{
		case 0:
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
			const GameValue BackdropY =
				BattleBackgroundLogic::BackdropY(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground));
			WidgetLogic::MoveTo(Runtime,
				Hero,
				BackdropY,
				IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
					LayoutRules::DungeonChangeRoomHeightInset));
			break;
		}
		case 1:
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
			WidgetLogic::MoveTo(Runtime,
				Hero,
				BattleBackgroundLogic::BackdropX(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground)),
				LayoutRules::DungeonChangeRoomMoveToTargetY);
			break;
		}
		case 2:
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
			const GameValue EntryX =
				IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
					LayoutRules::DungeonChangeRoomWidthInset);
			WidgetLogic::MoveTo(Runtime,
				Hero,
				EntryX,
				IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
			break;
		}
		case 3:
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
			WidgetLogic::MoveTo(Runtime,
				Hero,
				LayoutRules::DungeonChangeRoomMoveToTargetX,
				IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
			break;
		}
		default:
		{
			break;
		}
	}

	CombatLogic::CreateDirectionPrompt(
		Runtime, Self, HeroActorLogic::HeroScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero)));

	for (GameValue LootCollectionSIndex = 0; LootCollectionSIndex <
		LootCollectionLogic::DroppedItemCount(Runtime, Runtime.Field(Self, FieldId::DungeonLootCollection));
		LootCollectionSIndex = IntMath::Add(LootCollectionSIndex, 1))
	{
		const GameValue DroppedItemAt = LootCollectionLogic::DroppedItemAt(
			Runtime, Runtime.Field(Self, FieldId::DungeonLootCollection), LootCollectionSIndex);

		if (GroundItemLogic::ContainsPoint(Runtime,
				DroppedItemAt,
				DungeonTilesLogic::GetCurrentCell(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles))) != 0)
		{
			const GameValue Arena = Runtime.Field(Self, FieldId::CombatArena);
			const GameValue LootLayer = Runtime.New(Kind::LootLayer);
			LootLayerLogic::InitializeLootLayerState(Runtime, LootLayer, Self, DroppedItemAt);
			BattlefieldLogic::AddChild(Runtime, Arena, LootLayer);
		}
	}

	for (GameValue LootCollectionSIndex2 = 0; LootCollectionSIndex2 <
		LootCollectionLogic::CoinCount(Runtime, Runtime.Field(Self, FieldId::DungeonLootCollection));
		LootCollectionSIndex2 = IntMath::Add(LootCollectionSIndex2, 1))
	{
		const GameValue CoinAt = LootCollectionLogic::CoinAt(
			Runtime, Runtime.Field(Self, FieldId::DungeonLootCollection), LootCollectionSIndex2);

		if (CombatPointLogic::ContainsPoint(Runtime,
				CoinAt,
				DungeonTilesLogic::GetCurrentCell(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles))) != 0)
		{
			const GameValue Arena = Runtime.Field(Self, FieldId::CombatArena);
			const GameValue CoinSprite = Runtime.New(Kind::CoinSprite);
			CoinSpriteLogic::InitializeCoinSpriteState(Runtime, CoinSprite, Self, CoinAt);
			BattlefieldLogic::AddChild(Runtime, Arena, CoinSprite);
		}
	}
}

void DungeonLogic::CheckChapterDialogue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue DialogueTriggered = 0;

	const int ChapterIndex = int(ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));

	if (ChapterIndex == 16 || ChapterIndex == 17)
	{
		if (Runtime.Field(Self, FieldId::CombatStageIndex) == 4)
		{
			DialogueTriggered = 1;
		}
	}
	else
	{
		switch (ChapterIndex)
		{
			case 1:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 0)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 5:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 1)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 25:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 5)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 28:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 6)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 34:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 9)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 40:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 10)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 49:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 13)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 54:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 14)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 60:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 17)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 63:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 18)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			case 70:
			{
				if (Runtime.Field(Self, FieldId::CombatStageIndex) == 21)
				{
					DialogueTriggered = 1;
				}

				break;
			}
			default:
			{
				break;
			}
		}
	}

	if (DialogueTriggered == 0)
	{
		DungeonLogic::AddQuestDialogue(Runtime, Self);
		DungeonLogic::AddStageResults(Runtime, Self);
		return;
	}

	const GameValue BattleDialogue = Runtime.New(Kind::BattleDialogue);
	BattleDialogueLogic::PrepareBattleDialogue(
		Runtime, BattleDialogue, Self, ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
	Behavior::WidgetGroupAddChild(Runtime, Self, BattleDialogue);
	Runtime.Field(Self, FieldId::CombatPhase) = 2;
}

void DungeonLogic::CreateExits(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RoomVisited =
		DungeonTilesLogic::IsRoomVisited(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles));
	const GameValue ExitLayouts = Runtime.Static(Kind::BattleBackground, Shared::BattleBackgroundExitLayouts);
	const GameValue DungeonTile = Runtime.At(
		ExitLayouts, DungeonTilesLogic::CurrentTile(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)));
	Runtime.Field(Self, FieldId::DungeonExitGates) = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(DungeonTile));

	for (GameValue ExitGateIndex = 0; ExitGateIndex < Runtime.Length(Runtime.Field(Self, FieldId::DungeonExitGates));
		ExitGateIndex = IntMath::Add(ExitGateIndex, 1))
	{
		switch (int(Runtime.At(DungeonTile, ExitGateIndex)))
		{
			case 0:
			{
				const GameValue EnemyLayer = CombatLogic::GetEnemyLayer(Runtime, Self);
				const GameValue ExitGates = Runtime.Field(Self, FieldId::DungeonExitGates);
				const GameValue ExitGate = Runtime.New(Kind::ExitGate);
				const GameValue ExitTile = Runtime.At(DungeonTile, ExitGateIndex);
				ExitGateLogic::InitializeExitGateState(Runtime,
					ExitGate,
					Self,
					ExitTile,
					BattleBackgroundLogic::BackdropX(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground)),
					-4,
					LayoutRules::DungeonCreateExitsExitGateOffsetX,
					LayoutRules::DungeonCreateExitsExitGateOffsetY,
					RoomVisited);
				Runtime.At(ExitGates, ExitGateIndex) = ExitGate;
				Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, ExitGate);
				break;
			}
			case 1:
			{
				const GameValue EnemyLayer = CombatLogic::GetEnemyLayer(Runtime, Self);
				const GameValue ExitGates = Runtime.Field(Self, FieldId::DungeonExitGates);
				const GameValue ExitGate = Runtime.New(Kind::ExitGate);
				const GameValue ExitTile = Runtime.At(DungeonTile, ExitGateIndex);
				const GameValue BackdropY =
					BattleBackgroundLogic::BackdropY(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground));
				ExitGateLogic::InitializeExitGateState(Runtime,
					ExitGate,
					Self,
					ExitTile,
					BackdropY,
					IntMath::Add(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
						LayoutRules::DungeonCreateExitsHeightOffset),
					LayoutRules::DungeonCreateExitsExitGateOffsetX,
					LayoutRules::DungeonCreateExitsExitGateOffsetY,
					RoomVisited);
				Runtime.At(ExitGates, ExitGateIndex) = ExitGate;
				Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, ExitGate);
				break;
			}
			case 2:
			{
				const GameValue EnemyLayer = CombatLogic::GetEnemyLayer(Runtime, Self);
				const GameValue ExitGates = Runtime.Field(Self, FieldId::DungeonExitGates);
				const GameValue ExitGate = Runtime.New(Kind::ExitGate);
				const GameValue ExitTile = Runtime.At(DungeonTile, ExitGateIndex);
				ExitGateLogic::InitializeExitGateState(Runtime,
					ExitGate,
					Self,
					ExitTile,
					4,
					IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1),
					LayoutRules::DungeonCreateExitsExitGateOffsetXStep2,
					LayoutRules::DungeonCreateExitsExitGateOffsetYStep2,
					RoomVisited);
				Runtime.At(ExitGates, ExitGateIndex) = ExitGate;
				Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, ExitGate);
				break;
			}
			case 3:
			{
				const GameValue EnemyLayer = CombatLogic::GetEnemyLayer(Runtime, Self);
				const GameValue ExitGates = Runtime.Field(Self, FieldId::DungeonExitGates);
				const GameValue ExitGate = Runtime.New(Kind::ExitGate);
				const GameValue ExitTile = Runtime.At(DungeonTile, ExitGateIndex);
				const GameValue RightGateX =
					IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
						LayoutRules::DungeonCreateExitsWidthInset);
				ExitGateLogic::InitializeExitGateState(Runtime,
					ExitGate,
					Self,
					ExitTile,
					RightGateX,
					IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1),
					LayoutRules::DungeonCreateExitsExitGateOffsetXStep2,
					LayoutRules::DungeonCreateExitsExitGateOffsetYStep2,
					RoomVisited);
				Runtime.At(ExitGates, ExitGateIndex) = ExitGate;
				Behavior::WidgetGroupAddChild(Runtime, EnemyLayer, ExitGate);
				break;
			}
			default:
			{
				break;
			}
		}
	}
}

void DungeonLogic::DropCoins(Engine& Runtime, GameValue Self, GameValue DropOrigin, GameValue CoinCount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	// The reward roll and multipliers are already applied by GrantDefeatRewards.
	GrantCoins(Runtime, Self, CoinCount);
}

GameValue DungeonLogic::GetMapHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::DungeonMapHeight);
}

GameValue DungeonLogic::GetMapWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::DungeonMapWidth);
}

bool DungeonLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatPhase) == 0)
	{
		switch (int(EventType))
		{
			case 1:
			{
				if (ButtonMask == 65536)
				{
					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue DungeonMap = Runtime.New(Kind::DungeonMap);
					DungeonMapLogic::PrepareDungeonMap(
						Runtime, DungeonMap, Runtime.Field(Self, FieldId::DungeonDungeonTiles));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, DungeonMap);
					return false;
				}

				break;
			}
			default:
			{
				break;
			}
		}
	}

	return CombatLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void DungeonLogic::LoadBattlefield(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Stages = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	const GameValue PreviewIndex = Runtime.Field(
		Runtime.At(Stages, Runtime.Field(Self, FieldId::CombatStageIndex)), FieldId::StageDefinitionPreviewIndex);
	const GameValue EntranceX =
		IntMath::Add(Runtime.At(Runtime.At(CombatLogic::GetBattlefieldData(Runtime), PreviewIndex), 0), 8);
	const GameValue EntranceY =
		IntMath::Subtract(Runtime.At(Runtime.At(CombatLogic::GetBattlefieldData(Runtime), PreviewIndex), 1), 16);
	const GameValue BattleBackground = Runtime.New(Kind::BattleBackground);
	BattleBackgroundLogic::InitializeBattleBackgroundState(Runtime,
		BattleBackground,
		Self,
		PreviewIndex,
		DungeonTilesLogic::CurrentTile(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)));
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
		EntranceX,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		EntranceY);
	Runtime.Field(Self, FieldId::CombatEnemyLayer) = WidgetGroup;
	Behavior::WidgetGroupAddChild(Runtime, StripAt, WidgetGroup);
	const GameValue StripAt2 =
		LayerViewportLogic::GetStripAt(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), BackdropType);
	const GameValue Battlefield = Runtime.New(Kind::Battlefield);
	BattlefieldLogic::InitializeBattlefieldState(Runtime,
		Battlefield,
		0,
		EntranceX,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		EntranceY);
	Runtime.Field(Self, FieldId::CombatArena) = Battlefield;
	Behavior::WidgetGroupAddChild(Runtime, StripAt2, Battlefield);
	const GameValue StripAt3 =
		LayerViewportLogic::GetStripAt(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), BackdropType);
	const GameValue EffectLayer = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		EffectLayer,
		0,
		EntranceX,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		EntranceY);
	Runtime.Field(Self, FieldId::CombatEffectLayer) = EffectLayer;
	Behavior::WidgetGroupAddChild(Runtime, StripAt3, EffectLayer);
}

void DungeonLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::DungeonDungeonTiles) = 0;
	CombatLogic::OnDetach(Runtime, Self, WidgetGroup);
}

void DungeonLogic::OnEnemyDefeated(Engine& Runtime, GameValue Self, GameValue EnemyActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::OnEnemyDefeated(Runtime, Self, EnemyActor);
}

void DungeonLogic::PlaceDroppedItem(Engine& Runtime, GameValue Self, GameValue Point, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::AddToBag(Runtime, Equipment))
	{
		Behavior::CombatAddFloatingLabel(Runtime, Self, Equipment);
		return;
	}

	// Keep only unclaimed equipment in the room collection. It remains recoverable on re-entry.

	const GameValue CurrentCell =
		DungeonTilesLogic::GetCurrentCell(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles));
	const GameValue X = Runtime.Field(Point, FieldId::PointX);
	Runtime.Field(Point, FieldId::PointX) = IntMath::Add(X,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::DungeonPlaceDroppedItemXMinimum, RandomRanges::DungeonPlaceDroppedItemXMaximum));
	const GameValue Y = Runtime.Field(Point, FieldId::PointY);
	Runtime.Field(Point, FieldId::PointY) = IntMath::Add(Y,
		GameRandomLogic::NextInRange(
			Runtime, RandomRanges::DungeonPlaceDroppedItemYMinimum, RandomRanges::DungeonPlaceDroppedItemYMaximum));
	const GameValue GroundItem = Runtime.New(Kind::GroundItem);
	GroundItemLogic::InitializeGroundItemState(Runtime, GroundItem, Equipment, CurrentCell, Point);
	const GameValue Arena = Runtime.Field(Self, FieldId::CombatArena);
	const GameValue LootLayer = Runtime.New(Kind::LootLayer);
	LootLayerLogic::InitializeLootLayerState(Runtime, LootLayer, Self, GroundItem);
	BattlefieldLogic::AddChild(Runtime, Arena, LootLayer);
	LootCollectionLogic::AddDroppedItem(Runtime, Runtime.Field(Self, FieldId::DungeonLootCollection), GroundItem);
}

void DungeonLogic::PlaceEnemies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatStageIndex) == 4 &&
		DungeonTilesLogic::IsFirstRoom(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)) != 0)
	{
		const GameValue Arena = Runtime.Field(Self, FieldId::CombatArena);
		const GameValue SummonSprite = Runtime.New(Kind::SummonSprite);
		const GameValue ArenaCenterX =
			IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1);
		SummonSpriteLogic::SpawnSummonSprite(Runtime,
			SummonSprite,
			ArenaCenterX,
			IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
		BattlefieldLogic::AddChild(Runtime, Arena, SummonSprite);
	}

	const GameValue Stages = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	const GameValue Count = Runtime.Length(Runtime.Field(
		Runtime.At(Stages, Runtime.Field(Self, FieldId::CombatStageIndex)), FieldId::StageDefinitionEncounters));
	const GameValue Stages2 = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	const GameValue MinimumLevel = Runtime.Field(
		Runtime.At(Stages2, Runtime.Field(Self, FieldId::CombatStageIndex)), FieldId::StageDefinitionMinimumLevel);
	const GameValue AdjustedMinimumLevel = IntMath::Add(
		MinimumLevel, IntMath::Multiply(SaveGameLogic::GetDifficulty(Runtime), CombatRules::LevelsPerDifficulty));
	const GameValue Stages3 = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	const GameValue MaximumLevel = Runtime.Field(
		Runtime.At(Stages3, Runtime.Field(Self, FieldId::CombatStageIndex)), FieldId::StageDefinitionMaximumLevel);
	const GameValue Index = IntMath::Add(
		MaximumLevel, IntMath::Multiply(SaveGameLogic::GetDifficulty(Runtime), CombatRules::LevelsPerDifficulty));
	const GameValue Stages4 = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	const GameValue Encounters = Runtime.Field(
		Runtime.At(Stages4, Runtime.Field(Self, FieldId::CombatStageIndex)), FieldId::StageDefinitionEncounters);
	const GameValue AdjustedIndex = IntMath::Subtract(Index, AdjustedMinimumLevel);
	const GameValue Table = Runtime.Matrix(Kind::ArrayOfLong, {Count, AdjustedIndex});
	const GameValue Table2 = Runtime.Matrix(Kind::ArrayOfLong, {Count, AdjustedIndex});
	const GameValue Table3 = Runtime.Matrix(Kind::ArrayOfLong, {Count, AdjustedIndex});

	for (GameValue CharacterIndex = 0; CharacterIndex < Count; CharacterIndex = IntMath::Add(CharacterIndex, 1))
	{
		const GameValue EncounterIndex = Runtime.At(Encounters, CharacterIndex);
		const GameValue Encounter =
			Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEncounters), EncounterIndex);
		const GameValue ScaledEncounter = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionPlacement), CombatUnits::BasisPoints);
		Runtime.At(Table, CharacterIndex) = EnemyActorLogic::BuildFirstPath(Runtime,
			ScaledEncounter,
			IntMath::Multiply(
				Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnPosition), CombatUnits::BasisPoints),
			AdjustedMinimumLevel,
			Index);
		const GameValue ScaledEncounter2 = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnType), CombatUnits::BasisPoints);
		Runtime.At(Table2, CharacterIndex) = EnemyActorLogic::BuildSecondPath(Runtime,
			ScaledEncounter2,
			IntMath::Multiply(Runtime.Field(Encounter, FieldId::EncounterDefinitionWaveType), CombatUnits::BasisPoints),
			AdjustedMinimumLevel,
			Index);
		const GameValue ScaledEncounter3 = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnGroup), CombatUnits::BasisPoints);
		Runtime.At(Table3, CharacterIndex) = EnemyActorLogic::BuildThirdPath(Runtime,
			ScaledEncounter3,
			IntMath::Multiply(
				Runtime.Field(Encounter, FieldId::EncounterDefinitionWaveGroup), CombatUnits::BasisPoints),
			AdjustedMinimumLevel,
			Index);
	}

	if (DungeonTilesLogic::IsRoomVisited(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)) != 0)
	{
		return;
	}

	GameValue FirstSpawnIndex = -1;
	GameValue SecondSpawnIndex = -1;

	if (DungeonTilesLogic::HasExit(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)) != 0)
	{
		FirstSpawnIndex = GameRandomLogic::NextBelow(Runtime, RandomRanges::DungeonPlaceEnemiesExclusiveMax);
	}

	if (DungeonTilesLogic::IsFirstRoom(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)) != 0)
	{
		SecondSpawnIndex = GameRandomLogic::NextBelow(Runtime, RandomRanges::DungeonPlaceEnemiesExclusiveMax);
	}

	for (GameValue Index2 = 0; Index2 < 8; Index2 = IntMath::Add(Index2, 1))
	{
		if (Index2 != SecondSpawnIndex)
		{
			const GameValue EncounterSlot = GameRandomLogic::NextBelow(Runtime, IntMath::Subtract(Count, 1));
			const GameValue Stages5 = Runtime.Static(Kind::GameData, Shared::GameDataStages);
			const GameValue StageIndexEntry =
				Runtime.At(Runtime.Field(Runtime.At(Stages5, Runtime.Field(Self, FieldId::CombatStageIndex)),
							   FieldId::StageDefinitionEncounters),
					EncounterSlot);
			const GameValue Stages6 = Runtime.Static(Kind::GameData, Shared::GameDataStages);
			const GameValue MinimumLevel2 =
				Runtime.Field(Runtime.At(Stages6, Runtime.Field(Self, FieldId::CombatStageIndex)),
					FieldId::StageDefinitionMinimumLevel);
			const GameValue Stages7 = Runtime.Static(Kind::GameData, Shared::GameDataStages);
			const GameValue BaseLevel = GameRandomLogic::NextInRange(Runtime,
				MinimumLevel2,
				Runtime.Field(Runtime.At(Stages7, Runtime.Field(Self, FieldId::CombatStageIndex)),
					FieldId::StageDefinitionMinimumLevel));
			const GameValue AdjustedNextInRange = IntMath::Add(
				BaseLevel, IntMath::Multiply(SaveGameLogic::GetDifficulty(Runtime), CombatRules::LevelsPerDifficulty));

			const GameValue AdjustedNextInRange3 = IntMath::Subtract(AdjustedNextInRange, AdjustedMinimumLevel);
			const GameValue SpawnForType =
				EnemyActorLogic::SpawnForType(Runtime, Self, StageIndexEntry, AdjustedNextInRange);
			const GameValue Element = Runtime.At(Runtime.At(Table, EncounterSlot), AdjustedNextInRange3);
			const GameValue Element2 = Runtime.At(Runtime.At(Table2, EncounterSlot), AdjustedNextInRange3);
			EnemyActorLogic::SetCombatStats(Runtime,
				SpawnForType,
				AdjustedNextInRange,
				Element,
				Element2,
				Runtime.At(Runtime.At(Table3, EncounterSlot), AdjustedNextInRange3));
			const GameValue RandomOffset = GameRandomLogic::NextInRange(Runtime,
				RandomRanges::DungeonPlaceEnemiesMinimum,
				IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
					LayoutRules::DungeonPlaceEnemiesWidthInset));
			WidgetLogic::MoveTo(Runtime,
				SpawnForType,
				RandomOffset,
				GameRandomLogic::NextInRange(Runtime,
					RandomRanges::DungeonPlaceEnemiesMinimumStep2,
					IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
						LayoutRules::DungeonPlaceEnemiesHeightInset)));
			BattleSpriteLogic::SetHitFlashTicks(Runtime,
				SpawnForType,
				IntMath::Add(
					Timing::EnemySpawnInitialDelayTicks, IntMath::Multiply(Index2, Timing::EnemySpawnSpacingTicks)));
			BattleSpriteLogic::SetRemainingTicks(Runtime,
				SpawnForType,
				IntMath::Add(
					Timing::EnemySpawnInitialDelayTicks, IntMath::Multiply(Index2, Timing::EnemySpawnSpacingTicks)));
			BattlefieldLogic::AddChild(Runtime, Runtime.Field(Self, FieldId::CombatArena), SpawnForType);

			if (DungeonTilesLogic::IsFirstRoom(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)) != 0)
			{
				EnemyActorLogic::SetSpawnIndex(Runtime, SpawnForType, 1000000);
			}
			else
			{
				EnemyActorLogic::SetSpawnIndex(Runtime, SpawnForType, 0);
			}

			if (Index2 == FirstSpawnIndex)
			{
				EnemyActorLogic::AddFlameSprite(Runtime, SpawnForType);
			}
		}
		else
		{
			const GameValue Stages5 = Runtime.Static(Kind::GameData, Shared::GameDataStages);
			const GameValue StageIndexEntry =
				Runtime.At(Runtime.Field(Runtime.At(Stages5, Runtime.Field(Self, FieldId::CombatStageIndex)),
							   FieldId::StageDefinitionEncounters),
					3);
			const GameValue Stages6 = Runtime.Static(Kind::GameData, Shared::GameDataStages);
			const GameValue MaximumLevel2 =
				Runtime.Field(Runtime.At(Stages6, Runtime.Field(Self, FieldId::CombatStageIndex)),
					FieldId::StageDefinitionMaximumLevel);
			const GameValue AdjustedMaximumLevel = IntMath::Add(MaximumLevel2,
				IntMath::Multiply(SaveGameLogic::GetDifficulty(Runtime), CombatRules::LevelsPerDifficulty));
			const GameValue RemainingAdjustedMaximumLevel =
				IntMath::Subtract(AdjustedMaximumLevel, AdjustedMinimumLevel);
			const GameValue SpawnForType =
				EnemyActorLogic::SpawnForType(Runtime, Self, StageIndexEntry, AdjustedMaximumLevel);
			const GameValue Element = Runtime.At(Runtime.At(Table, 3), RemainingAdjustedMaximumLevel);
			const GameValue Element2 = Runtime.At(Runtime.At(Table2, 3), RemainingAdjustedMaximumLevel);
			EnemyActorLogic::SetCombatStats(Runtime,
				SpawnForType,
				AdjustedMaximumLevel,
				Element,
				Element2,
				Runtime.At(Runtime.At(Table3, 3), RemainingAdjustedMaximumLevel));
			BattleSpriteLogic::SetRemainingTicks(
				Runtime, SpawnForType, AttackRules::DungeonPlaceEnemiesNewRemainingTicks);
			BattleSpriteLogic::SetHitFlashTicks(Runtime, SpawnForType, AttackRules::DungeonPlaceEnemiesHitFlashTicks);

			const int TileId =
				int(DungeonTilesLogic::CurrentTile(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)));

			if (TileId == 1 || TileId == 15)
			{
				WidgetLogic::MoveTo(Runtime,
					SpawnForType,
					LayoutRules::DungeonPlaceEnemiesMoveToTargetX,
					IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
			}
			else if (TileId == 2 || TileId == 16)
			{
				if (GameRandomLogic::NextBelow(Runtime, RandomRanges::DungeonPlaceEnemiesExclusiveMaxStep2) == 0)
				{
					WidgetLogic::MoveTo(Runtime,
						SpawnForType,
						LayoutRules::DungeonPlaceEnemiesMoveToTargetX,
						IntMath::ShiftRight(
							WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
				}
				else
				{
					const GameValue EnemyX =
						IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
							LayoutRules::DungeonPlaceEnemiesWidthInsetStep2);
					WidgetLogic::MoveTo(Runtime,
						SpawnForType,
						EnemyX,
						IntMath::ShiftRight(
							WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
				}
			}
			else if (TileId == 3 || TileId == 17)
			{
				const GameValue EnemyX =
					IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
						LayoutRules::DungeonPlaceEnemiesWidthInsetStep2);
				WidgetLogic::MoveTo(Runtime,
					SpawnForType,
					EnemyX,
					IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
			}
			else if (TileId == 4 || TileId == 18)
			{
				if (GameRandomLogic::NextBelow(Runtime, RandomRanges::DungeonPlaceEnemiesExclusiveMaxStep2) == 0)
				{
					WidgetLogic::MoveTo(Runtime,
						SpawnForType,
						LayoutRules::DungeonPlaceEnemiesMoveToTargetX,
						IntMath::ShiftRight(
							WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
				}
				else
				{
					const GameValue EnemyX =
						IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
							LayoutRules::DungeonPlaceEnemiesWidthInsetStep2);
					WidgetLogic::MoveTo(Runtime,
						SpawnForType,
						EnemyX,
						IntMath::ShiftRight(
							WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
				}
			}

			BattlefieldLogic::AddChild(Runtime, Runtime.Field(Self, FieldId::CombatArena), SpawnForType);
		}
	}
}

void DungeonLogic::PrepareDungeon(Engine& Runtime, GameValue Self, GameValue StageIndex, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::PrepareBattle(Runtime,
		Self,
		Runtime.At(
			Runtime.At(Runtime.Static(Kind::StageName, Shared::StageNameNameCoordinates), StageIndex), RoomIndex));
	Runtime.Field(Self, FieldId::DungeonMapWidth) = StageIndex;
	Runtime.Field(Self, FieldId::DungeonMapHeight) = RoomIndex;
	const GameValue DungeonTiles = Runtime.New(Kind::DungeonTiles);
	const GameValue Stages = Runtime.Static(Kind::GameData, Shared::GameDataStages);
	DungeonTilesLogic::InitializeDungeonTilesState(Runtime,
		DungeonTiles,
		Self,
		Runtime.Field(
			Runtime.At(Stages, Runtime.Field(Self, FieldId::CombatStageIndex)), FieldId::StageDefinitionStageCode));
	Runtime.Field(Self, FieldId::DungeonDungeonTiles) = DungeonTiles;
	const GameValue LootCollection = Runtime.New(Kind::LootCollection);
	LootCollectionLogic::InitializeLootCollectionState(Runtime, LootCollection);
	Runtime.Field(Self, FieldId::DungeonLootCollection) = LootCollection;
}

GameValue DungeonLogic::RoomCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return DungeonTilesLogic::CountRooms(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles));
}

void DungeonLogic::SetupBattleHud(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::SetupBattleHud(Runtime, Self);
	const GameValue MapBanner = Runtime.Field(Self, FieldId::CombatMapBanner);
	const GameValue BattleLabels = Runtime.Static(Kind::StageName, Shared::StageNameBattleLabels);
	MapBannerLogic::SetMapName(
		Runtime, MapBanner, Runtime.At(BattleLabels, Runtime.Field(Self, FieldId::CombatStageIndex)));
}

void DungeonLogic::ShowCoinPickup(Engine& Runtime, GameValue Self, GameValue CombatPoint)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::CollectCoinDrop(Runtime, Self, CombatPoint);
	LootCollectionLogic::RemoveCoin(Runtime, Runtime.Field(Self, FieldId::DungeonLootCollection), CombatPoint);
}

void DungeonLogic::ShowItemPickup(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::AddFloatingLabel(Runtime, Self, Equipment);
	LootCollectionLogic::AddItem(Runtime, Runtime.Field(Self, FieldId::DungeonLootCollection), Equipment);
}

void DungeonLogic::SpawnHero(Engine& Runtime, GameValue Self)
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

	const int TileId = int(DungeonTilesLogic::CurrentTile(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles)));

	if (TileId == 1 || TileId == 16)
	{
		const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
		WidgetLogic::MoveTo(Runtime,
			Hero,
			LayoutRules::DungeonSpawnHeroMoveToTargetX,
			IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
	}
	else if (TileId == 2 || TileId == 17)
	{
		const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
		WidgetLogic::MoveTo(Runtime,
			Hero,
			IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1),
			LayoutRules::DungeonSpawnHeroMoveToTargetY);
	}
	else if (TileId == 3 || TileId == 18)
	{
		const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
		const GameValue HeroX =
			IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
				LayoutRules::DungeonSpawnHeroWidthInset);
		WidgetLogic::MoveTo(Runtime,
			Hero,
			HeroX,
			IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
	}
	else if (TileId == 4 || TileId == 19)
	{
		const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
		const GameValue ArenaCenterX =
			IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1);
		WidgetLogic::MoveTo(Runtime,
			Hero,
			ArenaCenterX,
			IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
				LayoutRules::DungeonSpawnHeroHeightInset));
	}

	CombatLogic::CreateDirectionPrompt(
		Runtime, Self, HeroActorLogic::HeroScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero)));
}

GameValue DungeonLogic::VisitedRoomCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return DungeonTilesLogic::CountVisitedRooms(Runtime, Runtime.Field(Self, FieldId::DungeonDungeonTiles));
}

void GameSceneLogic::OnLeave(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::OnLeave(Runtime, Self);
	MusicPlayerLogic::Stop(Runtime);
}

void GameSceneLogic::OnResume(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MusicPlayerLogic::Restart(Runtime);
}

void GameSceneLogic::OnSuspend(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue PauseDialog = Runtime.New(Kind::PauseDialog);
	PauseDialogLogic::BuildPauseDialog(Runtime, PauseDialog);
	Behavior::WidgetGroupAddChild(Runtime, Self, PauseDialog);
	MusicPlayerLogic::Stop(Runtime);
}

void GameSceneLogic::PrepareGameScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::PrepareScene(Runtime, Self);
}

void HeroSceneLogic::OnEnter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MusicPlayerLogic::LoopTrack(Runtime, Runtime.Intern(GameResource::AssetMusicTownMid));
	const GameValue HeroSelect = Runtime.New(Kind::HeroSelect);
	HeroSelectLogic::BuildHeroSelection(Runtime, HeroSelect);
	Behavior::WidgetGroupAddChild(Runtime, Self, HeroSelect);
}

void HeroSceneLogic::OnFadeComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void HeroSceneLogic::PrepareHeroScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::PrepareGameScene(Runtime, Self);
}

void PrologueLogic::ChangeSlide(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PrologueSlide) = Index;

	if (Runtime.Field(Self, FieldId::PrologueSlide) < 2)
	{
		const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

		const GameValue Builder =
			Runtime.AppendNumber(Runtime.AppendText(TextBuilder, Runtime.Intern(GameResource::AssetStory)), Index);
		Runtime.Field(Self, FieldId::PrologueSlideImage) = AssetLoaderLogic::LoadImageResource(
			Runtime, Runtime.FinishText(Runtime.AppendText(Builder, Runtime.Intern(GameResource::ImageExtension))));
	}
	else
	{
		Runtime.Field(Self, FieldId::PrologueSlideImage) = 0;
	}

	if (Runtime.Field(Self, FieldId::PrologueText) == 0)
	{
		const GameValue Paragraph = Runtime.New(Kind::Paragraph);
		const GameValue SlideText = Runtime.At(Runtime.Field(Self, FieldId::PrologueSlideTexts), Index);
		ParagraphLogic::WrapParagraphToBounds(Runtime,
			Paragraph,
			SlideText,
			IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::PrologueChangeSlideWidthInset),
			80);
		Runtime.Field(Self, FieldId::PrologueText) = Paragraph;
		WidgetLogic::MoveTo(Runtime,
			Runtime.Field(Self, FieldId::PrologueText),
			LayoutRules::PrologueChangeSlideMoveToTargetX,
			LayoutRules::PrologueChangeSlideMoveToTargetY);
		ParagraphLogic::SetPageMode(Runtime, Runtime.Field(Self, FieldId::PrologueText));
		ParagraphLogic::SetTextColor(Runtime, Runtime.Field(Self, FieldId::PrologueText), Palette::Parchment);
		WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::PrologueText), 0);
	}
	else
	{
		const GameValue Text = Runtime.Field(Self, FieldId::PrologueText);
		ParagraphLogic::SetText(Runtime, Text, Runtime.At(Runtime.Field(Self, FieldId::PrologueSlideTexts), Index));
	}

	if (Index == 2)
	{
		const GameValue Text = Runtime.Field(Self, FieldId::PrologueText);
		const GameValue TextWidth =
			IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::PrologueChangeSlideWidthInset);
		WidgetLogic::ResizeTo(Runtime,
			Text,
			TextWidth,
			IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::PrologueChangeSlideHeightInset));
		const GameValue Text2 = Runtime.Field(Self, FieldId::PrologueText);
		ParagraphLogic::SetText(Runtime, Text2, Runtime.At(Runtime.Field(Self, FieldId::PrologueSlideTexts), Index));
		const GameValue Text3 = Runtime.Field(Self, FieldId::PrologueText);
		const GameValue Height = WidgetLogic::Height(Runtime, Self);
		WidgetLogic::MoveTo(Runtime,
			Text3,
			LayoutRules::PrologueChangeSlideMoveToTargetX,
			IntMath::ShiftRight(IntMath::Subtract(Height,
									ParagraphLogic::TextHeight(Runtime, Runtime.Field(Self, FieldId::PrologueText))),
				1));
	}

	if (Index != 3)
	{
		return;
	}

	Runtime.Field(Self, FieldId::PrologueLines) = GameRandomLogic::BuildTransitionTable(Runtime, 0, Palette::Parchment);
	ParagraphLogic::SetTextColor(Runtime, Runtime.Field(Self, FieldId::PrologueText), 0);
	ParagraphLogic::AdvanceText(Runtime, Runtime.Field(Self, FieldId::PrologueText));
	const GameValue Text4 = Runtime.Field(Self, FieldId::PrologueText);
	const GameValue CenterX = IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1);
	const GameValue Height2 = WidgetLogic::Height(Runtime, Self);
	WidgetLogic::MoveTo(Runtime,
		Text4,
		CenterX,
		IntMath::ShiftRight(
			IntMath::Subtract(Height2, ParagraphLogic::TextHeight(Runtime, Runtime.Field(Self, FieldId::PrologueText))),
			1));
	ParagraphLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::PrologueText));
}

void PrologueLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, WidgetLogic::Height(Runtime, Self));

	if (Runtime.Field(Self, FieldId::PrologueSlideImage) != 0)
	{
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(Self, FieldId::PrologueSlideImage),
			0,
			LayoutRules::PrologueDrawContentDrawImageY,
			0);
	}

	ParagraphLogic::Draw(Runtime, Runtime.Field(Self, FieldId::PrologueText), Context);
	DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
	const GameValue AdvanceHint = Runtime.Field(Self, FieldId::PrologueAdvanceHint);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		AdvanceHint,
		LayoutRules::PrologueDrawContentDrawStringX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::PrologueDrawContentHeightInset),
		36);
	const GameValue Text = Runtime.Intern(GameText::PrologueDrawContentLine1);
	const GameValue PromptX =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::PrologueDrawContentWidthInset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text,
		PromptX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::PrologueDrawContentHeightInset),
		40);
}

bool PrologueLogic::HandleInput(Engine& Runtime, GameValue Scene, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Scene, __FUNCTION__);
	GameValue Overlay = WidgetGroupLogic::TopChild(Runtime, Scene);

	if (Overlay && WidgetLogic::HandlesInput(Runtime, Overlay))
	{
		return Behavior::WidgetHandleInput(Runtime, Overlay, EventType, ButtonMask);
	}

	if (EventType != 1)
	{
		return false;
	}

	if (ButtonMask == 16 || ButtonMask == 32 || ButtonMask == 16384)
	{
		GameValue Text = Runtime.Field(Scene, FieldId::PrologueText);
		GameValue Slide = Runtime.Field(Scene, FieldId::PrologueSlide);

		if (!ParagraphLogic::Finished(Runtime, Text))
		{
			if (Slide < 3)
			{
				ParagraphLogic::Reveal(Runtime, Text);
			}

			return false;
		}

		if (Slide < 3)
		{
			PrologueLogic::ChangeSlide(Runtime, Scene, Slide + 1);
			return false;
		}

		GameValue Lines = Runtime.Field(Scene, FieldId::PrologueLines);
		GameValue Last = Runtime.Length(Lines) - 1;

		if (Runtime.Field(Scene, FieldId::PrologueLineIndex) < Last)
		{
			Runtime.Field(Scene, FieldId::PrologueLineIndex) = Last;
			ParagraphLogic::SetTextColor(Runtime, Text, Runtime.At(Lines, Last));
			Runtime.Field(Scene, FieldId::PrologueAdvanceHint) = Runtime.Intern(GameText::PrologueHandleInputLine1);
			return false;
		}
	}
	else if (ButtonMask != 64)
	{
		return false;
	}

	if (!Runtime.Field(Scene, FieldId::PrologueFinished))
	{
		Runtime.Field(Scene, FieldId::PrologueFinished) = 1;
		MenuFlow::ChangeScene(Runtime, Scene, Kind::BattleScene, nullptr);
	}

	return false;
}

void PrologueLogic::OnLeave(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::OnLeave(Runtime, Self);
}

void PrologueLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Runtime.Field(Self, FieldId::PrologueText)) != 0)
	{
		if (Runtime.Field(Self, FieldId::PrologueSlide) < 3)
		{
			ParagraphLogic::Tick(Runtime, Runtime.Field(Self, FieldId::PrologueText));
			return;
		}

		const GameValue LineIndex = Runtime.Field(Self, FieldId::PrologueLineIndex);

		if (LineIndex < IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::PrologueLines)), 1))
		{
			Runtime.Field(Self, FieldId::PrologueLineIndex) =
				IntMath::Add(Runtime.Field(Self, FieldId::PrologueLineIndex), 1);
			const GameValue Text = Runtime.Field(Self, FieldId::PrologueText);
			const GameValue Lines = Runtime.Field(Self, FieldId::PrologueLines);
			ParagraphLogic::SetTextColor(
				Runtime, Text, Runtime.At(Lines, Runtime.Field(Self, FieldId::PrologueLineIndex)));
			return;
		}

		Runtime.Field(Self, FieldId::PrologueAdvanceHint) = Runtime.Intern(GameText::PrologueHandleInputLine1);
		return;
	}

	WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::PrologueText), 1);
}

void PrologueLogic::PreparePrologue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::PrepareGameScene(Runtime, Self);
	const GameValue SlideTexts = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.At(SlideTexts, 0) = Runtime.Intern(GameText::PrologueCreateLine1);
	Runtime.At(SlideTexts, 1) = Runtime.Intern(GameText::PrologueCreateLine2);
	Runtime.At(SlideTexts, 2) = Runtime.Intern(GameText::PrologueCreateLine3);
	Runtime.At(SlideTexts, 3) = Runtime.Intern(GameText::PrologueCreateLine4);
	Runtime.Field(Self, FieldId::PrologueSlideTexts) = SlideTexts;
}

void PrologueLogic::StartStory(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MusicPlayerLogic::LoopTrack(Runtime, Runtime.Intern(GameResource::AssetMusicWorldMid));
	PrologueLogic::ChangeSlide(Runtime, Self, 0);
	Runtime.Field(Self, FieldId::PrologueAdvanceHint) = Runtime.Intern(GameText::PrologueStartStoryLine1);
}

void SceneLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::Draw(Runtime, Self, Context);
}

bool SceneLogic::HandleInput(Engine& Runtime, GameValue Scene, GameValue EventType, GameValue ButtonMask)
{
	GameValue Overlay = 0;
	GameValue* Live[] = {&Scene, &Overlay};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);
	Overlay = WidgetGroupLogic::TopChild(Runtime, Scene);

	if (Overlay && WidgetLogic::HandlesInput(Runtime, Overlay))
	{
		return Behavior::WidgetHandleInput(Runtime, Overlay, EventType, ButtonMask);
	}

	return WidgetGroupLogic::HandleInput(Runtime, Scene, EventType, ButtonMask);
}

void SceneLogic::OnEnter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::OnFadeComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::OnLeave(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::OnResume(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::OnSuspend(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue SceneLogic::ParentScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Self;
}

void SceneLogic::PrepareScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
}

GameValue SceneLogic::ScreenX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = WidgetLogic::ScreenX(Runtime, Self);
	return IntMath::Add(ScreenX, Runtime.Field(Self, FieldId::SceneShakeOffsetX));
}

GameValue SceneLogic::ScreenY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenY = WidgetLogic::ScreenY(Runtime, Self);
	return IntMath::Add(ScreenY, Runtime.Field(Self, FieldId::SceneShakeOffsetY));
}

void SceneLogic::StartShake(Engine& Runtime, GameValue Self, GameValue Amplitude, GameValue Axis)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::SceneShakeAmplitude) = Amplitude;
	Runtime.Field(Self, FieldId::SceneShakeAxis) = Axis;
}

void SceneLogic::Tick(Engine& Runtime, GameValue Scene)
{
	GameValue Overlay = 0;
	GameValue* Live[] = {&Scene, &Overlay};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);
	GameValue& Strength = Runtime.Field(Scene, FieldId::SceneShakeAmplitude);
	GameValue Axis = Runtime.Field(Scene, FieldId::SceneShakeAxis);

	// Each pair of opposite offsets reduces the screen shake amplitude by one pixel.
	if (Strength <= 0)
	{
		Runtime.Field(Scene, FieldId::SceneShakeOffsetX) = 0;
		Runtime.Field(Scene, FieldId::SceneShakeOffsetY) = 0;
	}
	else if (Axis == 0 || Axis == 1)
	{
		GameValue& Offset = Runtime.Field(Scene, Axis == 0 ? FieldId::SceneShakeOffsetX : FieldId::SceneShakeOffsetY);

		if (Offset < 0)
		{
			Offset = Strength;
			--Strength;
		}
		else
		{
			Offset = -Strength;
		}
	}

	Overlay = WidgetGroupLogic::TopChild(Runtime, Scene);

	if (!Overlay)
	{
		WidgetGroupLogic::Tick(Runtime, Scene);
	}
	else if (!Behavior::WidgetIsVisible(Runtime, Overlay))
	{
		WidgetGroupLogic::RemoveChild(Runtime, Scene, Overlay);
	}
	else
	{
		Behavior::WidgetTick(Runtime, Overlay);
	}
}

void SceneTransitionLogic::BeginSceneFade(Engine& Runtime, GameValue Self, GameValue Scene, GameValue FadeTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ScreenFadeLogic::PrepareScreenFade(Runtime, Self, FadeTicks);
	Runtime.Field(Self, FieldId::SceneTransitionFadeMode) = 0;
	Runtime.Field(Self, FieldId::SceneTransitionScene) = Scene;
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
}

void SceneTransitionLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int FadeMode = int(Runtime.Field(Self, FieldId::SceneTransitionFadeMode));

	if (FadeMode == 0)
	{
		ScreenFadeLogic::Draw(Runtime, Self, Context);
		return;
	}
	else if (FadeMode == 1 || FadeMode == 2)
	{
		DrawingContextLogic::SetColor(Runtime, Context, 0);
		const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
		DrawingContextLogic::FillRectangle(Runtime,
			Context,
			0,
			0,
			ScreenWidth,
			GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
		DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
		const GameValue Text = Runtime.Intern(GameText::SceneTransitionDrawLine1);
		const GameValue HintLeft =
			IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)),
				LayoutRules::SceneTransitionDrawWidthInset);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Text,
			HintLeft,
			GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
			40);
		return;
	}

	return;
}

void SceneTransitionLogic::DrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue HalfSize)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AdjustedX = IntMath::Subtract(X, HalfSize);
	const GameValue AdjustedY = IntMath::Subtract(Y, HalfSize);
	const GameValue TileSize = IntMath::ShiftLeft(HalfSize, 1);
	DrawingContextLogic::FillRectangle(
		Runtime, Context, AdjustedX, AdjustedY, TileSize, IntMath::ShiftLeft(HalfSize, 1));
}

void SceneTransitionLogic::FinishFade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::SceneTransitionFadeMode) = 1;
}

void SceneTransitionLogic::PrepareSceneTransition(Engine& Runtime, GameValue Self, GameValue Scene)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneTransitionLogic::BeginSceneFade(
		Runtime, Self, Scene, GameRandomLogic::NextBelow(Runtime, RandomRanges::SceneTransitionPrepareExclusiveMax));
}

void SceneTransitionLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::SceneTransitionFadeMode)))
	{
		case 0:
		{
			ScreenFadeLogic::Tick(Runtime, Self);
			return;
		}
		case 1:
		{
			Runtime.Field(Self, FieldId::SceneTransitionFadeMode) = 2;
			return;
		}
		case 2:
		{
			const GameValue Scene = Runtime.Field(Self, FieldId::SceneTransitionScene);

			if (Scene != Behavior::WidgetParentScene(Runtime, Self))
			{
				const GameValue Instance = GameLoopLogic::Instance(Runtime);
				GameLoopLogic::ChangeScene(Runtime, Instance, Runtime.Field(Self, FieldId::SceneTransitionScene));
				const GameValue Scene2 = Runtime.Field(Self, FieldId::SceneTransitionScene);
				const GameValue ScreenFade = Runtime.New(Kind::ScreenFade);
				ScreenFadeLogic::PrepareScreenFade(Runtime, ScreenFade, 0);
				Behavior::WidgetGroupAddChild(Runtime, Scene2, ScreenFade);
				return;
			}

			WidgetLogic::SetVisible(Runtime, Self, 0);
			const GameValue Scene3 = Runtime.Field(Self, FieldId::SceneTransitionScene);
			const GameValue ScreenFade2 = Runtime.New(Kind::ScreenFade);
			ScreenFadeLogic::PrepareScreenFade(Runtime, ScreenFade2, 0);
			Behavior::WidgetGroupAddChild(Runtime, Scene3, ScreenFade2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void SoundPromptLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::DrawContent(Runtime, Self, Context);

	const int Selection = int(Runtime.Field(Self, FieldId::SoundPromptSelection));

	if (Selection == 2 || Selection == 3)
	{
		const GameValue CenterX = IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1);
		const GameValue CenterY = IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 1);
		DrawingContextLogic::SetColor(Runtime, Context, 0);
		const GameValue Width = WidgetLogic::Width(Runtime, Self);
		DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
		DrawingContextLogic::DrawImage(
			Runtime, Context, Runtime.Field(Self, FieldId::SoundPromptStarLogo), CenterX, CenterY, 3);

		for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
		{
			const GameValue PanelPainter = Runtime.At(Runtime.Field(Self, FieldId::SoundPromptPanelPainters), Index);
			PanelPainterLogic::DrawContent(Runtime,
				PanelPainter,
				Context,
				IntMath::Add(
					CenterX, Runtime.At(Runtime.Static(Kind::SoundPrompt, Shared::SoundPromptFrameOrder), Index)),
				CenterY);
		}

		return;
	}

	switch (Selection)
	{
		case 0:
		{
			DrawingContextLogic::SetColor(Runtime, Context, 0);
			const GameValue Width = WidgetLogic::Width(Runtime, Self);
			DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
			const GameValue StarLogo = Runtime.Field(Self, FieldId::SoundPromptStarLogo);
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				StarLogo,
				IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1),
				LayoutRules::SoundPromptDrawContentDrawImageY,
				17);
			const GameValue ChannelIcon = Runtime.Field(Self, FieldId::SoundPromptChannelIcon);
			const GameValue CenterX = IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1);
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				ChannelIcon,
				CenterX,
				IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::SoundPromptDrawContentHeightInset),
				3);
			return;
		}
		case 1:
		{
			DrawingContextLogic::SetColor(Runtime, Context, 0);
			const GameValue Width = WidgetLogic::Width(Runtime, Self);
			DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
			const GameValue StarLogo = Runtime.Field(Self, FieldId::SoundPromptStarLogo);
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				StarLogo,
				IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1),
				LayoutRules::SoundPromptDrawContentDrawImageY,
				17);
			const GameValue SoundQuestion = Runtime.Field(Self, FieldId::SoundPromptSoundQuestion);
			DrawingContextLogic::DrawImage(Runtime, Context, SoundQuestion, 0, WidgetLogic::Height(Runtime, Self), 36);
			const GameValue ChannelIcon = Runtime.Field(Self, FieldId::SoundPromptChannelIcon);
			const GameValue CenterX = IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1);
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				ChannelIcon,
				CenterX,
				IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::SoundPromptDrawContentHeightInset),
				3);
			Runtime.DrawStartup(Self);
			return;
		}
		case 4:
		{
			DrawingContextLogic::SetColor(Runtime, Context, 0);
			const GameValue Width = WidgetLogic::Width(Runtime, Self);
			DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
			DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
			const GameValue Caption = Runtime.Field(Self, FieldId::SoundPromptCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				Caption,
				LayoutRules::SoundPromptDrawContentDrawStringX,
				IntMath::Subtract(
					WidgetLogic::Height(Runtime, Self), LayoutRules::SoundPromptDrawContentHeightInsetStep2),
				36);
			Runtime.DrawStartup(Self);
			return;
		}
		default:
		{
			return;
		}
	}
}

bool SoundPromptLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ButtonMask == 16 || ButtonMask == 16384)
	{
		ButtonMask = 32;
	}

	const GameValue TopChild = WidgetGroupLogic::TopChild(Runtime, Self);

	if ((TopChild != 0) && (WidgetLogic::HandlesInput(Runtime, TopChild) != 0))
	{
		return Behavior::WidgetHandleInput(Runtime, TopChild, EventType, ButtonMask);
	}

	if (Runtime.Field(Self, FieldId::SoundPromptSelection) != 1)
	{
		return false;
	}

	if (EventType != 1)
	{
		return false;
	}

	if (ButtonMask == 32)
	{
		Runtime.Field(Self, FieldId::SoundPromptSelection) = 4;
		Runtime.Field(Self, FieldId::SoundPromptStarLogo) =
			AssetLoaderLogic::LoadOptionalImage(Runtime, Runtime.Intern(GameResource::AssetLogobgPng));
		MusicPlayerLogic::SetVolume(Runtime, 40);
		MusicPlayerLogic::Play(Runtime, Runtime.Intern(GameResource::AssetSound1Mid), 1);
		Runtime.Field(Self, FieldId::SoundPromptStartTime) = Runtime.GameTime();
	}
	else
	{
		if (ButtonMask != 64)
		{
			return false;
		}

		Runtime.Field(Self, FieldId::SoundPromptSelection) = 4;
		Runtime.Field(Self, FieldId::SoundPromptStarLogo) =
			AssetLoaderLogic::LoadOptionalImage(Runtime, Runtime.Intern(GameResource::AssetLogobgPng));
		MusicPlayerLogic::SetVolume(Runtime, 0);
		Runtime.Field(Self, FieldId::SoundPromptStartTime) = Runtime.GameTime();
	}

	return false;
}

void SoundPromptLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SoundPrompt, __FUNCTION__);

	Runtime.Static(Kind::SoundPrompt, Shared::SoundPromptFrameOrder) =
		Runtime.CopyRow(Kind::ArrayOfInt, GameTables::SoundPromptFrameOrder);
}

GameValue SoundPromptLogic::LoadResourceGroup(Engine& Runtime, GameValue Group)
{
	Frame Scope(Runtime, Kind::SoundPrompt, __FUNCTION__);

	try
	{
		switch (int(Group))
		{
			case 0:
			{
				MenuAssetsLogic::LoadArtwork(Runtime, MenuAssetsLogic::Instance(Runtime));
				return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine1);
			}
			case 1:
			{
				AssetLoaderLogic::ReadBackgrounds(Runtime);
				return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine2);
			}
			case 2:
			{
				AssetLoaderLogic::ReadTileMaps(Runtime);
				return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine3);
			}
			case 3:
			{
				AssetLoaderLogic::ReadAnimations(Runtime);
				return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine4);
			}
			case 4:
			{
				struct DefinitionTable
				{
					const wchar_t* Resource;
					Shared::Index Destination;
					Kind::Index RowType;
					void (*ReadRecord)(Engine&, GameValue, GameValue);
				};

				static constexpr DefinitionTable Tables[] = {{GameResource::AssetTailDat,
																 Shared::GameDataStoryDefinitions,
																 Kind::StoryDefinition,
																 StoryDefinitionLogic::ReadStoryDefinitionRecord},
					{GameResource::AssetHerobaseDat,
						Shared::HeroClasses,
						Kind::HeroDefinition,
						HeroDefinitionLogic::ReadHeroDefinitionRecord},
					{GameResource::AssetItembaseDat,
						Shared::GameDataItemNames,
						Kind::ItemGradeDefinition,
						ItemGradeDefinitionLogic::ReadItemGradeDefinitionRecord},
					{GameResource::AssetItemvalueDat,
						Shared::GameDataEquipmentDefinitions,
						Kind::EquipmentDefinition,
						EquipmentDefinitionLogic::ReadEquipmentDefinitionRecord},
					{GameResource::AssetItemdropDat,
						Shared::GameDataModifiers,
						Kind::ItemModifier,
						ItemModifierLogic::ReadItemModifierRecord},
					{GameResource::AssetItemfixDat,
						Shared::GameDataItemDescriptors,
						Kind::ItemDescriptor,
						ItemDescriptorLogic::ReadItemDescriptorRecord},
					{GameResource::AssetItemsetDat,
						Shared::GameDataAttributes,
						Kind::ItemAttributeDefinition,
						ItemAttributeDefinitionLogic::ReadItemAttributeDefinitionRecord},
					{GameResource::AssetSkillbaseDat,
						Shared::GameDataSkillDefinitions,
						Kind::SkillDefinition,
						SkillDefinitionLogic::ReadSkillDefinitionRecord},
					{GameResource::AssetSkillvalueDat,
						Shared::GameDataSkillGrowths,
						Kind::SkillGrowth,
						SkillGrowthLogic::ReadSkillGrowthRecord},
					{GameResource::AssetMonsterbaseDat,
						Shared::GameDataEnemies,
						Kind::EnemyDefinition,
						EnemyDefinitionLogic::ReadEnemyDefinitionRecord},
					{GameResource::AssetMonstervalueDat,
						Shared::GameDataEncounters,
						Kind::EncounterDefinition,
						EncounterDefinitionLogic::ReadEncounterDefinitionRecord},
					{GameResource::AssetBattleDat,
						Shared::GameDataStages,
						Kind::StageDefinition,
						StageDefinitionLogic::ReadStageDefinitionRecord},
					{GameResource::AssetStageDat,
						Shared::GameDataBackdrops,
						Kind::BackdropDefinition,
						BackdropDefinitionLogic::ReadBackdropDefinitionRecord}};

				for (const DefinitionTable& Table : Tables)
				{
					const GameValue Source = Runtime.OpenResource(Runtime.Intern(Table.Resource));
					const GameValue Reader = Runtime.New(Kind::DataInputStream);
					Runtime.AttachStream(Reader, Source);
					const GameValue Count = Runtime.ReadShort(Reader);
					const GameValue Records = Runtime.Array(Kind::ArrayOfObject, Count);
					Runtime.Static(Kind::GameData, Table.Destination) = Records;

					for (GameValue RecordIndex = 0; RecordIndex < Count; ++RecordIndex)
					{
						const GameValue Record = Runtime.New(Table.RowType);
						Table.ReadRecord(Runtime, Record, Reader);
						Runtime.At(Records, RecordIndex) = Record;
					}
				}

				Runtime.LoadTables();
				return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine5);
			}
			case 5:
			{
				SaveGameLogic::SelectSlot(Runtime, 0);
				SaveGameLogic::InitializeWarehouse(Runtime);

				if (SaveGameLogic::LoadSystem(Runtime) == 0)
				{
					return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine6);
				}

				SaveGameLogic::LoadHeroes(Runtime);
				return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine7);
			}
			case 6:
			{
				return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine8);
			}
			default:
			{
				return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine9);
			}
		}
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtError = Error.ExceptionObject;

		if (!Runtime.Is(Error.ExceptionObject, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtError);
		return Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine9);
	}
}

void SoundPromptLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::SoundPromptSelection)))
	{
		case 0:
		{
			const GameValue Now = Runtime.GameTime();

			if (LongMath::Compare(LongMath::Subtract(Now, Runtime.Field(Self, FieldId::SoundPromptStartTime)),
					Timing::SoundPromptDelayMs) < 0)
			{
				return;
			}

			Runtime.Field(Self, FieldId::SoundPromptSelection) = 1;
			return;
		}
		case 1:
		{
			return;
		}
		case 2:
		{
			const GameValue Now = Runtime.GameTime();

			if (LongMath::Compare(LongMath::Subtract(Now, Runtime.Field(Self, FieldId::SoundPromptStartTime)),
					Timing::SoundPromptDelayMs) < 0)
			{
				return;
			}

			for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
			{
				PanelPainterLogic::Advance(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::SoundPromptPanelPainters), Index));
			}

			if (PanelPainterLogic::GetFrameIndex(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::SoundPromptPanelPainters), 2)) != 3)
			{
				return;
			}

			Runtime.Field(Self, FieldId::SoundPromptSelection) = 3;
			Runtime.Field(Self, FieldId::SoundPromptStartTime) = Runtime.GameTime();
			return;
		}
		case 3:
		{
			const GameValue Now = Runtime.GameTime();

			if (LongMath::Compare(LongMath::Subtract(Now, Runtime.Field(Self, FieldId::SoundPromptStartTime)),
					Timing::SoundPromptTimeoutMs) < 0)
			{
				return;
			}

			Runtime.Field(Self, FieldId::SoundPromptSelection) = 4;
			return;
		}
		case 4:
		{
			Runtime.Field(Self, FieldId::SoundPromptCaption) =
				SoundPromptLogic::LoadResourceGroup(Runtime, Runtime.Field(Self, FieldId::SoundPromptAnimationTicks));
			const GameValue Caption = Runtime.Field(Self, FieldId::SoundPromptCaption);

			if (Runtime.TextEquals(Caption, Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine9)) != 0)
			{
				const GameValue RuntimeException = Runtime.New(Kind::RuntimeException);
				Runtime.SetExceptionMessage(
					RuntimeException, Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine9));
				Runtime.Raise(RuntimeException);
			}

			const GameValue Caption2 = Runtime.Field(Self, FieldId::SoundPromptCaption);

			if (Runtime.TextEquals(Caption2, Runtime.Intern(GameText::SoundPromptLoadResourceGroupLine8)) != 0)
			{
				const GameValue ParentScene = SceneLogic::ParentScene(Runtime, Self);
				const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
				const GameValue TitleScene = Runtime.New(Kind::TitleScene);
				TitleSceneLogic::PrepareTitleScene(Runtime, TitleScene);
				SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, TitleScene);
				Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
				return;
			}

			Runtime.Field(Self, FieldId::SoundPromptAnimationTicks) =
				IntMath::Add(Runtime.Field(Self, FieldId::SoundPromptAnimationTicks), 1);
			return;
		}
		default:
		{
			return;
		}
	}
}

void SoundPromptLogic::PrepareSoundPrompt(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::PrepareGameScene(Runtime, Self);
	Runtime.Field(Self, FieldId::SoundPromptCaption) = Runtime.Intern(GameText::SoundPromptCreateLine1);
	Runtime.Field(Self, FieldId::SoundPromptStartTime) = Runtime.GameTime();
	Runtime.Field(Self, FieldId::SoundPromptStarLogo) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetLogostarPng));
	Runtime.Field(Self, FieldId::SoundPromptSoundQuestion) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetSoundAskPng));
	Runtime.Field(Self, FieldId::SoundPromptChannelIcon) =
		AssetLoaderLogic::LoadBitmapResource(Runtime, Runtime.Intern(GameResource::AssetCmiconPng));
	Runtime.Field(Self, FieldId::SoundPromptFrames) = Runtime.Array(Kind::ArrayOfObject, 8);

	for (GameValue Index = 0; Index < 8; Index = IntMath::Add(Index, 1))
	{
		const GameValue Frames = Runtime.Field(Self, FieldId::SoundPromptFrames);
		const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

		const GameValue Builder =
			Runtime.AppendNumber(Runtime.AppendText(TextBuilder, Runtime.Intern(GameResource::LogoPrefix)), Index);
		Runtime.At(Frames, Index) = AssetLoaderLogic::LoadBitmapResource(
			Runtime, Runtime.FinishText(Runtime.AppendText(Builder, Runtime.Intern(GameResource::PngExtension))));
	}

	const GameValue Rows = Runtime.Array(Kind::ArrayOfObject, 3);

	Runtime.At(Rows, 0) = Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 5);
	Runtime.At(Rows, 1) = Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 6);
	Runtime.At(Rows, 2) = Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 7);
	Runtime.Field(Self, FieldId::SoundPromptPanelPainters) = Runtime.Array(Kind::ArrayOfObject, 3);
	const GameValue PanelPainters = Runtime.Field(Self, FieldId::SoundPromptPanelPainters);
	const GameValue PanelPainter = Runtime.New(Kind::PanelPainter);
	const GameValue Frame2 = Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 0);
	PanelPainterLogic::BuildPanelPainter(
		Runtime, PanelPainter, Frame2, Rows, Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 2), 0, 16);
	Runtime.At(PanelPainters, 0) = PanelPainter;
	const GameValue PanelPainters2 = Runtime.Field(Self, FieldId::SoundPromptPanelPainters);
	const GameValue PanelPainter2 = Runtime.New(Kind::PanelPainter);
	const GameValue Frame3 = Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 2);
	PanelPainterLogic::BuildPanelPainter(
		Runtime, PanelPainter2, Frame3, Rows, Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 3), 1, 20);
	Runtime.At(PanelPainters2, 1) = PanelPainter2;
	const GameValue PanelPainters3 = Runtime.Field(Self, FieldId::SoundPromptPanelPainters);
	const GameValue PanelPainter3 = Runtime.New(Kind::PanelPainter);
	const GameValue Frame4 = Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 1);
	PanelPainterLogic::BuildPanelPainter(
		Runtime, PanelPainter3, Frame4, Rows, Runtime.At(Runtime.Field(Self, FieldId::SoundPromptFrames), 4), 2, 24);
	Runtime.At(PanelPainters3, 2) = PanelPainter3;
	Runtime.Field(Self, FieldId::SoundPromptSelection) = 1;
}

void TitleSceneLogic::PrepareTitleScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::PrepareGameScene(Runtime, Self);
}

void TitleSceneLogic::ShowTitle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MusicPlayerLogic::LoopTrack(Runtime, Runtime.Intern(GameResource::AssetMusicCoverMid));
	const GameValue TitleMenu = Runtime.New(Kind::TitleMenu);
	TitleMenuLogic::BuildTitleMenu(Runtime, TitleMenu);
	Behavior::WidgetGroupAddChild(Runtime, Self, TitleMenu);
}

void TownControllerLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue TownView = Runtime.New(Kind::TownView);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	TownViewLogic::BuildTownView(Runtime, TownView, Self, Width, WidgetLogic::Height(Runtime, Self));
	Runtime.Field(Self, FieldId::TownControllerView) = TownView;
	Behavior::WidgetGroupAddChild(Runtime, Self, TownView);
}

void TownControllerLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	WidgetGroupLogic::ClearChildren(Runtime, Self);
}

void TownControllerLogic::PrepareTownController(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	WidgetGroupLogic::InitializeGroupBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
}

void TownControllerLogic::ShowGuide(Engine& Runtime, GameValue Self, GameValue GuideStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TownViewLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::TownControllerView), GuideStep);
}

void TownMapLogic::Draw(Engine& Runtime, GameValue Cursor, GameValue Context)
{
	Frame Scope(Runtime, Cursor, __FUNCTION__);

	if (!Behavior::WidgetIsDrawEnabled(Runtime, Cursor))
	{
		return;
	}

	const GameValue Location = Runtime.Field(Cursor, FieldId::TownMapSelection);
	const GameValue View = Runtime.Field(Cursor, FieldId::TownMapView);
	const GameValue Radius = 16;
	GameValue X = Behavior::WidgetScreenX(Runtime, Cursor);
	GameValue Y = Behavior::WidgetScreenY(Runtime, Cursor);

	// Snap only the visual corners. Moving the input cursor here would trap it inside the hotspot.
	if (Location >= 0)
	{
		const GameValue Point = Runtime.At(TownViewLogic::Coordinates(Runtime), Location);
		X = Runtime.At(Point, 0);
		Y = Runtime.At(Point, 1);
	}

	X = std::clamp(X, Radius, WidgetLogic::Width(Runtime, View) - Radius);
	Y = std::clamp(Y, Radius, WidgetLogic::Height(Runtime, View) - Radius);
	Scope.FollowWidget(Cursor, Context, X, Y, Location);
	const GameValue Assets = MenuAssetsLogic::Instance(Runtime);
	const GameValue Corners = Runtime.Field(Assets, FieldId::MenuAssetsMapCorners);

	for (GameValue Row = 0; Row < 2; ++Row)
	{
		for (GameValue Column = 0; Column < 2; ++Column)
		{
			const GameValue Left = X - Radius + Column * (2 * Radius - 10);
			const GameValue Top = Y - Radius + Row * (2 * Radius - 10);
			Behavior::DrawingContextDrawRegion(Runtime,
				Context,
				Corners,
				Column * 10,
				Row * 10,
				LayoutRules::TownMapDrawDrawRegionWidth,
				LayoutRules::TownMapDrawDrawRegionHeight,
				0,
				Left,
				Top,
				20);
		}
	}
}

bool TownMapLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EventType))
	{
		case 1:
		{
			switch (int(ButtonMask))
			{
				case 64:
				{
					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue GameMenu = Runtime.New(Kind::GameMenu);
					GameMenuLogic::BuildGameMenu(Runtime, GameMenu, 1);
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, GameMenu);
					return false;
				}
				default:
				{
					return false;
				}
			}
		}
		case 2:
		{
			const int ButtonCode = int(ButtonMask);

			if (ButtonCode == 1 || ButtonCode == 2048)
			{
				WidgetLogic::MoveBy(Runtime, Self, 0, AttackRules::TownMapHandleInputDeltaY);
				return false;
			}
			else if (ButtonCode == 2 || ButtonCode == 131072)
			{
				WidgetLogic::MoveBy(Runtime, Self, 0, AttackRules::TownMapHandleInputDeltaYStep2);
				return false;
			}
			else if (ButtonCode == 4 || ButtonCode == 8192)
			{
				WidgetLogic::MoveBy(Runtime, Self, AttackRules::TownMapHandleInputDeltaX, 0);
				return false;
			}
			else if (ButtonCode == 8 || ButtonCode == 32768)
			{
				WidgetLogic::MoveBy(Runtime, Self, AttackRules::TownMapHandleInputDeltaXStep2, 0);
				return false;
			}
			else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
			{
				const int CurrentTownProgress = int(SaveGameLogic::TownProgress(Runtime));

				if (CurrentTownProgress == 0 || CurrentTownProgress == 1)
				{
					if (Runtime.Field(Self, FieldId::TownMapSelection) == 0)
					{
						TownViewLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::TownMapView), 1);
						return false;
					}

					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue Notification = Runtime.New(Kind::Notification);
					NotificationLogic::ShowMessage(
						Runtime, Notification, Runtime.Intern(GameText::TownMapHandleInputLine1));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
					return false;
				}

				switch (CurrentTownProgress)
				{
					case 2:
					{
						if (Runtime.Field(Self, FieldId::TownMapSelection) == 2)
						{
							TownViewLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::TownMapView), 2);
							return false;
						}

						const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
						const GameValue Notification = Runtime.New(Kind::Notification);
						NotificationLogic::ShowMessage(
							Runtime, Notification, Runtime.Intern(GameText::TownMapHandleInputLine2));
						Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
						return false;
					}
					case 3:
					{
						if (Runtime.Field(Self, FieldId::TownMapSelection) == 3)
						{
							TownViewLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::TownMapView), 3);
							return false;
						}

						const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
						const GameValue Notification = Runtime.New(Kind::Notification);
						NotificationLogic::ShowMessage(
							Runtime, Notification, Runtime.Intern(GameText::TownMapHandleInputLine3));
						Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
						return false;
					}
					default:
					{
						if (Runtime.Field(Self, FieldId::TownMapSelection) < 0)
						{
							return false;
						}

						const GameValue Selection = Runtime.Field(Self, FieldId::TownMapSelection);

						if (Selection >= IntMath::Subtract(Runtime.Length(TownViewLogic::Coordinates(Runtime)), 1))
						{
							const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
							const GameValue WorldScene = Runtime.New(Kind::WorldScene);
							WorldSceneLogic::PrepareWorldScene(Runtime, WorldScene);
							SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, WorldScene);
							Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
						}
						else
						{
							const GameValue Selection2 = Runtime.Field(Self, FieldId::TownMapSelection);
							const GameValue ChapterTargets = TownViewLogic::ChapterTargets(Runtime);

							if (Selection2 ==
								Runtime.At(ChapterTargets,
									ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime))))
							{
								const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
								const GameValue QuestDialogue = Runtime.New(Kind::QuestDialogue);
								QuestDialogueLogic::BuildQuestDialogue(Runtime,
									QuestDialogue,
									ProgressDataLogic::Chapter(Runtime, SaveGameLogic::ReadProgress(Runtime)));
								Behavior::WidgetGroupAddChild(Runtime, ParentScene, QuestDialogue);
								return false;
							}

							const GameValue WidgetParentScene3 = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue TownDialogue = Runtime.New(Kind::TownDialogue);
							const GameValue Controller =
								TownViewLogic::Controller(Runtime, Runtime.Field(Self, FieldId::TownMapView));
							TownDialogueLogic::BuildTownDialogue(
								Runtime, TownDialogue, Controller, Runtime.Field(Self, FieldId::TownMapSelection));
							Behavior::WidgetGroupAddChild(Runtime, WidgetParentScene3, TownDialogue);
						}

						return false;
					}
				}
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

void TownMapLogic::OnMove(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bounds = Runtime.New(Kind::Bounds);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, WidgetLogic::Width(Runtime, Self));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, WidgetLogic::Height(Runtime, Self));
	const GameValue CursorWidth = IntMath::ShiftLeft(WidgetLogic::Width(Runtime, Self), 1);
	BoundsLogic::InitializeBoundsState(Runtime,
		Bounds,
		AdjustedScreenX,
		AdjustedScreenY,
		CursorWidth,
		IntMath::ShiftLeft(WidgetLogic::Height(Runtime, Self), 1));

	for (GameValue CoordinateIndex = 0; CoordinateIndex < Runtime.Length(TownViewLogic::Coordinates(Runtime));
		CoordinateIndex = IntMath::Add(CoordinateIndex, 1))
	{
		const GameValue Coordinate = Runtime.At(Runtime.At(TownViewLogic::Coordinates(Runtime), CoordinateIndex), 0);

		if (BoundsLogic::HandleInput(Runtime,
				Bounds,
				Coordinate,
				Runtime.At(Runtime.At(TownViewLogic::Coordinates(Runtime), CoordinateIndex), 1)) != 0)
		{
			TownMapLogic::SelectDestination(Runtime, Self, CoordinateIndex);
			return;
		}
	}

	TownMapLogic::SelectDestination(Runtime, Self, -1);
}

void TownMapLogic::PrepareTownMap(
	Engine& Runtime, GameValue Self, GameValue TownView, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetBounds(Runtime,
		Self,
		OriginX,
		OriginY,
		LayoutRules::TownMapPrepareWidgetBoundsInitialWidth,
		LayoutRules::TownMapPrepareWidgetBoundsInitialHeight);
	Runtime.Field(Self, FieldId::TownMapSelection) = -1;
	Runtime.Field(Self, FieldId::TownMapView) = TownView;
}

void TownMapLogic::SelectDestination(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::TownMapSelection) != Index)
	{
		if (Runtime.Field(Self, FieldId::TownMapSelection) != -1)
		{
			const GameValue Labels = TownViewLogic::Labels(Runtime, Runtime.Field(Self, FieldId::TownMapView));
			TownLabelLogic::Collapse(Runtime, Runtime.At(Labels, Runtime.Field(Self, FieldId::TownMapSelection)));
		}

		if (Index != -1)
		{
			TownLabelLogic::Expand(
				Runtime, Runtime.At(TownViewLogic::Labels(Runtime, Runtime.Field(Self, FieldId::TownMapView)), Index));
			TownViewLogic::FlashLocation(Runtime, Runtime.Field(Self, FieldId::TownMapView), Index);
		}
	}

	Runtime.Field(Self, FieldId::TownMapSelection) = Index;
}

void TownMapLogic::SetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::TownMapView) != 0)
	{
		if (Left < Width)
		{
			Left = Width;
		}

		if (Top < Height)
		{
			Top = Height;
		}

		if (Left > IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownMapView)), Width))
		{
			Left = IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::TownMapView)), Width);
		}

		if (Top > IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownMapView)), Height))
		{
			Top = IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::TownMapView)), Height);
		}
	}

	WidgetLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
}

void TownSceneLogic::EnterTown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MusicPlayerLogic::LoopTrack(Runtime, Runtime.Intern(GameResource::AssetMusicTownMid));
	const GameValue TownController = Runtime.New(Kind::TownController);
	TownControllerLogic::PrepareTownController(Runtime, TownController);
	Runtime.Field(Self, FieldId::TownSceneTownController) = TownController;
	Behavior::WidgetGroupAddChild(Runtime, Self, TownController);
}

void TownSceneLogic::LeaveTown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::OnLeave(Runtime, Self);
	SaveGameLogic::SaveHeroes(Runtime);
}

void TownSceneLogic::OnFadeComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::TownProgress(Runtime) == 0)
	{
		TownControllerLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::TownSceneTownController), 0);
		return;
	}

	if (SaveGameLogic::TownProgress(Runtime) == 1)
	{
		TownControllerLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::TownSceneTownController), 3);
		return;
	}

	if (SaveGameLogic::TownProgress(Runtime) == 2)
	{
		TownControllerLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::TownSceneTownController), 4);
		return;
	}

	if (SaveGameLogic::TownProgress(Runtime) != 3)
	{
		return;
	}

	TownControllerLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::TownSceneTownController), 6);
}

void TownSceneLogic::PrepareTownScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::PrepareGameScene(Runtime, Self);
}
