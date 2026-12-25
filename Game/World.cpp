#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void ScreenFadeLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::Translate(
		Runtime, Context, AttackRules::ScreenFadeDrawDeltaX, AttackRules::ScreenFadeDrawDeltaY);
	GameValue Index = 0;
	GameValue Index2 = 0;
	DrawingContextLogic::SetColor(Runtime, Context, 0);

	switch (int(Runtime.Field(Self, FieldId::ScreenFadeLeft)))
	{
		case 0:
		{
			GameValue Index3 = IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
				LayoutRules::ScreenFadeDrawHeightInset);
			GameValue Index4 = 0;

			while (Index4 < Runtime.Field(Self, FieldId::ScreenFadeExtent))
			{
				GameValue Index5 = 0;

				while (Index5 < Runtime.Field(Self, FieldId::ScreenFadeTop))
				{
					const GameValue ScaledIndex = IntMath::ShiftLeft(Index5, 4);
					Behavior::ScreenFadeDrawContent(Runtime,
						Self,
						Context,
						ScaledIndex,
						Index3,
						Runtime.At(Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps), Index4));
					Index5 = IntMath::Add(Index5, 1);
				}

				Index3 = IntMath::Add(Index3, -16);
				Index4 = IntMath::Add(Index4, 1);
			}

			break;
		}
		case 1:
		{
			GameValue Index3 = 0;

			while (Index3 < Runtime.Field(Self, FieldId::ScreenFadeExtent))
			{
				GameValue Index4 = 0;

				while (Index4 < Runtime.Field(Self, FieldId::ScreenFadeTop))
				{
					const GameValue ScaledIndex = IntMath::ShiftLeft(Index4, 4);
					Behavior::ScreenFadeDrawContent(Runtime,
						Self,
						Context,
						ScaledIndex,
						Index2,
						Runtime.At(Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps), Index3));
					Index4 = IntMath::Add(Index4, 1);
				}

				Index2 = IntMath::Add(Index2, 16);
				Index3 = IntMath::Add(Index3, 1);
			}

			break;
		}
		case 2:
		{
			GameValue Index3 = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)),
				LayoutRules::ScreenFadeDrawWidthInset);
			GameValue Index4 = 0;

			while (Index4 < Runtime.Field(Self, FieldId::ScreenFadeTop))
			{
				for (GameValue Index5 = 0; Index5 < Runtime.Field(Self, FieldId::ScreenFadeExtent);
					Index5 = IntMath::Add(Index5, 1))
				{
					const GameValue ScaledIndex = IntMath::ShiftLeft(Index5, 4);
					Behavior::ScreenFadeDrawContent(Runtime,
						Self,
						Context,
						Index3,
						ScaledIndex,
						Runtime.At(Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps), Index4));
				}

				Index3 = IntMath::Add(Index3, -16);
				Index4 = IntMath::Add(Index4, 1);
			}

			break;
		}
		case 3:
		{
			for (GameValue Index3 = 0; Index3 < Runtime.Field(Self, FieldId::ScreenFadeTop);
				Index3 = IntMath::Add(Index3, 1))
			{
				for (GameValue Index4 = 0; Index4 < Runtime.Field(Self, FieldId::ScreenFadeExtent);
					Index4 = IntMath::Add(Index4, 1))
				{
					const GameValue ScaledIndex = IntMath::ShiftLeft(Index4, 4);
					Behavior::ScreenFadeDrawContent(Runtime,
						Self,
						Context,
						Index,
						ScaledIndex,
						Runtime.At(Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps), Index3));
				}

				Index = IntMath::Add(Index, 16);
			}

			break;
		}
		default:
		{
			break;
		}
	}

	DrawingContextLogic::Translate(
		Runtime, Context, AttackRules::ScreenFadeDrawDeltaXStep2, AttackRules::ScreenFadeDrawDeltaYStep2);
}

void ScreenFadeLogic::DrawContent(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TileInset)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TileHalfSize = IntMath::Subtract(8, TileInset);
	const GameValue AdjustedX = IntMath::Subtract(X, TileHalfSize);
	const GameValue AdjustedY = IntMath::Subtract(Y, TileHalfSize);
	const GameValue ScaledDifference = IntMath::ShiftLeft(TileHalfSize, 1);
	DrawingContextLogic::FillRectangle(
		Runtime, Context, AdjustedX, AdjustedY, ScaledDifference, IntMath::ShiftLeft(TileHalfSize, 1));
}

