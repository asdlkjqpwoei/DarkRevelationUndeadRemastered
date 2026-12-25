#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"
#include <limits>

// Each dialogue stage covers one or more pages. The next stage starts after its last page.
struct DialogueStage
{
	GameValue Stage;
	GameValue FirstPage;
	GameValue LastPage;
	GameValue NextStage;
};

static void AdvanceDialogue(Engine& Runtime, GameValue Tutorial, const DialogueStage& Stage)
{
	GameValue Paragraph = Runtime.Field(Tutorial, FieldId::TutorialDialogue);

	if (!ParagraphLogic::Finished(Runtime, Paragraph))
	{
		ParagraphLogic::Reveal(Runtime, Paragraph);
		return;
	}

	GameValue& Page = Runtime.Field(Tutorial, FieldId::TutorialPage);

	if (Page < Stage.FirstPage || Page > Stage.LastPage)
	{
		return;
	}

	Page = IntMath::Add(Page, 1);
	TutorialLogic::ShowPage(Runtime, Tutorial, Page);

	if (Stage.Stage == 24 && Page == 12)
	{
		TutorialLogic::SpawnWave(Runtime, Tutorial, 2);
	}

	if (Stage.Stage == 24 && Page == 16)
	{
		GameValue Arena = Runtime.Field(Tutorial, FieldId::CombatArena);
		GameValue Enemies = BattlefieldLogic::CopyEnemies(Runtime, Arena);

		for (GameValue Index = 0; Index < Runtime.Length(Enemies); ++Index)
		{
			GameValue Enemy = Runtime.At(Enemies, Index);
			Runtime.Check(Enemy, Kind::EnemyActor);
			EnemyActorLogic::Despawn(Runtime, Enemy);
		}
	}

	if (Stage.Stage == 21 || Page > Stage.LastPage)
	{
		TutorialLogic::EnterStage(Runtime, Tutorial, Stage.NextStage);
	}
}

// Main input and the phone's numeric equivalents share the same practice sequence.
struct PracticeKey
{
	GameValue Direction;
	GameValue Keypad;
};

static constexpr PracticeKey Practice[] = {{4, 8192}, {8, 32768}, {2, 131072}, {1, 2048}, {16, 16384}};

static bool IsPracticeKey(GameValue Mask)
{
	for (const PracticeKey& Key : Practice)
	{
		if (Mask == Key.Direction || Mask == Key.Keypad)
		{
			return true;
		}
	}

	return false;
}

static void PracticeMovement(Engine& Runtime, GameValue Tutorial, GameValue Mask)
{
	GameValue Prompt = Runtime.Field(Tutorial, FieldId::TutorialDirectionPrompt);
	GameValue Step = AnimatedSpriteLogic::GetAction(Runtime, Prompt);

	if (Step < 0 || Step >= GameValue(std::size(Practice)))
	{
		return;
	}

	const PracticeKey& Key = Practice[Step];

	if (Mask != Key.Direction && Mask != Key.Keypad)
	{
		return;
	}

	GameValue& Ticks = Runtime.Field(Tutorial, FieldId::TutorialHoldTicks);
	constexpr GameValue AttackStep = 4;

	if (Step != AttackStep && Ticks < Gameplay::PracticeHoldTicks)
	{
		++Ticks;
		return;
	}

	Behavior::AnimatedSpriteStartAction(Runtime, Prompt, Step + 1);

	if (Step == AttackStep)
	{
		WidgetLogic::SetDrawEnabled(Runtime, Prompt, 0);
	}

	Ticks = 0;

	if (Step == AttackStep)
	{
		TutorialLogic::EnterStage(Runtime, Tutorial, 12);
	}
}