void ScreenFadeLogic::FinishFade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::SetVisible(Runtime, Self, 0);
	Behavior::SceneOnFadeComplete(Runtime, Behavior::WidgetParentScene(Runtime, Self));
}

bool ScreenFadeLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void ScreenFadeLogic::PrepareScreenFade(Engine& Runtime, GameValue Self, GameValue FadeTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::ScreenFadeLeft) = FadeTicks;
	Runtime.Field(Self, FieldId::ScreenFadeTop) =
		Runtime.Divide(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)), 16);
	Runtime.Field(Self, FieldId::ScreenFadeExtent) =
		Runtime.Divide(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)), 16);

	const int FadeRemaining = int(Runtime.Field(Self, FieldId::ScreenFadeLeft));

	if (FadeRemaining == 0 || FadeRemaining == 1)
	{
		Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps) =
			Runtime.Array(Kind::ArrayOfByte, Runtime.Field(Self, FieldId::ScreenFadeExtent));
		return;
	}
	else if (FadeRemaining == 2 || FadeRemaining == 3)
	{
		Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps) =
			Runtime.Array(Kind::ArrayOfByte, Runtime.Field(Self, FieldId::ScreenFadeTop));
		return;
	}

	return;
}

void ScreenFadeLogic::Tick(Engine& Runtime, GameValue Self)
{
	Runtime.MarkTransition();

	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = 0;
	const GameValue CurrentStep = Runtime.Field(Self, FieldId::ScreenFadeCurrentStep);

	if (CurrentStep < Runtime.Length(Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps)))
	{
		Runtime.Field(Self, FieldId::ScreenFadeCurrentStep) =
			IntMath::Add(Runtime.Field(Self, FieldId::ScreenFadeCurrentStep), 1);
	}

	for (GameValue Index2 = 0; Index2 < Runtime.Field(Self, FieldId::ScreenFadeCurrentStep);
		Index2 = IntMath::Add(Index2, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps), Index2) < 8)
		{
			const GameValue OpacitySteps = Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps);
			Runtime.At(OpacitySteps, Index2) = int8_t(IntMath::Add(Runtime.At(OpacitySteps, Index2), 1));
		}
		else
		{
			Index = IntMath::Add(Index, 1);
		}
	}

	if (Index < Runtime.Length(Runtime.Field(Self, FieldId::ScreenFadeOpacitySteps)))
	{
		return;
	}

	Behavior::ScreenFadeFinishFade(Runtime, Self);
}

void ChapterSceneLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
	ParagraphLogic::Draw(Runtime, Runtime.Field(Self, FieldId::ChapterSceneParagraph), Context);
	DrawingContextLogic::SetColor(Runtime, Context, Palette::White);

	if (Runtime.Field(Self, FieldId::ChapterSceneSlideIndex) != 1)
	{
		return;
	}

	const GameValue Text = Runtime.Intern(GameText::ChapterSceneDrawContentLine1);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text,
		LayoutRules::ChapterSceneDrawContentDrawStringX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::ChapterSceneDrawContentHeightInset),
		36);
}

bool ChapterSceneLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TopChild = WidgetGroupLogic::TopChild(Runtime, Self);

	if (TopChild != 0 && WidgetLogic::HandlesInput(Runtime, TopChild) != 0)
	{
		return Behavior::WidgetHandleInput(Runtime, TopChild, EventType, ButtonMask);
	}

	switch (int(EventType))
	{
		case 1:
		{
			const int ButtonCode = int(ButtonMask);

			if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
			{
				if (Runtime.Field(Self, FieldId::ChapterSceneSlideIndex) != 1)
				{
					return false;
				}

				Runtime.Field(Self, FieldId::ChapterSceneSlideIndex) = 2;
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

void ChapterSceneLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ChapterScene, __FUNCTION__);

	const GameValue Captions = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(Captions,
		0,
		{Runtime.Intern(GameText::HeroSelectInitializeLine3),
			Runtime.Intern(GameText::HeroSelectInitializeLine4),
			Runtime.Intern(GameText::ChapterSceneInitializeLine1)});
	Runtime.Static(Kind::ChapterScene, Shared::ChapterSceneCaptions) = Captions;
}

void ChapterSceneLogic::OnEnter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MusicPlayerLogic::LoopTrack(Runtime, Runtime.Intern(GameResource::AssetMusicCoverMid));
	ChapterSceneLogic::ShowChapter(Runtime, Self, 0);
}

void ChapterSceneLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::ChapterSceneSlideIndex)))
	{
		case 0:
		{
			const GameValue SlideTicks = Runtime.Field(Self, FieldId::ChapterSceneSlideTicks);

			if (SlideTicks >=
				IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::ChapterSceneTransitionTable)), 1))
			{
				Runtime.Field(Self, FieldId::ChapterSceneSlideIndex) = 1;
				return;
			}

			Runtime.Field(Self, FieldId::ChapterSceneSlideTicks) =
				IntMath::Add(Runtime.Field(Self, FieldId::ChapterSceneSlideTicks), 1);
			const GameValue Paragraph = Runtime.Field(Self, FieldId::ChapterSceneParagraph);
			const GameValue TransitionTable = Runtime.Field(Self, FieldId::ChapterSceneTransitionTable);
			ParagraphLogic::SetTextColor(
				Runtime, Paragraph, Runtime.At(TransitionTable, Runtime.Field(Self, FieldId::ChapterSceneSlideTicks)));
			return;
		}
		case 1:
		{
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::ChapterSceneSlideTicks) > 0)
			{
				Runtime.Field(Self, FieldId::ChapterSceneSlideTicks) =
					IntMath::Subtract(Runtime.Field(Self, FieldId::ChapterSceneSlideTicks), 1);
				const GameValue Paragraph = Runtime.Field(Self, FieldId::ChapterSceneParagraph);
				const GameValue TransitionTable = Runtime.Field(Self, FieldId::ChapterSceneTransitionTable);
				ParagraphLogic::SetTextColor(Runtime,
					Paragraph,
					Runtime.At(TransitionTable, Runtime.Field(Self, FieldId::ChapterSceneSlideTicks)));
				return;
			}

			const GameValue ElapsedTicks = Runtime.Field(Self, FieldId::ChapterSceneElapsedTicks);

			if (ElapsedTicks < IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::ChapterSceneLines)), 1))
			{
				ChapterSceneLogic::ShowChapter(
					Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::ChapterSceneElapsedTicks), 1));
				Runtime.Field(Self, FieldId::ChapterSceneSlideIndex) = 0;
				return;
			}

			const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
			const GameValue DifficultyIndex =
				Difficulty <= SaveGameLogic::UnlockedDifficulty(Runtime) && SaveGameLogic::GetDifficulty(Runtime) < 2;
			const GameValue UnlockedDifficulty = SaveGameLogic::UnlockedDifficulty(Runtime);
			SaveGameLogic::SetSlotProgress(Runtime,
				std::max<GameValue>(UnlockedDifficulty, IntMath::Add(SaveGameLogic::GetDifficulty(Runtime), 1)));
			SaveGameLogic::SaveHeroes(Runtime);
			const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
			const GameValue TitleScene = Runtime.New(Kind::TitleScene);
			TitleSceneLogic::PrepareTitleScene(Runtime, TitleScene);
			SceneTransitionLogic::PrepareSceneTransition(Runtime, SceneTransition, TitleScene);
			Behavior::WidgetGroupAddChild(Runtime, Self, SceneTransition);

			if (DifficultyIndex == 0)
			{
				return;
			}

			const GameValue Notification = Runtime.New(Kind::Notification);
			const GameValue Rows = Runtime.Array(Kind::ArrayOfObject, 2);
			Runtime.At(Rows, 0) = Runtime.Intern(GameText::ChapterSceneOnTickLine1);
			const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

			const GameValue HeroClasses = Runtime.Static(Kind::GameData, Shared::HeroClasses);
			const GameValue Builder = Runtime.AppendText(TextBuilder,
				Runtime.Field(
					Runtime.At(HeroClasses, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime))),
					FieldId::HeroClassName));
			const GameValue Captions = Runtime.Static(Kind::ChapterScene, Shared::ChapterSceneCaptions);
			const GameValue Builder2 = Runtime.AppendText(
				Builder, Runtime.At(Captions, IntMath::Add(SaveGameLogic::GetDifficulty(Runtime), 1)));
			Runtime.At(Rows, 1) =
				Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameText::ChapterSceneOnTickLine2)));
			NotificationLogic::BuildNotification(Runtime, Notification, Rows);
			Behavior::WidgetGroupAddChild(Runtime, Self, Notification);
			return;
		}
		default:
		{
			return;
		}
	}
}