void TutorialLogic::AddDirectionPrompt(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TutorialHeroes) = Runtime.Array(Kind::ArrayOfObject, 3);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue Heroes = Runtime.Field(Self, FieldId::TutorialHeroes);
		Runtime.At(Heroes, Index) = HeroActorLogic::CreateHeroByClass(Runtime, Self, Index);
		const GameValue Heroe = Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), Index);
		const GameValue AdjustedIndex = IntMath::Add(
			48, Runtime.At(Runtime.At(Runtime.Static(Kind::Tutorial, Shared::TutorialDirectionPrompts), Index), 0));
		const GameValue ArenaCenterY =
			IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1);
		WidgetLogic::MoveTo(Runtime,
			Heroe,
			AdjustedIndex,
			IntMath::Add(ArenaCenterY,
				Runtime.At(Runtime.At(Runtime.Static(Kind::Tutorial, Shared::TutorialDirectionPrompts), Index), 1)));
		const GameValue Arena = Runtime.Field(Self, FieldId::CombatArena);
		BattlefieldLogic::AddChild(Runtime, Arena, Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), Index));
	}

	const GameValue Heroes2 = Runtime.Field(Self, FieldId::TutorialHeroes);
	HeroActorLogic::SetActiveHero(
		Runtime, Runtime.At(Heroes2, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime))));
	const GameValue Heroes3 = Runtime.Field(Self, FieldId::TutorialHeroes);
	Runtime.Field(Self, FieldId::CombatHero) =
		Runtime.At(Heroes3, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime)));

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
		Behavior::HeroActorAssignSkill(Runtime, Hero, SaveGameLogic::ReadSkill(Runtime, Index2));
	}

	CombatLogic::CreateDirectionPrompt(
		Runtime, Self, HeroActorLogic::HeroScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero)));
	const GameValue DirectionPrompt = Runtime.New(Kind::DirectionPrompt);
	DirectionPromptLogic::BuildDirectionPrompt(Runtime, DirectionPrompt, Runtime.Field(Self, FieldId::CombatHero));
	Runtime.Field(Self, FieldId::TutorialDirectionPrompt) = DirectionPrompt;
	WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::TutorialDirectionPrompt), 0);
	const GameValue EffectLayer = Runtime.Field(Self, FieldId::CombatEffectLayer);
	Behavior::WidgetGroupAddChild(Runtime, EffectLayer, Runtime.Field(Self, FieldId::TutorialDirectionPrompt));
}

bool TutorialLogic::AdvancePrompt(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::TutorialPromptIndex) >= 40)
	{
		return true;
	}

	Runtime.Field(Self, FieldId::TutorialPromptIndex) =
		IntMath::Add(Runtime.Field(Self, FieldId::TutorialPromptIndex), 10);
	const GameValue BattleLayer = Runtime.Field(Self, FieldId::CombatBattleLayer);
	WidgetLogic::MoveTo(
		Runtime, BattleLayer, 0, IntMath::Subtract(0, Runtime.Field(Self, FieldId::TutorialPromptIndex)));
	return false;
}

bool TutorialLogic::CanReturnToTown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void TutorialLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::Draw(Runtime, Self, Context);
	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(
		Runtime, Context, 0, 0, Width, Runtime.Field(Self, FieldId::TutorialPromptIndex));
	const GameValue Height = WidgetLogic::Height(Runtime, Self);
	const GameValue AdjustedHeight =
		IntMath::Subtract(Height, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::TutorialPromptIndex), 1));
	const GameValue Width2 = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		0,
		AdjustedHeight,
		Width2,
		IntMath::ShiftLeft(Runtime.Field(Self, FieldId::TutorialPromptIndex), 1));

	const int StageIndex = int(Runtime.Field(Self, FieldId::TutorialStage));

	if (StageIndex == 1 || StageIndex == 3 || StageIndex == 7 || StageIndex == 9 || StageIndex == 13 ||
		StageIndex == 17 || StageIndex == 21 || StageIndex == 24)
	{
		ParagraphLogic::Draw(Runtime, Runtime.Field(Self, FieldId::TutorialDialogue), Context);
		Behavior::PictureDraw(Runtime, Runtime.Field(Self, FieldId::TutorialPortrait), Context);
		return;
	}

	return;
}

void TutorialLogic::EnterStage(Engine& Runtime, GameValue Self, GameValue InTutorialStage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TutorialStage) = InTutorialStage;

	switch (int(InTutorialStage))
	{
		case 4:
		{
			CombatLogic::SetWidgetX(Runtime, Self, Runtime.Field(Self, FieldId::TutorialWidget));
			const GameValue Widget = Runtime.Field(Self, FieldId::TutorialWidget);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero));
			WidgetLogic::MoveTo(
				Runtime, Widget, ScreenX, Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::CombatHero)));
			TutorialLogic::SpawnWave(Runtime, Self, 0);
			return;
		}
		case 11:
		{
			const GameValue Bounds = Runtime.New(Kind::Bounds);
			const GameValue LeftLimit =
				IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero)),
					LayoutRules::TutorialEnterStageScreenXInset);
			BoundsLogic::InitializeBoundsState(Runtime,
				Bounds,
				LeftLimit,
				0,
				0,
				WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)));
			CombatLogic::SetBoundsY(Runtime, Self, Bounds);
			const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
			const GameValue Bounds2 = Runtime.New(Kind::Bounds);
			const GameValue RightLimit =
				IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero)),
					LayoutRules::TutorialEnterStageScreenXInset);
			const GameValue RightExtent =
				IntMath::Add(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero)),
					LayoutRules::TutorialEnterStageScreenXOffset);
			BoundsLogic::InitializeBoundsState(Runtime,
				Bounds2,
				RightLimit,
				0,
				RightExtent,
				WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)));
			HeroActorLogic::SetMovementBounds(Runtime, Hero, Bounds2);
			CombatLogic::SetWidgetX(Runtime, Self, Runtime.Field(Self, FieldId::CombatHero));
			WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::TutorialDirectionPrompt), 1);
			WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::CombatBattleHud), 1);
			WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::CombatSkillBar), 1);
			return;
		}
		case 14:
		{
			switch (int(Runtime.Field(Self, FieldId::TutorialStageStep)))
			{
				case 0:
				{
					HeroSkillLogic::SetLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 0));
					SaveGameLogic::SetShortcut(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 0), 0);
					const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
					Behavior::HeroActorAssignSkill(Runtime, Hero, SaveGameLogic::ReadSlotSkill(Runtime, 0));
					return;
				}
				case 1:
				{
					HeroSkillLogic::SetLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 6));
					SaveGameLogic::SetShortcut(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 6), 0);
					const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
					Behavior::HeroActorAssignSkill(Runtime, Hero, SaveGameLogic::ReadSlotSkill(Runtime, 6));
					return;
				}
				case 2:
				{
					HeroSkillLogic::SetLevel(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 0));
					SaveGameLogic::SetShortcut(Runtime, SaveGameLogic::ReadSlotSkill(Runtime, 0), 0);
					const GameValue Hero = Runtime.Field(Self, FieldId::CombatHero);
					Behavior::HeroActorAssignSkill(Runtime, Hero, SaveGameLogic::ReadSlotSkill(Runtime, 0));
					return;
				}
				default:
				{
					return;
				}
			}
		}
		case 15:
		{
			WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::TutorialDirectionPrompt), 1);
			return;
		}
		case 17:
		{
			if (HeroStatsLogic::Level(Runtime, SaveGameLogic::CurrentHero(Runtime)) >= 2)
			{
				return;
			}

			Behavior::HeroActorAddLevelUpEffect(Runtime, Runtime.Field(Self, FieldId::CombatHero));
			return;
		}
		case 18:
		{
			CombatLogic::SetBoundsY(Runtime, Self, 0);
			HeroActorLogic::SetMovementBounds(Runtime, Runtime.Field(Self, FieldId::CombatHero), 0);
			const GameValue CopyEnemies =
				BattlefieldLogic::CopyEnemies(Runtime, Runtime.Field(Self, FieldId::CombatArena));

			for (GameValue Index = 0; Index < Runtime.Length(CopyEnemies); Index = IntMath::Add(Index, 1))
			{
				const GameValue Element = Runtime.At(CopyEnemies, Index);
				Runtime.Check(Element, Kind::EnemyActor);
				EnemyActorLogic::SetStageFlag(Runtime, Element, 1);
			}

			const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
			const GameValue GameMenu = Runtime.New(Kind::GameMenu);
			GameMenuLogic::OpenMenuAtTab(Runtime, GameMenu, 0, 0);
			Behavior::WidgetGroupAddChild(Runtime, ParentScene, GameMenu);
			return;
		}
		case 21:
		{
			return;
		}
		case 23:
		{
			return;
		}
		case 24:
		{
			BattleSpriteLogic::FaceDirection(Runtime, Runtime.Field(Self, FieldId::CombatHero), 2);
			TutorialLogic::SpawnWave(Runtime, Self, 1);
			return;
		}
		case 99:
		{
			SaveGameLogic::CompleteTutorial(Runtime, 1);
			const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
			const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
			const GameValue TownScene = Runtime.New(Kind::TownScene);
			TownSceneLogic::PrepareTownScene(Runtime, TownScene);
			SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, TownScene);
			Behavior::WidgetGroupAddChild(Runtime, ParentScene, SceneTransition);
			return;
		}
		default:
		{
			return;
		}
	}
}