void ChapterSceneLogic::PrepareChapterScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::PrepareGameScene(Runtime, Self);
	const GameValue Lines = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.At(Lines, 0) = Runtime.Intern(GameText::ChapterSceneCreateLine1);
	Runtime.At(Lines, 1) = Runtime.Intern(GameText::ChapterSceneCreateLine2);
	Runtime.At(Lines, 2) = Runtime.Intern(GameText::ChapterSceneCreateLine3);
	Runtime.At(Lines, 3) = Runtime.Intern(GameText::ChapterSceneCreateLine4);
	Runtime.At(Lines, 4) = Runtime.Intern(GameText::ChapterSceneCreateLine5);
	Runtime.Field(Self, FieldId::ChapterSceneLines) = Lines;
}

void ChapterSceneLogic::ShowChapter(Engine& Runtime, GameValue Self, GameValue SlideTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ChapterSceneElapsedTicks) = SlideTicks;

	if (Runtime.Field(Self, FieldId::ChapterSceneParagraph) == 0)
	{
		const GameValue Paragraph = Runtime.New(Kind::Paragraph);
		const GameValue Lines = Runtime.Field(Self, FieldId::ChapterSceneLines);
		const GameValue ElapsedTick = Runtime.At(Lines, Runtime.Field(Self, FieldId::ChapterSceneElapsedTicks));
		const GameValue TextWidth =
			IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::ChapterSceneShowChapterWidthInset);
		ParagraphLogic::WrapParagraphToBounds(Runtime,
			Paragraph,
			ElapsedTick,
			TextWidth,
			IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::ChapterSceneShowChapterHeightInset));
		Runtime.Field(Self, FieldId::ChapterSceneParagraph) = Paragraph;
	}
	else
	{
		const GameValue Paragraph2 = Runtime.Field(Self, FieldId::ChapterSceneParagraph);
		const GameValue Lines = Runtime.Field(Self, FieldId::ChapterSceneLines);
		ParagraphLogic::SetText(
			Runtime, Paragraph2, Runtime.At(Lines, Runtime.Field(Self, FieldId::ChapterSceneElapsedTicks)));
	}

	Runtime.Field(Self, FieldId::ChapterSceneTransitionTable) =
		GameRandomLogic::BuildTransitionTable(Runtime, 0, Palette::Parchment);
	ParagraphLogic::SetTextColor(Runtime, Runtime.Field(Self, FieldId::ChapterSceneParagraph), 0);
	ParagraphLogic::AdvanceText(Runtime, Runtime.Field(Self, FieldId::ChapterSceneParagraph));
	const GameValue Paragraph3 = Runtime.Field(Self, FieldId::ChapterSceneParagraph);
	const GameValue CenterX = IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1);
	const GameValue Height = WidgetLogic::Height(Runtime, Self);
	WidgetLogic::MoveTo(Runtime,
		Paragraph3,
		CenterX,
		IntMath::ShiftRight(
			IntMath::Subtract(
				Height, ParagraphLogic::TextHeight(Runtime, Runtime.Field(Self, FieldId::ChapterSceneParagraph))),
			1));
	ParagraphLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::ChapterSceneParagraph));
}

void WorldSceneLogic::OnEnter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MusicPlayerLogic::LoopTrack(Runtime, Runtime.Intern(GameResource::AssetMusicWorldMid));
	const GameValue WorldOverlay = Runtime.New(Kind::WorldOverlay);
	WorldOverlayLogic::BuildWorldOverlay(Runtime, WorldOverlay);
	Runtime.Field(Self, FieldId::WorldSceneWorldOverlay) = WorldOverlay;
	Behavior::WidgetGroupAddChild(Runtime, Self, WorldOverlay);
}

void WorldSceneLogic::OnFadeComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::TownProgress(Runtime) != 4)
	{
		return;
	}

	SaveGameLogic::SetTownProgress(Runtime, 5);
}

void WorldSceneLogic::OnLeave(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::OnLeave(Runtime, Self);
	SaveGameLogic::SaveHeroes(Runtime);
}

void WorldSceneLogic::PrepareWorldScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSceneLogic::PrepareGameScene(Runtime, Self);
}