bool TutorialLogic::HandleInput(Engine& Runtime, GameValue Tutorial, GameValue EventType, GameValue ButtonMask)
{
	GameValue* Live[] = {&Tutorial};
	Frame Scope(Runtime, Tutorial, __FUNCTION__, Live);

	constexpr GameValue Pressed = 1;
	constexpr GameValue Held = 2;
	GameValue Stage = Runtime.Field(Tutorial, FieldId::TutorialStage);

	for (std::span<const int> Pages : GameTables::TutorialPages)
	{
		const DialogueStage Range{Pages[0], Pages[1], Pages[2], Pages[3]};

		if (Range.Stage == Stage)
		{
			if (EventType == Pressed && (ButtonMask == 16 || ButtonMask == 32 || ButtonMask == 16384))
			{
				AdvanceDialogue(Runtime, Tutorial, Range);
			}

			return false;
		}
	}

	switch (Stage)
	{
		case 11:
		{
			if (EventType != Held || !IsPracticeKey(ButtonMask))
			{
				return false;
			}

			PracticeMovement(Runtime, Tutorial, ButtonMask);
			break;
		}
		case 15:
		{
			if (EventType == Pressed && ButtonMask == 262144)
			{
				WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Tutorial, FieldId::TutorialDirectionPrompt), 0);
				TutorialLogic::EnterStage(Runtime, Tutorial, 16);
			}
			else if (EventType != Held || !IsPracticeKey(ButtonMask))
			{
				return false;
			}

			break;
		}
		case 0:
		{
			return false;
		}
		case 2:
		{
			return false;
		}
		case 4:
		{
			return false;
		}
		case 5:
		{
			return false;
		}
		case 6:
		{
			return false;
		}
		case 8:
		{
			return false;
		}
		case 10:
		{
			return false;
		}
		case 14:
		{
			return false;
		}
		case 16:
		{
			return false;
		}
		case 18:
		{
			return false;
		}
		case 20:
		{
			return false;
		}
		case 22:
		{
			return false;
		}
		case 23:
		{
			return false;
		}
		case 25:
		{
			return false;
		}
		default:
		{
			break;
		}
	}

	return CombatLogic::HandleInput(Runtime, Tutorial, EventType, ButtonMask);
}

void TutorialLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Tutorial, __FUNCTION__);

	const GameValue Lines = Runtime.Array(Kind::ArrayOfObject, 18);
	Runtime.Fill(Lines,
		0,
		{Runtime.Intern(GameText::TutorialInitializeLine1),
			Runtime.Intern(GameText::TutorialInitializeLine2),
			Runtime.Intern(GameText::TutorialInitializeLine3),
			Runtime.Intern(GameText::TutorialInitializeLine4),
			Runtime.Intern(GameText::TutorialInitializeLine5),
			Runtime.Intern(GameText::TutorialInitializeLine6)});
	Runtime.At(Lines, 6) = Runtime.Intern(GameText::TutorialInitializeLine7);
	Runtime.At(Lines, 7) = Runtime.Intern(GameText::TutorialInitializeLine8);
	const GameValue Text = Runtime.Intern(GameText::TutorialInitializeLine9);
	Runtime.At(Lines, 8) = Text;
	Runtime.Fill(Lines,
		9,
		{Runtime.Intern(GameText::TutorialInitializeLine10),
			Runtime.Intern(GameText::TutorialInitializeLine11),
			Runtime.Intern(GameText::TutorialInitializeLine12),
			Runtime.Intern(GameText::TutorialInitializeLine13),
			Runtime.Intern(GameText::TutorialInitializeLine14),
			Runtime.Intern(GameText::TutorialInitializeLine15),
			Runtime.Intern(GameText::TutorialInitializeLine16),
			Runtime.Intern(GameText::TutorialInitializeLine17),
			Runtime.Intern(L"")});
	Runtime.Static(Kind::Tutorial, Shared::TutorialLines) = Lines;
	const GameValue PortraitIndices = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.FillRows(PortraitIndices, 0, Kind::ArrayOfByte, GameTables::TutorialPortraitIndices);
	Runtime.Static(Kind::Tutorial, Shared::TutorialPortraitIndices) = PortraitIndices;
	const GameValue PortraitFiles = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(PortraitFiles,
		0,
		{Runtime.Intern(GameResource::AssetPhoto0Img),
			Runtime.Intern(GameResource::AssetPhoto1Img),
			Runtime.Intern(GameResource::AssetPhoto2Img),
			Runtime.Intern(GameResource::AssetMonsterFace6Img),
			Runtime.Intern(GameResource::AssetPhoto4Img)});
	Runtime.Static(Kind::Tutorial, Shared::TutorialPortraitFiles) = PortraitFiles;
	const GameValue DirectionPrompts = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.FillRows(DirectionPrompts, 0, Kind::ArrayOfInt, GameTables::TutorialDirectionPrompts);
	Runtime.Static(Kind::Tutorial, Shared::TutorialDirectionPrompts) = DirectionPrompts;
}

void TutorialLogic::InitializeTutorialState(Engine& Runtime, GameValue Self, GameValue StageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::PrepareBattle(Runtime, Self, 0);
	Runtime.Field(Self, FieldId::TutorialPromptIndex) = 0;
	Runtime.Field(Self, FieldId::TutorialStageStep) =
		HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime));
	const GameValue Widget = Runtime.New(Kind::Widget);
	WidgetLogic::InitializeWidgetState(Runtime, Widget);
	Runtime.Field(Self, FieldId::TutorialWidget) = Widget;
}

void TutorialLogic::LoadBattlefield(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TerrainTop =
		IntMath::Add(Runtime.At(Runtime.At(CombatLogic::GetBattlefieldData(Runtime), 0), 0), 8);
	const GameValue TerrainHeight =
		IntMath::Subtract(Runtime.At(Runtime.At(CombatLogic::GetBattlefieldData(Runtime), 0), 1), 16);
	const GameValue BattleBackground = Runtime.New(Kind::BattleBackground);
	BattleBackgroundLogic::InitializeBattleBackgroundState(Runtime, BattleBackground, Self, 0, 1);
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
		TerrainTop,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		TerrainHeight);
	Runtime.Field(Self, FieldId::CombatEnemyLayer) = WidgetGroup;
	Behavior::WidgetGroupAddChild(Runtime, StripAt, WidgetGroup);
	const GameValue StripAt2 =
		LayerViewportLogic::GetStripAt(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), BackdropType);
	const GameValue Battlefield = Runtime.New(Kind::Battlefield);
	BattlefieldLogic::InitializeBattlefieldState(Runtime,
		Battlefield,
		0,
		TerrainTop,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		TerrainHeight);
	Runtime.Field(Self, FieldId::CombatArena) = Battlefield;
	Behavior::WidgetGroupAddChild(Runtime, StripAt2, Battlefield);
	const GameValue StripAt3 =
		LayerViewportLogic::GetStripAt(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground), BackdropType);
	const GameValue EffectLayer = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		EffectLayer,
		0,
		TerrainTop,
		BackgroundLayerSetLogic::GetWidth(
			Runtime, LayerViewportLogic::GetLayerSet(Runtime, Runtime.Field(Self, FieldId::CombatBattleBackground))),
		TerrainHeight);
	Runtime.Field(Self, FieldId::CombatEffectLayer) = EffectLayer;
	Behavior::WidgetGroupAddChild(Runtime, StripAt3, EffectLayer);
}

void TutorialLogic::PrepareEncounter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TutorialLogic::EnterStage(Runtime, Self, 20);
}

void TutorialLogic::SetupBattleHud(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::SetupBattleHud(Runtime, Self);
	WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::CombatMapBanner), 0);
	WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::CombatBattleHud), 0);
	WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::CombatSkillBar), 0);
	const GameValue Paragraph = Runtime.New(Kind::Paragraph);
	const GameValue Line = Runtime.At(Runtime.Static(Kind::Tutorial, Shared::TutorialLines), 0);
	ParagraphLogic::WrapParagraphToBounds(Runtime,
		Paragraph,
		Line,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::TutorialSetupBattleHudWidthInset),
		72);
	Runtime.Field(Self, FieldId::TutorialDialogue) = Paragraph;
	const GameValue Dialogue = Runtime.Field(Self, FieldId::TutorialDialogue);
	WidgetLogic::MoveTo(Runtime,
		Dialogue,
		LayoutRules::TutorialSetupBattleHudMoveToTargetX,
		IntMath::Add(
			IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::TutorialSetupBattleHudHeightInset),
			LayoutRules::TutorialSetupBattleHudHeightOffset));
	const GameValue Picture = Runtime.New(Kind::Picture);
	const GameValue PortraitFiles = Runtime.Static(Kind::Tutorial, Shared::TutorialPortraitFiles);
	const GameValue PortraitIndices = Runtime.Static(Kind::Tutorial, Shared::TutorialPortraitIndices);
	PictureLogic::BindBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(Runtime,
			Runtime.At(PortraitFiles,
				Runtime.At(Runtime.At(PortraitIndices, Runtime.Field(Self, FieldId::TutorialStageStep)), 0))));
	Runtime.Field(Self, FieldId::TutorialPortrait) = Picture;
	const GameValue Portrait = Runtime.Field(Self, FieldId::TutorialPortrait);
	WidgetLogic::MoveTo(Runtime,
		Portrait,
		0,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::TutorialSetupBattleHudHeightInset));
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::TutorialPortrait), 36);
}

void TutorialLogic::ShowPage(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Dialogue = Runtime.Field(Self, FieldId::TutorialDialogue);
	ParagraphLogic::SetText(
		Runtime, Dialogue, Runtime.At(Runtime.Static(Kind::Tutorial, Shared::TutorialLines), Index));
	const GameValue Portrait = Runtime.Field(Self, FieldId::TutorialPortrait);
	const GameValue PortraitFiles = Runtime.Static(Kind::Tutorial, Shared::TutorialPortraitFiles);
	const GameValue PortraitIndices = Runtime.Static(Kind::Tutorial, Shared::TutorialPortraitIndices);
	PictureLogic::SetImage(Runtime,
		Portrait,
		AssetLoaderLogic::LoadImageResource(Runtime,
			Runtime.At(PortraitFiles,
				Runtime.At(Runtime.At(PortraitIndices, Runtime.Field(Self, FieldId::TutorialStageStep)), Index))));
	PictureLogic::ResizeToImage(Runtime, Runtime.Field(Self, FieldId::TutorialPortrait));
}

void TutorialLogic::SpawnWave(Engine& Runtime, GameValue Self, GameValue WaveIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WaveIndex == 0)
	{
		const GameValue SpawnCenterX =
			IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
				LayoutRules::TutorialSpawnWaveWidthInset);
		const GameValue Encounter = Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataEncounters), 0);

		const GameValue ScaledEncounter = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionPlacement), CombatUnits::BasisPoints);
		const GameValue BuildFirstPath = EnemyActorLogic::BuildFirstPath(Runtime,
			ScaledEncounter,
			IntMath::Multiply(
				Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnPosition), CombatUnits::BasisPoints),
			1,
			1);
		const GameValue ScaledEncounter2 = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnType), CombatUnits::BasisPoints);
		const GameValue BuildSecondPath = EnemyActorLogic::BuildSecondPath(Runtime,
			ScaledEncounter2,
			IntMath::Multiply(Runtime.Field(Encounter, FieldId::EncounterDefinitionWaveType), CombatUnits::BasisPoints),
			1,
			1);
		const GameValue ScaledEncounter3 = IntMath::Multiply(
			Runtime.Field(Encounter, FieldId::EncounterDefinitionSpawnGroup), CombatUnits::BasisPoints);
		const GameValue BuildThirdPath = EnemyActorLogic::BuildThirdPath(Runtime,
			ScaledEncounter3,
			IntMath::Multiply(
				Runtime.Field(Encounter, FieldId::EncounterDefinitionWaveGroup), CombatUnits::BasisPoints),
			1,
			1);

		for (GameValue EnemyIndex = 0; EnemyIndex < 4; EnemyIndex = IntMath::Add(EnemyIndex, 1))
		{
			const GameValue Enemy = EnemyActorLogic::SpawnForType(Runtime, Self, 0, 1);
			const GameValue EnemyActorValueEntry = Runtime.At(BuildFirstPath, 0);
			const GameValue EnemyActorValueEntry2 = Runtime.At(BuildSecondPath, 0);
			EnemyActorLogic::SetCombatStats(
				Runtime, Enemy, 1, EnemyActorValueEntry, EnemyActorValueEntry2, Runtime.At(BuildThirdPath, 0));
			const GameValue SpawnLeft = IntMath::Subtract(SpawnCenterX, AttackRules::TutorialFirstWaveRadius);
			const GameValue SpawnX = GameRandomLogic::NextInRange(
				Runtime, SpawnLeft, IntMath::Add(SpawnCenterX, AttackRules::TutorialFirstWaveRadius));
			WidgetLogic::MoveTo(Runtime,
				Enemy,
				SpawnX,
				GameRandomLogic::NextInRange(Runtime,
					RandomRanges::TutorialSpawnWaveMinimum,
					IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
						LayoutRules::TutorialSpawnWaveHeightInset)));
			BattleSpriteLogic::SetHitFlashTicks(Runtime,
				Enemy,
				IntMath::Add(Timing::EnemySpawnInitialDelayTicks,
					IntMath::Multiply(EnemyIndex, Timing::EnemySpawnSpacingTicks)));
			BattleSpriteLogic::SetRemainingTicks(Runtime,
				Enemy,
				IntMath::Add(Timing::EnemySpawnInitialDelayTicks,
					IntMath::Multiply(EnemyIndex, Timing::EnemySpawnSpacingTicks)));
			BattleSpriteLogic::FaceDirection(Runtime, Enemy, 2);
			EnemyActorLogic::SetStageFlag(Runtime, Enemy, 0);
			EnemyActorLogic::LoadEnemyStats(Runtime, Enemy);
			BattlefieldLogic::AddChild(Runtime, Runtime.Field(Self, FieldId::CombatArena), Enemy);
		}

		return;
	}

	if (WaveIndex != 1)
	{
		if (WaveIndex != 2)
		{
			return;
		}

		const GameValue SpawnCenterX =
			IntMath::Subtract(IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
								  LayoutRules::TutorialSpawnWaveWidthInsetStep3),
				LayoutRules::TutorialSpawnWaveWidthInsetStep2);
		const GameValue Enemy = EnemyActorLogic::SpawnForType(Runtime, Self, 18, 1);
		const GameValue SpawnLeft = IntMath::Subtract(SpawnCenterX, AttackRules::TutorialLastWaveInset);
		WidgetLogic::MoveTo(Runtime,
			Enemy,
			SpawnLeft,
			IntMath::ShiftRight(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::CombatArena)), 1));
		EnemyActorLogic::SetCombatStats(Runtime, Enemy, 1, 1, 1, 1);
		BattleSpriteLogic::SetHitFlashTicks(Runtime, Enemy, AttackRules::TutorialSpawnWaveHitFlashTicks);
		BattleSpriteLogic::SetRemainingTicks(Runtime, Enemy, AttackRules::TutorialSpawnWaveNewRemainingTicks);
		EnemyActorLogic::SetStageFlag(Runtime, Enemy, 0);
		BattlefieldLogic::AddChild(Runtime, Runtime.Field(Self, FieldId::CombatArena), Enemy);
		return;
	}

	const GameValue FormationX =
		IntMath::Subtract(IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
							  LayoutRules::TutorialSpawnWaveWidthInsetStep3),
			LayoutRules::TutorialSpawnWaveWidthInsetStep2);

	for (GameValue Row = 0; Row < 2; Row = IntMath::Add(Row, 1))
	{
		const GameValue Enemy = EnemyActorLogic::SpawnForType(Runtime, Self, 2, 1);
		WidgetLogic::MoveTo(Runtime,
			Enemy,
			FormationX,
			IntMath::Add(
				AttackRules::TutorialSecondWaveTop, IntMath::Multiply(Row, AttackRules::TutorialSecondWaveSpacing)));
		EnemyActorLogic::SetCombatStats(Runtime, Enemy, 1, 1, 1, 1);
		BattleSpriteLogic::SetHitFlashTicks(Runtime, Enemy, AttackRules::TutorialSpawnWaveHitFlashTicks);
		BattleSpriteLogic::SetRemainingTicks(Runtime, Enemy, AttackRules::TutorialSpawnWaveNewRemainingTicks);
		EnemyActorLogic::SetStageFlag(Runtime, Enemy, 0);
		BattlefieldLogic::AddChild(Runtime, Runtime.Field(Self, FieldId::CombatArena), Enemy);
	}

	const GameValue Leader = EnemyActorLogic::SpawnForType(Runtime, Self, 14, 1);
	WidgetLogic::MoveTo(Runtime, Leader, FormationX, LayoutRules::TutorialSpawnWaveMoveToTargetY);
	EnemyActorLogic::SetCombatStats(Runtime, Leader, 1, 1, 1, 1);
	BattleSpriteLogic::SetHitFlashTicks(Runtime, Leader, AttackRules::TutorialSpawnWaveHitFlashTicks);
	BattleSpriteLogic::SetRemainingTicks(Runtime, Leader, AttackRules::TutorialSpawnWaveNewRemainingTicks);
	EnemyActorLogic::SetStageFlag(Runtime, Leader, 0);
	BattlefieldLogic::AddChild(Runtime, Runtime.Field(Self, FieldId::CombatArena), Leader);
}

void TutorialLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::Tick(Runtime, Self);

	GameValue PracticeComplete = 0;
	const int StageIndex = int(Runtime.Field(Self, FieldId::TutorialStage));

	if (StageIndex == 1 || StageIndex == 3 || StageIndex == 7 || StageIndex == 9 || StageIndex == 13 ||
		StageIndex == 17 || StageIndex == 21 || StageIndex == 24)
	{
		ParagraphLogic::Tick(Runtime, Runtime.Field(Self, FieldId::TutorialDialogue));
		return;
	}
	else if (StageIndex == 10 || StageIndex == 14 || StageIndex == 18)
	{
		if (Runtime.Field(Self, FieldId::TutorialPromptIndex) > 0)
		{
			Runtime.Field(Self, FieldId::TutorialPromptIndex) =
				IntMath::Subtract(Runtime.Field(Self, FieldId::TutorialPromptIndex), 10);
			const GameValue BattleLayer = Runtime.Field(Self, FieldId::CombatBattleLayer);
			WidgetLogic::MoveTo(
				Runtime, BattleLayer, 0, IntMath::Subtract(0, Runtime.Field(Self, FieldId::TutorialPromptIndex)));
			PracticeComplete = 0;
		}
		else
		{
			PracticeComplete = 1;
		}

		if (PracticeComplete == 0)
		{
			return;
		}

		TutorialLogic::EnterStage(Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::TutorialStage), 1));
		return;
	}
	else if (StageIndex == 12 || StageIndex == 16 || StageIndex == 20)
	{
		if (AnimatedSpriteLogic::GetAction(Runtime, Runtime.Field(Self, FieldId::CombatHero)) != 0)
		{
			return;
		}

		if (TutorialLogic::AdvancePrompt(Runtime, Self) == 0)
		{
			return;
		}

		TutorialLogic::EnterStage(Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::TutorialStage), 1));
		return;
	}

	switch (StageIndex)
	{
		case 0:
		{
			if (TutorialLogic::AdvancePrompt(Runtime, Self) == 0)
			{
				return;
			}

			TutorialLogic::EnterStage(Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::TutorialStage), 1));
			return;
		}
		case 2:
		{
			GameValue Index = 0;

			while (Index < 3)
			{
				HeroActorLogic::Move(Runtime,
					Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), Index),
					AttackRules::TutorialTickDeltaX,
					0);
				Index = IntMath::Add(Index, 1);
			}

			if (Behavior::WidgetScreenX(Runtime, Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), 0)) < 200)
			{
				return;
			}

			TutorialLogic::EnterStage(Runtime, Self, 3);
			return;
		}
		case 4:
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TutorialWidget));

			if (ScreenX < IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
							  LayoutRules::TutorialTickWidthInset))
			{
				WidgetLogic::MoveBy(
					Runtime, Runtime.Field(Self, FieldId::TutorialWidget), AttackRules::TutorialTickDeltaXStep2, 0);
				return;
			}

			TutorialLogic::EnterStage(Runtime, Self, 5);
			Runtime.Field(Self, FieldId::TutorialHoldTicks) = Timing::TutorialTickHoldTicks;
			return;
		}
		case 5:
		{
			if (Runtime.Field(Self, FieldId::TutorialHoldTicks) <= 0)
			{
				TutorialLogic::EnterStage(Runtime, Self, 6);
				return;
			}

			Runtime.Field(Self, FieldId::TutorialHoldTicks) =
				IntMath::Subtract(Runtime.Field(Self, FieldId::TutorialHoldTicks), 1);
			return;
		}
		case 6:
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::TutorialWidget));

			if (ScreenX <=
				Behavior::WidgetScreenX(Runtime, Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), 0)))
			{
				TutorialLogic::EnterStage(Runtime, Self, 7);
				return;
			}

			WidgetLogic::MoveBy(
				Runtime, Runtime.Field(Self, FieldId::TutorialWidget), AttackRules::TutorialTickDeltaXStep3, 0);
			return;
		}
		case 8:
		{
			GameValue Index = 1;

			for (GameValue Index2 = 0; Index2 < 3; Index2 = IntMath::Add(Index2, 1))
			{
				if (Index2 != Runtime.Field(Self, FieldId::TutorialStageStep))
				{
					HeroActorLogic::Move(Runtime,
						Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), Index2),
						AttackRules::TutorialTickDeltaXStep4,
						0);

					if (Behavior::WidgetScreenX(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), Index2)) > 80)
					{
						Index = 0;
					}
					else
					{
						if (WidgetLogic::ParentGroup(
								Runtime, Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), Index2)) != 0)
						{
							const GameValue Arena = Runtime.Field(Self, FieldId::CombatArena);
							WidgetGroupLogic::RemoveChild(
								Runtime, Arena, Runtime.At(Runtime.Field(Self, FieldId::TutorialHeroes), Index2));
						}
					}
				}
			}

			if (Index == 0)
			{
				return;
			}

			TutorialLogic::EnterStage(Runtime, Self, 9);
			return;
		}
		case 23:
		{
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero));

			if (ScreenX > IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
							  LayoutRules::TutorialTickWidthInsetStep2))
			{
				TutorialLogic::EnterStage(Runtime, Self, 24);
				return;
			}

			HeroActorLogic::Move(Runtime, Runtime.Field(Self, FieldId::CombatHero), AttackRules::TutorialTickDeltaX, 0);
			return;
		}
		case 25:
		{
			HeroActorLogic::Move(Runtime, Runtime.Field(Self, FieldId::CombatHero), AttackRules::TutorialTickDeltaX, 0);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::CombatHero));

			if (ScreenX <= IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::CombatArena)),
							   LayoutRules::TutorialTickWidthInsetStep3))
			{
				return;
			}

			TutorialLogic::EnterStage(Runtime, Self, 99);
			return;
		}
		default:
		{
			return;
		}
	}
}
