#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void AudioPanelLogic::BuildAudioPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	const GameValue PanelTop =
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)),
								LayoutRules::AudioPanelBuildHeightInset),
			1);
	Behavior::WidgetSetBounds(Runtime,
		Self,
		LayoutRules::AudioPanelBuildSetBoundsLeft,
		PanelTop,
		IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)),
			LayoutRules::AudioPanelBuildWidthInset),
		LayoutRules::AudioPanelBuildSetBoundsHeight);
	const GameValue Text = Runtime.Intern(GameText::BackpackCreateLine1);
	PanelLogic::SetHints(Runtime, Self, Text, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool AudioPanelLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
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
					WidgetLogic::SetVisible(Runtime, Self, 0);
					return false;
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

	return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void AudioPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AudioPanel, __FUNCTION__);

	const GameValue AudioChoices = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(AudioChoices,
		0,
		{Runtime.Intern(GameText::AudioPanelInitializeLine1),
			Runtime.Intern(GameText::AudioPanelInitializeLine2),
			Runtime.Intern(GameText::AudioPanelInitializeLine3)});
	Runtime.Static(Kind::AudioPanel, Shared::AudioPanelAudioChoices) = AudioChoices;
}

void AudioPanelLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	PanelBorderLogic::BuildPanelBorder(Runtime, PanelBorder, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue ChoiceMenu = Runtime.New(Kind::ChoiceMenu);
	const GameValue AudioChoices = Runtime.Static(Kind::AudioPanel, Shared::AudioPanelAudioChoices);
	const GameValue Width2 = WidgetLogic::Width(Runtime, Self);
	ChoiceMenuLogic::BuildChoiceMenu(
		Runtime, ChoiceMenu, Self, AudioChoices, Width2, WidgetLogic::Height(Runtime, Self));
	Runtime.Field(Self, FieldId::AudioPanelChoiceMenu) = ChoiceMenu;
	Behavior::WidgetGroupAddChild(Runtime, Self, ChoiceMenu);
	const GameValue ChoiceMenu2 = Runtime.Field(Self, FieldId::AudioPanelChoiceMenu);
	ChoiceListLogic::SelectIndex(Runtime, ChoiceMenu2, Runtime.Divide(MusicPlayerLogic::GetVolume(Runtime), 20));
}

void AudioPanelLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue List, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MusicPlayerLogic::SetVolume(Runtime, IntMath::Multiply(ChoiceListLogic::SelectedIndex(Runtime, List), 20));
	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void CreditsPanelLogic::BuildCreditsPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool CreditsPanelLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EventType != 1)
	{
		return false;
	}

	if (ButtonMask != 64)
	{
		return false;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
	return false;
}

void CreditsPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::CreditsPanel, __FUNCTION__);

	const GameValue Credits = Runtime.Array(Kind::ArrayOfObject, 10);
	Runtime.Fill(Credits,
		0,
		{Runtime.Intern(GameText::CreditsPanelInitializeLine1),
			Runtime.Intern(GameText::CreditsPanelInitializeLine2),
			Runtime.Intern(GameText::CreditsPanelInitializeLine3),
			Runtime.Intern(GameText::CreditsPanelInitializeLine4),
			Runtime.Intern(GameText::CreditsPanelInitializeLine5),
			Runtime.Intern(GameText::PublisherPhone),
			Runtime.Intern(GameText::CreditsPanelInitializeLine6),
			Runtime.Intern(GameText::PublisherContact),
			Runtime.Intern(GameText::CreditsPanelInitializeLine7),
			Runtime.Intern(GameText::PublisherUrl)});
	Runtime.Static(Kind::CreditsPanel, Shared::CreditsPanelCredits) = Credits;
}

void CreditsPanelLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	PanelBorderLogic::BuildPanelBorder(Runtime, PanelBorder, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue Label = Runtime.New(Kind::Label);
	const GameValue Text = Runtime.Intern(GameText::CreditsPanelOnAttachLine1);
	LabelLogic::InitializeLabelState(Runtime,
		Label,
		Text,
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1),
		LayoutRules::CreditsPanelOnAttachLabelOriginY,
		17,
		Palette::Copper,
		Palette::Parchment,
		1);
	Behavior::WidgetGroupAddChild(Runtime, Self, Label);
	const GameValue Paragraph = Runtime.New(Kind::Paragraph);
	const GameValue Credits = Runtime.Static(Kind::CreditsPanel, Shared::CreditsPanelCredits);
	const GameValue ContentWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::CreditsPanelOnAttachWidthInset);
	ParagraphLogic::SetWrappedParagraph(Runtime,
		Paragraph,
		Credits,
		ContentWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::CreditsPanelOnAttachHeightInset));
	Runtime.Field(Self, FieldId::CreditsPanelParagraph) = Paragraph;
	Behavior::WidgetGroupAddChild(Runtime, Self, Paragraph);
	const GameValue Paragraph2 = Runtime.Field(Self, FieldId::CreditsPanelParagraph);
	WidgetLogic::MoveTo(Runtime,
		Paragraph2,
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1),
		LayoutRules::CreditsPanelOnAttachMoveToTargetY);
	ParagraphLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::CreditsPanelParagraph));
	ParagraphLogic::AdvanceText(Runtime, Runtime.Field(Self, FieldId::CreditsPanelParagraph));
}

void HelpPanelLogic::BuildHelpPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool HelpPanelLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EventType != 1)
	{
		return false;
	}

	if (ButtonMask != 64)
	{
		return false;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
	return false;
}

void HelpPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HelpPanel, __FUNCTION__);

	const GameValue HelpText = Runtime.Array(Kind::ArrayOfObject, 11);
	Runtime.Fill(HelpText,
		0,
		{Runtime.Intern(GameText::HelpPanelInitializeLine1),
			Runtime.Intern(GameText::HelpPanelInitializeLine2),
			Runtime.Intern(GameText::HelpPanelInitializeLine3),
			Runtime.Intern(GameText::HelpPanelInitializeLine4),
			Runtime.Intern(GameText::HelpPanelInitializeLine5),
			Runtime.Intern(GameText::HelpPanelInitializeLine6),
			Runtime.Intern(GameText::HelpPanelInitializeLine7),
			Runtime.Intern(GameText::HelpPanelInitializeLine8),
			Runtime.Intern(GameText::HelpPanelInitializeLine9),
			Runtime.Intern(GameText::HelpPanelInitializeLine10),
			Runtime.Intern(GameText::HelpPanelInitializeLine11)});
	Runtime.Static(Kind::HelpPanel, Shared::HelpPanelHelpText) = HelpText;
}

void HelpPanelLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	PanelBorderLogic::BuildPanelBorder(Runtime, PanelBorder, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue Label = Runtime.New(Kind::Label);
	const GameValue Text = Runtime.Intern(GameText::HelpPanelOnAttachLine1);
	LabelLogic::InitializeLabelState(Runtime,
		Label,
		Text,
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1),
		LayoutRules::HelpPanelOnAttachLabelOriginY,
		17,
		Palette::Copper,
		Palette::Parchment,
		1);
	Behavior::WidgetGroupAddChild(Runtime, Self, Label);
	const GameValue Paragraph = Runtime.New(Kind::Paragraph);
	const GameValue HelpText = Runtime.Static(Kind::HelpPanel, Shared::HelpPanelHelpText);
	const GameValue ContentWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::HelpPanelOnAttachWidthInset);
	ParagraphLogic::SetWrappedParagraph(Runtime,
		Paragraph,
		HelpText,
		ContentWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::HelpPanelOnAttachHeightInset));
	Runtime.Field(Self, FieldId::HelpPanelParagraph) = Paragraph;
	Behavior::WidgetGroupAddChild(Runtime, Self, Paragraph);
	const GameValue Paragraph2 = Runtime.Field(Self, FieldId::HelpPanelParagraph);
	WidgetLogic::MoveTo(Runtime,
		Paragraph2,
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1),
		LayoutRules::HelpPanelOnAttachMoveToTargetY);
	ParagraphLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::HelpPanelParagraph));
	ParagraphLogic::AdvanceText(Runtime, Runtime.Field(Self, FieldId::HelpPanelParagraph));
}

void HeroPortraitLogic::BuildHeroPortrait(
	Engine& Runtime, GameValue Self, GameValue HeroSelect, GameValue Index, GameValue InitialAngle)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::HeroPortraitHeroIndex) = Index;
	Runtime.Field(Self, FieldId::HeroPortraitHeroSelect) = HeroSelect;
	const GameValue AnimatedSprite = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, AnimatedSprite, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetGHHOYXma)));
	Runtime.Field(Self, FieldId::HeroPortraitMainAnimation) = AnimatedSprite;
	Behavior::AnimatedSpriteStartAction(Runtime, Runtime.Field(Self, FieldId::HeroPortraitMainAnimation), 2);
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::HeroPortraitMainAnimation));
	const GameValue OverlayAnimation = Runtime.New(Kind::AnimatedSprite);
	AnimatedSpriteLogic::BindAnimationClip(Runtime,
		OverlayAnimation,
		AssetLoaderLogic::FindAnimation(
			Runtime, Runtime.At(Runtime.Static(Kind::HeroSelect, Shared::HeroSelectHeroNames), Index)));
	Runtime.Field(Self, FieldId::HeroPortraitOverlayAnimation) = OverlayAnimation;
	AnimationClipLogic::LoadSheets(
		Runtime, AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::HeroPortraitOverlayAnimation)));
	Runtime.Field(Self, FieldId::HeroPortraitCenterX) = LayoutRules::HeroPortraitCenterX;
	Runtime.Field(Self, FieldId::HeroPortraitCenterY) = LayoutRules::HeroPortraitCenterY;
	Runtime.Field(Self, FieldId::HeroPortraitAngle) = InitialAngle;
	Runtime.Field(Self, FieldId::HeroPortraitDestinationAngle) = Runtime.Field(Self, FieldId::HeroPortraitAngle);
	const GameValue PortraitX = IntMath::Add(LayoutRules::HeroPortraitCenterX,
		IntMath::ShiftRight(
			IntMath::Multiply(LayoutRules::HeroPortraitRadiusX, GameRandomLogic::Cosine(Runtime, InitialAngle)), 10));
	WidgetLogic::MoveTo(Runtime,
		Self,
		PortraitX,
		IntMath::Add(LayoutRules::HeroPortraitCenterY,
			IntMath::ShiftRight(
				IntMath::Multiply(LayoutRules::HeroPortraitRadiusY, GameRandomLogic::Sine(Runtime, InitialAngle)),
				10)));
	const GameValue Slot = HeroSelectLogic::GetSlot(Runtime, HeroSelect);

	if (Slot == Runtime.Field(Self, FieldId::HeroPortraitHeroIndex))
	{
		WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::HeroPortraitMainAnimation), 1);
	}
	else
	{
		WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::HeroPortraitMainAnimation), 0);
	}

	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder =
		Runtime.AppendNumber(Runtime.AppendText(TextBuilder, Runtime.Intern(GameResource::AssetStatue)), Index);
	Runtime.Field(Self, FieldId::HeroPortraitPortraitImage) = AssetLoaderLogic::LoadImageResource(
		Runtime, Runtime.FinishText(Runtime.AppendText(Builder, Runtime.Intern(GameResource::ImageExtension))));
	const GameValue ClassNames = HeroSelectLogic::GetClassNames(Runtime);
	Runtime.Field(Self, FieldId::HeroPortraitAnimationClip) = AssetLoaderLogic::FindAnimation(
		Runtime, Runtime.At(ClassNames, Runtime.Field(Self, FieldId::HeroPortraitHeroIndex)));
	AnimationClipLogic::LoadSheets(Runtime, Runtime.Field(Self, FieldId::HeroPortraitAnimationClip));
	Runtime.Field(Self, FieldId::HeroPortraitCurrentPosition) =
		EquipmentLogic::IconGroup(Runtime, SaveGameLogic::ReadEquipment(Runtime, Index));
}

GameValue HeroPortraitLogic::Destination(Engine& Runtime, GameValue HeroPortrait)
{
	Frame Scope(Runtime, Kind::HeroPortrait, __FUNCTION__);

	return Runtime.Field(HeroPortrait, FieldId::HeroPortraitDestinationAngle);
}

void HeroPortraitLogic::DrawChildren(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::DrawChildren(Runtime, Self, Context);
	const GameValue CurrentAngle = Runtime.Field(Self, FieldId::HeroPortraitAngle);

	if (CurrentAngle == Runtime.Field(Self, FieldId::HeroPortraitDestinationAngle))
	{
		const GameValue Slot = HeroSelectLogic::GetSlot(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect));

		if (Slot == Runtime.Field(Self, FieldId::HeroPortraitHeroIndex))
		{
			const GameValue OverlayAnimation = Runtime.Field(Self, FieldId::HeroPortraitOverlayAnimation);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			WidgetLogic::MoveTo(Runtime, OverlayAnimation, ScreenX, Behavior::WidgetScreenY(Runtime, Self));
			Behavior::AnimatedSpriteDraw(Runtime, Runtime.Field(Self, FieldId::HeroPortraitOverlayAnimation), Context);
			const GameValue Clip =
				AnimatedSpriteLogic::GetClip(Runtime, Runtime.Field(Self, FieldId::HeroPortraitOverlayAnimation));
			const GameValue OverlayPose = AnimationClipLogic::PoseIndex(Runtime,
				Clip,
				0,
				AnimatedSpriteLogic::GetFrame(Runtime, Runtime.Field(Self, FieldId::HeroPortraitOverlayAnimation)));
			const GameValue AnimationClip = Runtime.Field(Self, FieldId::HeroPortraitAnimationClip);
			const GameValue CurrentPosition = Runtime.Field(Self, FieldId::HeroPortraitCurrentPosition);
			const GameValue HeroFrames = HeroSelectLogic::GetHeroFrames(Runtime);
			const GameValue PortraitFrame = Runtime.At(
				Runtime.At(Runtime.At(HeroFrames, Runtime.Field(Self, FieldId::HeroPortraitHeroIndex)), OverlayPose),
				2);
			const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
			const GameValue HeroFrames2 = HeroSelectLogic::GetHeroFrames(Runtime);
			const GameValue AdjustedScreenX = IntMath::Add(WidgetScreenX2,
				Runtime.At(Runtime.At(Runtime.At(HeroFrames2, Runtime.Field(Self, FieldId::HeroPortraitHeroIndex)),
							   OverlayPose),
					0));
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
			const GameValue HeroFrames3 = HeroSelectLogic::GetHeroFrames(Runtime);
			AnimationClipLogic::DrawFrame(Runtime,
				AnimationClip,
				Context,
				CurrentPosition,
				PortraitFrame,
				AdjustedScreenX,
				IntMath::Add(ScreenY,
					Runtime.At(Runtime.At(Runtime.At(HeroFrames3, Runtime.Field(Self, FieldId::HeroPortraitHeroIndex)),
								   OverlayPose),
						1)),
				0);
			return;
		}
	}

	const GameValue PortraitImage = Runtime.Field(Self, FieldId::HeroPortraitPortraitImage);
	const GameValue WidgetScreenX3 = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue SelectionFrames = HeroSelectLogic::GetSelectionFrames(Runtime);
	const GameValue AdjustedScreenX2 = IntMath::Subtract(WidgetScreenX3,
		Runtime.At(Runtime.At(SelectionFrames, Runtime.Field(Self, FieldId::HeroPortraitHeroIndex)), 0));
	const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue SelectionFrames2 = HeroSelectLogic::GetSelectionFrames(Runtime);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		PortraitImage,
		AdjustedScreenX2,
		IntMath::Subtract(WidgetScreenY2,
			Runtime.At(Runtime.At(SelectionFrames2, Runtime.Field(Self, FieldId::HeroPortraitHeroIndex)), 1)),
		0);
}

void HeroPortraitLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CurrentAngle = Runtime.Field(Self, FieldId::HeroPortraitAngle);

	if (CurrentAngle == Runtime.Field(Self, FieldId::HeroPortraitDestinationAngle))
	{
		const GameValue Slot = HeroSelectLogic::GetSlot(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect));

		if (Slot != Runtime.Field(Self, FieldId::HeroPortraitHeroIndex))
		{
			return;
		}

		WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::HeroPortraitMainAnimation), 1);
		WidgetLogic::SetDrawEnabled(
			Runtime, HeroSelectLogic::GetPortrait(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 1);
		WidgetLogic::SetDrawEnabled(
			Runtime, HeroSelectLogic::GetStats(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 1);
		WidgetLogic::SetDrawEnabled(
			Runtime, HeroSelectLogic::GetName(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 1);
		WidgetLogic::SetDrawEnabled(
			Runtime, HeroSelectLogic::GetLevel(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 1);
		WidgetLogic::SetDrawEnabled(
			Runtime, HeroSelectLogic::GetDescription(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 1);
		Behavior::WidgetSetEnabled(
			Runtime, HeroSelectLogic::GetDescription(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 1);
		Behavior::AnimatedSpriteTick(Runtime, Runtime.Field(Self, FieldId::HeroPortraitOverlayAnimation));
		const GameValue HeroAura = Runtime.New(Kind::HeroAura);
		const GameValue AuraX = GameRandomLogic::NextInRange(
			Runtime, RandomRanges::HeroPortraitOnTickMinimum, RandomRanges::HeroPortraitOnTickMaximum);
		const GameValue AuraY =
			IntMath::Subtract(0, GameRandomLogic::NextBelow(Runtime, RandomRanges::HeroPortraitOnTickExclusiveMax));
		HeroAuraLogic::InitializeHeroAuraState(
			Runtime, HeroAura, AuraX, AuraY, Runtime.Field(Self, FieldId::HeroPortraitHeroIndex));
		Behavior::WidgetGroupAddChild(Runtime, Self, HeroAura);
		return;
	}

	WidgetLogic::SetDrawEnabled(Runtime, Runtime.Field(Self, FieldId::HeroPortraitMainAnimation), 0);
	WidgetLogic::SetDrawEnabled(
		Runtime, HeroSelectLogic::GetPortrait(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 0);
	WidgetLogic::SetDrawEnabled(
		Runtime, HeroSelectLogic::GetStats(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 0);
	WidgetLogic::SetDrawEnabled(
		Runtime, HeroSelectLogic::GetName(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 0);
	WidgetLogic::SetDrawEnabled(
		Runtime, HeroSelectLogic::GetLevel(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 0);
	WidgetLogic::SetDrawEnabled(
		Runtime, HeroSelectLogic::GetDescription(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 0);
	Behavior::WidgetSetEnabled(
		Runtime, HeroSelectLogic::GetDescription(Runtime, Runtime.Field(Self, FieldId::HeroPortraitHeroSelect)), 0);
	const GameValue PreviousAngle = Runtime.Field(Self, FieldId::HeroPortraitAngle);

	if (PreviousAngle > Runtime.Field(Self, FieldId::HeroPortraitDestinationAngle))
	{
		const GameValue ReducedAngle =
			IntMath::Subtract(Runtime.Field(Self, FieldId::HeroPortraitAngle), Timing::HeroPortraitDegreesPerTick);
		Runtime.Field(Self, FieldId::HeroPortraitAngle) =
			GameRandomLogic::Maximum(Runtime, ReducedAngle, Runtime.Field(Self, FieldId::HeroPortraitDestinationAngle));
	}
	else
	{
		const GameValue IncreasedAngle =
			IntMath::Add(Runtime.Field(Self, FieldId::HeroPortraitAngle), Timing::HeroPortraitDegreesPerTick);
		Runtime.Field(Self, FieldId::HeroPortraitAngle) = GameRandomLogic::Minimum(
			Runtime, IncreasedAngle, Runtime.Field(Self, FieldId::HeroPortraitDestinationAngle));
	}

	const GameValue CenterX = Runtime.Field(Self, FieldId::HeroPortraitCenterX);
	const GameValue PortraitX = IntMath::Add(CenterX,
		IntMath::ShiftRight(IntMath::Multiply(LayoutRules::HeroPortraitRadiusX,
								GameRandomLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::HeroPortraitAngle))),
			10));
	const GameValue CenterY = Runtime.Field(Self, FieldId::HeroPortraitCenterY);
	WidgetLogic::MoveTo(Runtime,
		Self,
		PortraitX,
		IntMath::Add(CenterY,
			IntMath::ShiftRight(IntMath::Multiply(LayoutRules::HeroPortraitRadiusY,
									GameRandomLogic::Sine(Runtime, Runtime.Field(Self, FieldId::HeroPortraitAngle))),
				10)));
}

GameValue HeroPortraitLogic::Position(Engine& Runtime, GameValue HeroPortrait)
{
	Frame Scope(Runtime, Kind::HeroPortrait, __FUNCTION__);

	return Runtime.Field(HeroPortrait, FieldId::HeroPortraitAngle);
}

GameValue HeroPortraitLogic::SetDestination(Engine& Runtime, GameValue HeroPortrait, GameValue TargetPosition)
{
	Frame Scope(Runtime, Kind::HeroPortrait, __FUNCTION__);

	Runtime.Field(HeroPortrait, FieldId::HeroPortraitDestinationAngle) = TargetPosition;
	return TargetPosition;
}

void HeroStatusLogic::AddCursorFlash(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	while (true)
	{
		Runtime.Field(Self, FieldId::HeroStatusSelectedAttribute) = Index;

		if (HeroStatsLogic::GetAllocatedAttributeAt(Runtime, SaveGameLogic::CurrentHero(Runtime), Index) >= 99)
		{
			Index = IntMath::Add(Index, 1);
		}
		else
		{
			break;
		}
	}

	const GameValue SelectionBorder = Runtime.Field(Self, FieldId::HeroStatusSelectionBorder);
	const GameValue AdjustedIndex = IntMath::Subtract(
		Behavior::WidgetScreenX(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatusHeroStatLines), Index)),
		LayoutRules::HeroStatusAddCursorFlashScreenXInset);
	WidgetLogic::MoveTo(Runtime,
		SelectionBorder,
		AdjustedIndex,
		IntMath::Subtract(
			Behavior::WidgetScreenY(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatusHeroStatLines), Index)),
			LayoutRules::HeroStatusAddCursorFlashScreenYInset));
	const GameValue ParentGroup =
		WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::HeroStatusSelectionBorder));
	const GameValue CursorFlash = Runtime.New(Kind::CursorFlash);
	CursorFlashLogic::BuildCursorFlash(Runtime, CursorFlash, Runtime.Field(Self, FieldId::HeroStatusSelectionBorder));
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup, CursorFlash);
}

void HeroStatusLogic::BuildHeroStatus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	const GameValue Text = Runtime.Intern(GameText::BackpackCreateLine1);
	PanelLogic::SetHints(Runtime, Self, Text, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool HeroStatusLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) == 1)
	{
		switch (int(EventType))
		{
			case 1:
			{
				const int ButtonCode = int(ButtonMask);

				if (ButtonCode == 1 || ButtonCode == 2048)
				{
					if (Runtime.Field(Self, FieldId::HeroStatusSelectedAttribute) > 0)
					{
						HeroStatusLogic::AddCursorFlash(Runtime,
							Self,
							IntMath::Subtract(Runtime.Field(Self, FieldId::HeroStatusSelectedAttribute), 1));
					}
				}
				else if (ButtonCode == 2 || ButtonCode == 131072)
				{
					const GameValue SelectedAttribute = Runtime.Field(Self, FieldId::HeroStatusSelectedAttribute);

					if (SelectedAttribute <
						IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::HeroStatusHeroStatLines)), 1))
					{
						HeroStatusLogic::AddCursorFlash(
							Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::HeroStatusSelectedAttribute), 1));
					}
				}
				else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
				{
					const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);

					if (HeroStatsLogic::HandleInput(
							Runtime, CurrentHero, Runtime.Field(Self, FieldId::HeroStatusSelectedAttribute), 1) != 0)
					{
						HeroStatsLogic::Recalculate(Runtime, SaveGameLogic::CurrentHero(Runtime));
						const GameValue HeroStatLines = Runtime.Field(Self, FieldId::HeroStatusHeroStatLines);
						const GameValue SelectedAttributeEntry =
							Runtime.At(HeroStatLines, Runtime.Field(Self, FieldId::HeroStatusSelectedAttribute));
						HeroStatLineLogic::SetHeroStats(
							Runtime, SelectedAttributeEntry, SaveGameLogic::CurrentHero(Runtime));
						const GameValue UpgradeStats = Runtime.Field(Self, FieldId::HeroStatusUpgradeStats);
						UpgradeStatsLogic::SetHero(Runtime, UpgradeStats, SaveGameLogic::CurrentHero(Runtime));
						const GameValue HeroLevelBar = Runtime.Field(Self, FieldId::HeroStatusHeroLevelBar);
						HeroLevelBarLogic::SetHero(Runtime, HeroLevelBar, SaveGameLogic::CurrentHero(Runtime));
						const GameValue ParentGroup =
							WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::HeroStatusSelectionBorder));
						const GameValue CursorFlash = Runtime.New(Kind::CursorFlash);
						CursorFlashLogic::BuildCursorFlash(
							Runtime, CursorFlash, Runtime.Field(Self, FieldId::HeroStatusSelectionBorder));
						Behavior::WidgetGroupAddChild(Runtime, ParentGroup, CursorFlash);
					}
				}

				break;
			}
			default:
			{
				break;
			}
		}
	}

	return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void HeroStatusLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::HeroStatusOnAttachPanelBorderOriginX,
		LayoutRules::HeroStatusOnAttachPanelBorderOriginY,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::HeroStatusOnAttachWidthInset),
		LayoutRules::HeroStatusOnAttachPanelBorderPanelHeight);
	Runtime.Field(Self, FieldId::HeroStatusLeftBorder) = PanelBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue RightBorder = Runtime.New(Kind::PanelBorder);
	const GameValue BottomEdge =
		Behavior::WidgetBottomEdge(Runtime, Runtime.Field(Self, FieldId::HeroStatusLeftBorder));
	const GameValue InnerWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::HeroStatusOnAttachWidthInset);
	const GameValue InnerHeight = IntMath::Subtract(
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::HeroStatusOnAttachHeightInsetStep2),
		LayoutRules::HeroStatusOnAttachHeightInset);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		RightBorder,
		LayoutRules::HeroStatusOnAttachPanelBorderOriginX,
		BottomEdge,
		InnerWidth,
		IntMath::Subtract(
			InnerHeight, WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::HeroStatusLeftBorder))));
	Runtime.Field(Self, FieldId::HeroStatusRightBorder) = RightBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, RightBorder);
	const GameValue AttributePanel8 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, AttributePanel8);
	Runtime.Field(Self, FieldId::HeroStatusAttributePanel) = AttributePanel8;
	Behavior::WidgetGroupAddChild(Runtime, Self, AttributePanel8);
	const GameValue DetailPanel3 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, DetailPanel3);
	Runtime.Field(Self, FieldId::HeroStatusDetailPanel) = DetailPanel3;
	Behavior::WidgetGroupAddChild(Runtime, Self, DetailPanel3);
	const GameValue AttributePanel = Runtime.Field(Self, FieldId::HeroStatusAttributePanel);
	const GameValue LocalX = WidgetLogic::LocalX(Runtime, Runtime.Field(Self, FieldId::HeroStatusLeftBorder));
	WidgetLogic::MoveTo(Runtime,
		AttributePanel,
		LocalX,
		WidgetLogic::LocalY(Runtime, Runtime.Field(Self, FieldId::HeroStatusLeftBorder)));
	const GameValue DetailPanel = Runtime.Field(Self, FieldId::HeroStatusDetailPanel);
	const GameValue LocalX2 = WidgetLogic::LocalX(Runtime, Runtime.Field(Self, FieldId::HeroStatusRightBorder));
	const GameValue LocalY = WidgetLogic::LocalY(Runtime, Runtime.Field(Self, FieldId::HeroStatusRightBorder));
	const GameValue Width = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::HeroStatusRightBorder));
	Behavior::WidgetSetBounds(Runtime,
		DetailPanel,
		LocalX2,
		LocalY,
		Width,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::HeroStatusRightBorder)));
	const GameValue AttributePanel2 = Runtime.Field(Self, FieldId::HeroStatusAttributePanel);
	const GameValue Picture = Runtime.New(Kind::Picture);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameResource::HeroPortraitPrefix));
	const GameValue Builder2 =
		Runtime.AppendNumber(Builder, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime)));
	PictureLogic::BindBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(
			Runtime, Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameResource::PngExtension)))));
	Runtime.Field(Self, FieldId::HeroStatusPicture) = Picture;
	Behavior::WidgetGroupAddChild(Runtime, AttributePanel2, Picture);
	const GameValue AttributePanel3 = Runtime.Field(Self, FieldId::HeroStatusAttributePanel);
	const GameValue UpgradeStats = Runtime.New(Kind::UpgradeStats);
	UpgradeStatsLogic::BuildUpgradeStats(Runtime, UpgradeStats, SaveGameLogic::CurrentHero(Runtime));
	Runtime.Field(Self, FieldId::HeroStatusUpgradeStats) = UpgradeStats;
	Behavior::WidgetGroupAddChild(Runtime, AttributePanel3, UpgradeStats);
	const GameValue AttributePanel4 = Runtime.Field(Self, FieldId::HeroStatusAttributePanel);
	const GameValue HeroLevelBar = Runtime.New(Kind::HeroLevelBar);
	HeroLevelBarLogic::BuildHeroLevelBar(Runtime, HeroLevelBar, SaveGameLogic::CurrentHero(Runtime));
	Runtime.Field(Self, FieldId::HeroStatusHeroLevelBar) = HeroLevelBar;
	Behavior::WidgetGroupAddChild(Runtime, AttributePanel4, HeroLevelBar);
	const GameValue AttributePanel5 = Runtime.Field(Self, FieldId::HeroStatusAttributePanel);
	const GameValue HeroRecordPanel = Runtime.New(Kind::HeroRecordPanel);
	HeroRecordPanelLogic::BuildHeroRecordPanel(Runtime, HeroRecordPanel, SaveGameLogic::CurrentHero(Runtime));
	Runtime.Field(Self, FieldId::HeroStatusHeroRecordPanel) = HeroRecordPanel;
	Behavior::WidgetGroupAddChild(Runtime, AttributePanel5, HeroRecordPanel);
	const GameValue DetailPanel2 = Runtime.Field(Self, FieldId::HeroStatusDetailPanel);
	const GameValue HeroStatsText = Runtime.New(Kind::HeroStatsText);
	const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
	const GameValue TextWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::HeroStatusDetailPanel)),
			LayoutRules::HeroStatusOnAttachWidthInsetStep2);
	HeroStatsTextLogic::BuildHeroStatsText(Runtime,
		HeroStatsText,
		CurrentHero,
		TextWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::HeroStatusDetailPanel)),
			LayoutRules::HeroStatusOnAttachHeightInsetStep3));
	Runtime.Field(Self, FieldId::HeroStatusHeroStatsText) = HeroStatsText;
	Behavior::WidgetGroupAddChild(Runtime, DetailPanel2, HeroStatsText);
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::HeroStatusPicture), 36);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::HeroStatusPicture),
		LayoutRules::HeroStatusOnAttachMoveToTargetX,
		LayoutRules::HeroStatusOnAttachMoveToTargetY);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::HeroStatusHeroLevelBar),
		LayoutRules::HeroStatusOnAttachMoveToTargetXStep2,
		LayoutRules::HeroStatusOnAttachMoveToTargetYStep2);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::HeroStatusUpgradeStats),
		LayoutRules::HeroStatusOnAttachMoveToTargetXStep3,
		LayoutRules::HeroStatusOnAttachMoveToTargetYStep3);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::HeroStatusHeroRecordPanel),
		LayoutRules::HeroStatusOnAttachMoveToTargetXStep4,
		LayoutRules::HeroStatusOnAttachMoveToTargetYStep4);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::HeroStatusHeroStatsText),
		LayoutRules::HeroStatusOnAttachMoveToTargetX,
		LayoutRules::HeroStatusOnAttachMoveToTargetYStep5);
	Runtime.Field(Self, FieldId::HeroStatusHeroStatLines) = Runtime.Array(Kind::ArrayOfObject, 4);

	for (GameValue HeroStatLineIndex = 0;
		HeroStatLineIndex < Runtime.Length(Runtime.Field(Self, FieldId::HeroStatusHeroStatLines));
		HeroStatLineIndex = IntMath::Add(HeroStatLineIndex, 1))
	{
		const GameValue AttributePanel6 = Runtime.Field(Self, FieldId::HeroStatusAttributePanel);
		const GameValue HeroStatLines = Runtime.Field(Self, FieldId::HeroStatusHeroStatLines);
		const GameValue HeroStatLine = Runtime.New(Kind::HeroStatLine);
		const GameValue CurrentHero2 = SaveGameLogic::CurrentHero(Runtime);
		const GameValue StatLeft =
			IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::HeroStatusAttributePanel)),
				LayoutRules::HeroStatusOnAttachScreenXInset);
		const GameValue StatTop =
			IntMath::Add(Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::HeroStatusUpgradeStats)),
				LayoutRules::HeroStatusOnAttachScreenYOffset);
		HeroStatLineLogic::BuildHeroStatLine(Runtime,
			HeroStatLine,
			CurrentHero2,
			HeroStatLineIndex,
			StatLeft,
			IntMath::Add(StatTop, IntMath::Multiply(HeroStatLineIndex, LayoutRules::HeroStatusOnAttachSlotSpacing)));
		Runtime.At(HeroStatLines, HeroStatLineIndex) = HeroStatLine;
		Behavior::WidgetGroupAddChild(Runtime, AttributePanel6, HeroStatLine);
	}

	const GameValue SelectionBorder = Runtime.New(Kind::SelectionBorder);
	const GameValue SelectionLeft = IntMath::Subtract(
		Behavior::WidgetScreenX(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatusHeroStatLines), 0)),
		LayoutRules::HeroStatusOnAttachScreenXInsetStep2);
	SelectionBorderLogic::BuildSelectionBorder(Runtime,
		SelectionBorder,
		SelectionLeft,
		IntMath::Subtract(
			Behavior::WidgetScreenY(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatusHeroStatLines), 0)),
			LayoutRules::HeroStatusOnAttachScreenYInset),
		17,
		17);
	Runtime.Field(Self, FieldId::HeroStatusSelectionBorder) = SelectionBorder;
	const GameValue AttributePanel7 = Runtime.Field(Self, FieldId::HeroStatusAttributePanel);
	Behavior::WidgetGroupAddChild(Runtime, AttributePanel7, Runtime.Field(Self, FieldId::HeroStatusSelectionBorder));
}

void ItemDetailsLogic::BuildItemDetails(Engine& Runtime, GameValue Self, GameValue Equipment)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::ItemDetailsEquipment) = Equipment;
}

void ItemDetailsLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue InnerWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::ItemDetailsOnAttachWidthInset);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::ItemDetailsOnAttachPanelBorderOriginX,
		LayoutRules::ItemDetailsOnAttachPanelBorderOriginY,
		InnerWidth,
		IntMath::Subtract(
			IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::ItemDetailsOnAttachHeightInsetStep2),
			LayoutRules::ItemDetailsOnAttachHeightInset));
	Runtime.Field(Self, FieldId::ItemDetailsPanelBorder) = PanelBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue ItemSummary = Runtime.New(Kind::ItemSummary);
	const GameValue Equipment = Runtime.Field(Self, FieldId::ItemDetailsEquipment);
	const GameValue SummaryWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::ItemDetailsPanelBorder)),
			LayoutRules::ItemDetailsOnAttachWidthInsetStep2);
	ItemSummaryLogic::BuildItemSummary(Runtime,
		ItemSummary,
		Equipment,
		30,
		74,
		SummaryWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::ItemDetailsPanelBorder)),
			LayoutRules::ItemDetailsOnAttachHeightInsetStep3));
	Behavior::WidgetGroupAddChild(Runtime, Self, ItemSummary);
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

void NotificationLogic::BuildNotification(Engine& Runtime, GameValue Self, GameValue StringList)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::NotificationMessages) = StringList;
	Runtime.Field(Self, FieldId::NotificationRemainingTicks) = Timing::NotificationDurationTicks;
	const GameValue AdjustedStringList = IntMath::Add(4, IntMath::Multiply(Runtime.Length(StringList), 22));
	const GameValue ScaledAdjustedStringList = IntMath::ShiftRight(
		IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)), AdjustedStringList),
		1);
	Behavior::WidgetSetBounds(Runtime,
		Self,
		LayoutRules::NotificationBuildSetBoundsLeft,
		ScaledAdjustedStringList,
		IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime)),
			LayoutRules::NotificationBuildWidthInset),
		AdjustedStringList);
}

void NotificationLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, ScreenX, ScreenY, Width, WidgetLogic::Height(Runtime, Self));
	DrawingContextLogic::SetColor(Runtime, Context, Palette::Parchment);

	for (GameValue TextIndex = 0; TextIndex < Runtime.Length(Runtime.Field(Self, FieldId::NotificationMessages));
		TextIndex = IntMath::Add(TextIndex, 1))
	{
		const GameValue Message = Runtime.At(Runtime.Field(Self, FieldId::NotificationMessages), TextIndex);
		const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue AdjustedScreenX =
			IntMath::Add(WidgetScreenX2, IntMath::ShiftRight(WidgetLogic::Width(Runtime, Self), 1));
		const GameValue MessageTop =
			IntMath::Add(Behavior::WidgetScreenY(Runtime, Self), LayoutRules::NotificationDrawScreenYOffset);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Message,
			AdjustedScreenX,
			IntMath::Add(
				IntMath::Add(MessageTop, IntMath::Multiply(TextIndex, LayoutRules::NotificationDrawSlotSpacing)),
				LayoutRules::NotificationDrawSlotOffset),
			3);
	}
}

bool NotificationLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EventType != 1)
	{
		return false;
	}

	if (ButtonMask == 0)
	{
		return false;
	}

	Runtime.Field(Self, FieldId::NotificationRemainingTicks) = 0;
	return false;
}

void NotificationLogic::ShowMessage(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Rows = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(Rows, 0) = Text;
	NotificationLogic::BuildNotification(Runtime, Self, Rows);
}

void NotificationLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::NotificationRemainingTicks) > 0)
	{
		Runtime.Field(Self, FieldId::NotificationRemainingTicks) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::NotificationRemainingTicks), 1);
		return;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void PanelLogic::Activate(Engine& Runtime, GameValue Self, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Phase = Runtime.Field(Self, FieldId::PanelPhase) != 1;
	Runtime.Field(Self, FieldId::PanelPhase) = 1;

	if (Phase == 0)
	{
		return;
	}

	Behavior::PanelOnActivate(Runtime, Self);
}

void PanelLogic::BuildPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::PanelPhase) = 0;
}

void PanelLogic::DrawChildren(Engine& Runtime, GameValue Panel, GameValue Context)
{
	Frame Scope(Runtime, Panel, __FUNCTION__);
	WidgetGroupLogic::DrawChildren(Runtime, Panel, Context);
	const GameValue ConfirmLabel = Runtime.Field(Panel, FieldId::PanelConfirmHint);
	const GameValue BackLabel = Runtime.Field(Panel, FieldId::PanelBackHint);

	if (!ConfirmLabel && !BackLabel)
	{
		return;
	}

	const GameValue LeftEdge = Behavior::WidgetScreenX(Runtime, Panel);
	const GameValue Width = WidgetLogic::Width(Runtime, Panel);
	const GameValue RightEdge = LeftEdge + Width;
	const GameValue Baseline = Behavior::WidgetScreenY(Runtime, Panel) + WidgetLogic::Height(Runtime, Panel);
	const GameValue ButtonArt = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsCommand);

	for (int Side = 0; Side < 2; ++Side)
	{
		const bool Accept = Side == 0;
		const GameValue Label = Accept ? ConfirmLabel : BackLabel;

		if (!Label)
		{
			continue;
		}

		const GameValue Edge = Accept ? LeftEdge : RightEdge;
		const GameValue Inward = Accept ? 1 : -1;
		DrawingContextLogic::DrawImage(Runtime, Context, ButtonArt, Edge, Baseline, Accept ? 36 : 40);
		DrawingContextLogic::SetColor(Runtime, Context, Palette::Sand);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Label,
			Edge + Inward * LayoutRules::PanelHintInset,
			Baseline - LayoutRules::PanelHintBaselineOffset,
			3);

		if (Width >= LayoutRules::PanelKeyMinimumWidth)
		{
			const GameValue Binding = Runtime.Intern(Accept ? GameText::ConfirmKey : GameText::ReturnKey);
			DrawingContextLogic::DrawStyledText(Runtime,
				Context,
				Binding,
				Edge + Inward * LayoutRules::PanelKeyInset,
				Baseline - LayoutRules::PanelHintBaselineOffset,
				Accept ? 6 : 10,
				0,
				Palette::PanelKeyText);
		}
	}
}

void PanelLogic::OnActivate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void PanelLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void PanelLogic::OnSelection(Engine& Runtime, GameValue Self, GameValue IncomingChoiceList, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue PanelLogic::Phase(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelPhase);
}

void PanelLogic::SetHints(Engine& Runtime, GameValue Self, GameValue Hints, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PanelConfirmHint) = Hints;
	Runtime.Field(Self, FieldId::PanelBackHint) = Text;
}

void PanelLogic::SetPhase(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PanelPhase) = 2;
}

void PanelBorderLogic::BuildPanelBorder(
	Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY, GameValue PanelWidth, GameValue PanelHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Behavior::WidgetSetBounds(Runtime, Self, OriginX, OriginY, PanelWidth, PanelHeight);
}

void PanelBorderLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	PanelBorderLogic::DrawContent(Runtime, Context, ScreenX, ScreenY, Width, WidgetLogic::Height(Runtime, Self));
}

void PanelBorderLogic::DrawContent(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue PanelWidth, GameValue PanelHeight)
{
	Frame Scope(Runtime, Kind::PanelBorder, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, Palette::DarkBrown);
	const GameValue AdjustedX = IntMath::Add(X, LayoutRules::PanelBorderDrawContentXOffset);
	const GameValue AdjustedY = IntMath::Add(Y, LayoutRules::PanelBorderDrawContentYOffset);
	const GameValue OuterWidth = IntMath::Subtract(PanelWidth, LayoutRules::PanelBorderDrawContentWidthInset);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		AdjustedX,
		AdjustedY,
		OuterWidth,
		IntMath::Subtract(PanelHeight, LayoutRules::PanelBorderDrawContentHeightInset));

	for (GameValue Index = 0;
		Index < Runtime.Length(Runtime.Static(Kind::PanelBorder, Shared::PanelBorderBorderColors));
		Index = IntMath::Add(Index, 1))
	{
		DrawingContextLogic::SetColor(
			Runtime, Context, Runtime.At(Runtime.Static(Kind::PanelBorder, Shared::PanelBorderBorderColors), Index));
		const GameValue AdjustedX2 = IntMath::Add(X, Index);
		const GameValue AdjustedY2 = IntMath::Add(Y, Index);
		const GameValue OutlineWidth =
			IntMath::Subtract(IntMath::Subtract(PanelWidth, IntMath::ShiftLeft(Index, 1)), 1);
		DrawingContextLogic::DrawRectangle(Runtime,
			Context,
			AdjustedX2,
			AdjustedY2,
			OutlineWidth,
			IntMath::Subtract(IntMath::Subtract(PanelHeight, IntMath::ShiftLeft(Index, 1)), 1));
	}
}

void PanelBorderLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::PanelBorder, __FUNCTION__);

	const GameValue BorderColors = Runtime.Array(Kind::ArrayOfInt, 7);
	Runtime.WriteRow(BorderColors, 0, GameTables::PanelBorderBorderColors);
	Runtime.Static(Kind::PanelBorder, Shared::PanelBorderBorderColors) = BorderColors;
}

void SelectionBorderLogic::BuildSelectionBorder(Engine& Runtime,
	GameValue Self,
	GameValue OriginX,
	GameValue OriginY,
	GameValue BorderWidth,
	GameValue BorderHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Behavior::WidgetSetBounds(Runtime, Self, OriginX, OriginY, BorderWidth, BorderHeight);
}

void SelectionBorderLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue Cursor = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsCursor);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Cursor,
		0,
		0,
		LayoutRules::SelectionBorderDrawDrawRegionWidth,
		LayoutRules::SelectionBorderDrawDrawRegionHeight,
		0,
		ScreenX,
		Behavior::WidgetScreenY(Runtime, Self),
		0);
	const GameValue Cursor2 = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsCursor);
	const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Add(WidgetScreenX2, WidgetLogic::Width(Runtime, Self));
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Cursor2,
		8,
		0,
		LayoutRules::SelectionBorderDrawDrawRegionWidth,
		LayoutRules::SelectionBorderDrawDrawRegionHeight,
		0,
		AdjustedScreenX,
		Behavior::WidgetScreenY(Runtime, Self),
		24);
	const GameValue Cursor3 = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsCursor);
	const GameValue WidgetScreenX3 = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Cursor3,
		0,
		8,
		LayoutRules::SelectionBorderDrawDrawRegionWidth,
		LayoutRules::SelectionBorderDrawDrawRegionHeight,
		0,
		WidgetScreenX3,
		IntMath::Add(ScreenY, WidgetLogic::Height(Runtime, Self)),
		36);
	const GameValue Cursor4 = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsCursor);
	const GameValue WidgetScreenX4 = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX2 = IntMath::Add(WidgetScreenX4, WidgetLogic::Width(Runtime, Self));
	const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Cursor4,
		8,
		8,
		LayoutRules::SelectionBorderDrawDrawRegionWidth,
		LayoutRules::SelectionBorderDrawDrawRegionHeight,
		0,
		AdjustedScreenX2,
		IntMath::Add(WidgetScreenY2, WidgetLogic::Height(Runtime, Self)),
		40);
}

void SkillsPanelLogic::AddCursorFlash(Engine& Runtime, GameValue Self, GameValue SkillIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) = SkillIndex;
	const GameValue SelectionBorder = Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder);
	const GameValue SkillLabels = Runtime.Field(Self, FieldId::SkillsPanelSkillLabels);
	const GameValue AdjustedCurrentSkill =
		IntMath::Subtract(Behavior::WidgetScreenX(
							  Runtime, Runtime.At(SkillLabels, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill))),
			LayoutRules::SkillsPanelAddCursorFlashScreenXInset);
	const GameValue SkillLabels2 = Runtime.Field(Self, FieldId::SkillsPanelSkillLabels);
	WidgetLogic::MoveTo(Runtime,
		SelectionBorder,
		AdjustedCurrentSkill,
		IntMath::Subtract(Behavior::WidgetScreenY(
							  Runtime, Runtime.At(SkillLabels2, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill))),
			LayoutRules::SkillsPanelAddCursorFlashScreenYInset));
	const GameValue ParentGroup =
		WidgetLogic::ParentGroup(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
	const GameValue CursorFlash = Runtime.New(Kind::CursorFlash);
	CursorFlashLogic::BuildCursorFlash(Runtime, CursorFlash, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
	Behavior::WidgetGroupAddChild(Runtime, ParentGroup, CursorFlash);
	const GameValue SkillLevelLabel = Runtime.Field(Self, FieldId::SkillsPanelSkillLevelLabel);
	Behavior::SkillLabelSetSkill(Runtime, SkillLevelLabel, SaveGameLogic::ReadSlotSkill(Runtime, SkillIndex));
}

void SkillsPanelLogic::BuildSkillsPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	const GameValue Text = Runtime.Intern(GameText::BackpackCreateLine1);
	PanelLogic::SetHints(Runtime, Self, Text, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

bool SkillsPanelLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) == 1)
	{
		switch (int(EventType))
		{
			case 1:
			{
				const int ButtonCode = int(ButtonMask);

				if (ButtonCode == 1 || ButtonCode == 2048)
				{
					if (Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) == 9)
					{
						SkillsPanelLogic::AddCursorFlash(Runtime, Self, 5);
					}
					else
					{
						if (Runtime.Remainder(Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill), 3) <= 0)
						{
							return false;
						}

						SkillsPanelLogic::AddCursorFlash(
							Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill), 1));
					}

					return false;
				}
				else if (ButtonCode == 2 || ButtonCode == 131072)
				{
					if (Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) == 9)
					{
						return false;
					}
					else
					{
						if (Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) != 2 &&
							Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) != 5 &&
							Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) != 8)
						{
							if (Runtime.Remainder(Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill), 3) >= 2)
							{
								return false;
							}
							else
							{
								SkillsPanelLogic::AddCursorFlash(Runtime,
									Self,
									IntMath::Add(Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill), 1));
								return false;
							}
						}
						else
						{
							SkillsPanelLogic::AddCursorFlash(Runtime, Self, 9);
							return false;
						}
					}
				}
				else if (ButtonCode == 4 || ButtonCode == 8192)
				{
					if (Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) != 9)
					{
						if (Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) < 3)
						{
							return false;
						}

						SkillsPanelLogic::AddCursorFlash(
							Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill), 3));
					}
					else
					{
						SkillsPanelLogic::AddCursorFlash(Runtime, Self, 2);
					}

					return false;
				}
				else if (ButtonCode == 8 || ButtonCode == 32768)
				{
					if (Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) != 9)
					{
						if (Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill) >= 6)
						{
							return false;
						}

						SkillsPanelLogic::AddCursorFlash(
							Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill), 3));
					}
					else
					{
						SkillsPanelLogic::AddCursorFlash(Runtime, Self, 8);
					}

					return false;
				}
				else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
				{
					if (HeroSkillLogic::GetLevel(Runtime,
							SaveGameLogic::ReadSlotSkill(
								Runtime, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill))) <= 0)
					{
						const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
						const GameValue SkillActions = Runtime.New(Kind::SkillActions);
						const GameValue CurrentSkillDescription =
							Runtime.At(Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillDescriptions), 0);
						const GameValue ScreenX =
							Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
						const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
							Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)));
						const GameValue ScreenY =
							Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
						const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
							Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)));
						SkillActionsLogic::BuildSkillActions(Runtime,
							SkillActions,
							Self,
							CurrentSkillDescription,
							AdjustedScreenX,
							AdjustedScreenY,
							SaveGameLogic::ReadSlotSkill(
								Runtime, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill)));
						Behavior::WidgetGroupAddChild(Runtime, ParentScene, SkillActions);
					}
					else
					{
						const GameValue SkillLabels = Runtime.Field(Self, FieldId::SkillsPanelSkillLabels);

						if (HeroSkillLogic::HasShortcutFlag(Runtime,
								SkillLabelLogic::GetSkill(Runtime,
									Runtime.At(SkillLabels, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill)))) !=
							0)
						{
							const GameValue SkillLabels2 = Runtime.Field(Self, FieldId::SkillsPanelSkillLabels);

							if (SaveGameLogic::FindSkillShortcut(Runtime,
									SkillLabelLogic::GetSkill(Runtime,
										Runtime.At(SkillLabels2,
											Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill)))) == -1)
							{
								const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
								const GameValue SkillActions = Runtime.New(Kind::SkillActions);
								const GameValue CurrentSkillDescription = Runtime.At(
									Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillDescriptions), 2);
								const GameValue ScreenX = Behavior::WidgetScreenX(
									Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
								const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
									Behavior::WidgetScreenX(
										Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)));
								const GameValue ScreenY = Behavior::WidgetScreenY(
									Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
								const GameValue AdjustedScreenY = IntMath::Add(ScreenY,
									Behavior::WidgetScreenY(
										Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)));
								SkillActionsLogic::BuildSkillActions(Runtime,
									SkillActions,
									Self,
									CurrentSkillDescription,
									AdjustedScreenX,
									AdjustedScreenY,
									SaveGameLogic::ReadSlotSkill(
										Runtime, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill)));
								Behavior::WidgetGroupAddChild(Runtime, ParentScene, SkillActions);
								return false;
							}

							const GameValue WidgetParentScene3 = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue SkillActions2 = Runtime.New(Kind::SkillActions);
							const GameValue SkillDescription =
								Runtime.At(Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillDescriptions), 3);
							const GameValue WidgetScreenX2 = Behavior::WidgetScreenX(
								Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
							const GameValue AdjustedScreenX2 = IntMath::Add(WidgetScreenX2,
								Behavior::WidgetScreenX(
									Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)));
							const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(
								Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
							const GameValue AdjustedScreenY2 = IntMath::Add(WidgetScreenY2,
								Behavior::WidgetScreenY(
									Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)));
							SkillActionsLogic::BuildSkillActions(Runtime,
								SkillActions2,
								Self,
								SkillDescription,
								AdjustedScreenX2,
								AdjustedScreenY2,
								SaveGameLogic::ReadSlotSkill(
									Runtime, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill)));
							Behavior::WidgetGroupAddChild(Runtime, WidgetParentScene3, SkillActions2);
							return false;
						}

						const GameValue WidgetParentScene4 = Behavior::WidgetParentScene(Runtime, Self);
						const GameValue SkillActions3 = Runtime.New(Kind::SkillActions);
						const GameValue SkillDescription2 =
							Runtime.At(Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillDescriptions), 1);
						const GameValue WidgetScreenX3 =
							Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
						const GameValue AdjustedScreenX3 = IntMath::Add(WidgetScreenX3,
							Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)));
						const GameValue WidgetScreenY3 =
							Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder));
						const GameValue AdjustedScreenY3 = IntMath::Add(WidgetScreenY3,
							Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)));
						SkillActionsLogic::BuildSkillActions(Runtime,
							SkillActions3,
							Self,
							SkillDescription2,
							AdjustedScreenX3,
							AdjustedScreenY3,
							SaveGameLogic::ReadSlotSkill(
								Runtime, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill)));
						Behavior::WidgetGroupAddChild(Runtime, WidgetParentScene4, SkillActions3);
					}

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

	return SlidingPanelLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void SkillsPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SkillsPanel, __FUNCTION__);

	const GameValue SkillDescriptions = Runtime.Array(Kind::ArrayOfObject, 4);
	const GameValue SkillDescriptionsRow0 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(SkillDescriptionsRow0,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine2),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(SkillDescriptions, 0) = SkillDescriptionsRow0;
	const GameValue SkillDescriptionsRow1 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(SkillDescriptionsRow1,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine3),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(SkillDescriptions, 1) = SkillDescriptionsRow1;
	const GameValue SkillDescriptionsRow2 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(SkillDescriptionsRow2,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine6),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine3),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(SkillDescriptions, 2) = SkillDescriptionsRow2;
	const GameValue SkillDescriptionsRow3 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(SkillDescriptionsRow3,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine7),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine3),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.At(SkillDescriptions, 3) = SkillDescriptionsRow3;
	Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillDescriptions) = SkillDescriptions;
	const GameValue SkillCoordinates = Runtime.Array(Kind::ArrayOfObject, 10);
	Runtime.FillRows(SkillCoordinates, 0, Kind::ArrayOfInt, GameTables::SkillsPanelSkillCoordinates);
	Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillCoordinates) = SkillCoordinates;
	Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillOrder) =
		Runtime.CopyRow(Kind::ArrayOfInt, GameTables::SkillsPanelSkillOrder);
}

void SkillsPanelLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::SkillsPanelOnAttachPanelBorderOriginX,
		LayoutRules::SkillsPanelOnAttachPanelBorderOriginY,
		LayoutRules::SkillsPanelOnAttachPanelBorderPanelWidth,
		LayoutRules::SkillsPanelOnAttachPanelBorderPanelHeight);
	Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder) = PanelBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue DescriptionBorder = Runtime.New(Kind::PanelBorder);
	const GameValue RightEdge =
		Behavior::WidgetRightEdge(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder));
	const GameValue LocalY = WidgetLogic::LocalY(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder));
	const GameValue ContentWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::SkillsPanelOnAttachWidthInset);
	const GameValue DescriptionWidth = IntMath::Subtract(
		ContentWidth, WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder)));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		DescriptionBorder,
		RightEdge,
		LocalY,
		DescriptionWidth,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder)));
	Runtime.Field(Self, FieldId::SkillsPanelDescriptionBorder) = DescriptionBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, DescriptionBorder);
	const GameValue SkillBorder = Runtime.New(Kind::PanelBorder);
	const GameValue BottomEdge =
		Behavior::WidgetBottomEdge(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder));
	const GameValue SkillsWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::SkillsPanelOnAttachWidthInset);
	const GameValue SkillsHeight = IntMath::Subtract(
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::SkillsPanelOnAttachHeightInsetStep2),
		LayoutRules::SkillsPanelOnAttachHeightInset);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		SkillBorder,
		LayoutRules::SkillsPanelOnAttachPanelBorderOriginX,
		BottomEdge,
		SkillsWidth,
		IntMath::Subtract(
			SkillsHeight, WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder))));
	Runtime.Field(Self, FieldId::SkillsPanelSkillBorder) = SkillBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, SkillBorder);
	const GameValue SelectionPanel4 = Runtime.New(Kind::WidgetGroup);
	const GameValue ScreenX =
		Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder));
	const GameValue ScreenY =
		Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder));
	const GameValue Width = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder));
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		SelectionPanel4,
		ScreenX,
		ScreenY,
		Width,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::SkillsPanelBackgroundBorder)));
	Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel) = SelectionPanel4;
	Behavior::WidgetGroupAddChild(Runtime, Self, SelectionPanel4);
	const GameValue DetailPanel4 = Runtime.New(Kind::WidgetGroup);
	const GameValue WidgetScreenX2 =
		Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::SkillsPanelDescriptionBorder));
	const GameValue WidgetScreenY2 =
		Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::SkillsPanelDescriptionBorder));
	const GameValue Width2 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::SkillsPanelDescriptionBorder));
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		DetailPanel4,
		WidgetScreenX2,
		WidgetScreenY2,
		Width2,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::SkillsPanelDescriptionBorder)));
	Runtime.Field(Self, FieldId::SkillsPanelDetailPanel) = DetailPanel4;
	Behavior::WidgetGroupAddChild(Runtime, Self, DetailPanel4);
	const GameValue SkillLevelLabel = Runtime.New(Kind::SkillLevelLabel);
	SkillLevelLabelLogic::BuildSkillLevelLabel(Runtime, SkillLevelLabel, SaveGameLogic::ReadSlotSkill(Runtime, 0));
	Runtime.Field(Self, FieldId::SkillsPanelSkillLevelLabel) = SkillLevelLabel;
	Behavior::WidgetGroupAddChild(Runtime, Self, SkillLevelLabel);
	const GameValue SkillLevelLabel2 = Runtime.Field(Self, FieldId::SkillsPanelSkillLevelLabel);
	const GameValue LevelLabelX =
		IntMath::Add(Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSkillBorder)),
			LayoutRules::SkillsPanelOnAttachScreenXOffset);
	WidgetLogic::MoveTo(Runtime,
		SkillLevelLabel2,
		LevelLabelX,
		IntMath::Add(Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSkillBorder)),
			LayoutRules::SkillsPanelOnAttachScreenYOffset));
	Runtime.Field(Self, FieldId::SkillsPanelSkillLabels) = Runtime.Array(Kind::ArrayOfObject, 10);

	for (GameValue SkillLabelIndex = 0;
		SkillLabelIndex < Runtime.Length(Runtime.Field(Self, FieldId::SkillsPanelSkillLabels));
		SkillLabelIndex = IntMath::Add(SkillLabelIndex, 1))
	{
		const GameValue SelectionPanel = Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel);
		const GameValue SkillLabels = Runtime.Field(Self, FieldId::SkillsPanelSkillLabels);
		const GameValue SkillLabel = Runtime.New(Kind::SkillLabel);
		SkillLabelLogic::BuildSkillLabel(Runtime, SkillLabel, SaveGameLogic::ReadSlotSkill(Runtime, SkillLabelIndex));
		Runtime.At(SkillLabels, SkillLabelIndex) = SkillLabel;
		Behavior::WidgetGroupAddChild(Runtime, SelectionPanel, SkillLabel);
		const GameValue SkillLabel2 = Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelSkillLabels), SkillLabelIndex);
		const GameValue SkillLabelX = IntMath::Subtract(
			Runtime.At(
				Runtime.At(Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillCoordinates), SkillLabelIndex), 0),
			10);
		WidgetLogic::MoveTo(Runtime,
			SkillLabel2,
			SkillLabelX,
			IntMath::Subtract(
				Runtime.At(
					Runtime.At(Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillCoordinates), SkillLabelIndex),
					1),
				10));
	}

	const GameValue SelectionPanel2 = Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel);
	const GameValue SkillGauge = Runtime.New(Kind::SkillGauge);
	SkillGaugeLogic::BuildSkillGauge(Runtime, SkillGauge, SaveGameLogic::CurrentHero(Runtime));
	Runtime.Field(Self, FieldId::SkillsPanelSkillGauge) = SkillGauge;
	Behavior::WidgetGroupAddChild(Runtime, SelectionPanel2, SkillGauge);
	const GameValue SkillGauge2 = Runtime.Field(Self, FieldId::SkillsPanelSkillGauge);
	WidgetLogic::MoveTo(Runtime,
		SkillGauge2,
		LayoutRules::SkillsPanelOnAttachMoveToTargetX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel)),
			LayoutRules::SkillsPanelOnAttachHeightInsetStep3));
	Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels) = Runtime.Array(Kind::ArrayOfObject, 4);

	for (GameValue CurrentSkillLabelIndex = 0;
		CurrentSkillLabelIndex < Runtime.Length(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels));
		CurrentSkillLabelIndex = IntMath::Add(CurrentSkillLabelIndex, 1))
	{
		const GameValue ChoiceLabels = Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels);
		const GameValue SkillLabel = Runtime.New(Kind::SkillLabel);
		SkillLabelLogic::BuildSkillLabel(
			Runtime, SkillLabel, SaveGameLogic::ReadSkill(Runtime, CurrentSkillLabelIndex));
		Runtime.At(ChoiceLabels, CurrentSkillLabelIndex) = SkillLabel;
		const GameValue ChoiceLabel =
			Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels), CurrentSkillLabelIndex);
		WidgetLogic::MoveTo(Runtime,
			ChoiceLabel,
			LayoutRules::SkillsPanelOnAttachMoveToTargetXStep2,
			IntMath::Subtract(
				Runtime.At(Runtime.Static(Kind::SkillsPanel, Shared::SkillsPanelSkillOrder), CurrentSkillLabelIndex),
				10));
		const GameValue DetailPanel = Runtime.Field(Self, FieldId::SkillsPanelDetailPanel);
		Behavior::WidgetGroupAddChild(Runtime,
			DetailPanel,
			Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels), CurrentSkillLabelIndex));
	}

	const GameValue DetailPanel2 = Runtime.Field(Self, FieldId::SkillsPanelDetailPanel);
	const GameValue AttributeWidget = Runtime.New(Kind::AttributeWidget);
	AttributeWidgetLogic::BuildAttributeWidget(Runtime,
		AttributeWidget,
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::SkillsPanelDetailPanel)), 1));
	Behavior::WidgetGroupAddChild(Runtime, DetailPanel2, AttributeWidget);
	const GameValue DetailPanel3 = Runtime.Field(Self, FieldId::SkillsPanelDetailPanel);
	const GameValue StatWidget = Runtime.New(Kind::StatWidget);
	StatWidgetLogic::BuildStatWidget(Runtime, StatWidget);
	Behavior::WidgetGroupAddChild(Runtime, DetailPanel3, StatWidget);
	const GameValue SelectionPanel3 = Runtime.Field(Self, FieldId::SkillsPanelSelectionPanel);
	const GameValue SelectionBorder = Runtime.New(Kind::SelectionBorder);
	const GameValue SkillLabels2 = Runtime.Field(Self, FieldId::SkillsPanelSkillLabels);
	const GameValue AdjustedCurrentSkill =
		IntMath::Subtract(Behavior::WidgetScreenX(
							  Runtime, Runtime.At(SkillLabels2, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill))),
			LayoutRules::SkillsPanelOnAttachScreenXInset);
	const GameValue SkillLabels3 = Runtime.Field(Self, FieldId::SkillsPanelSkillLabels);
	SelectionBorderLogic::BuildSelectionBorder(Runtime,
		SelectionBorder,
		AdjustedCurrentSkill,
		IntMath::Subtract(Behavior::WidgetScreenY(
							  Runtime, Runtime.At(SkillLabels3, Runtime.Field(Self, FieldId::SkillsPanelCurrentSkill))),
			LayoutRules::SkillsPanelOnAttachScreenYInset),
		24,
		24);
	Runtime.Field(Self, FieldId::SkillsPanelSelectionBorder) = SelectionBorder;
	Behavior::WidgetGroupAddChild(Runtime, SelectionPanel3, SelectionBorder);
}

void SkillsPanelLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue Choice)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.TextEquals(Choice, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine8)) != 0)
	{
		const GameValue SkillLabelEntry = Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels), 0);
		Behavior::SkillLabelSetSkill(Runtime, SkillLabelEntry, SaveGameLogic::ReadSkill(Runtime, 0));
		return;
	}

	if (Runtime.TextEquals(Choice, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine9)) != 0)
	{
		const GameValue SkillLabelEntry = Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels), 1);
		Behavior::SkillLabelSetSkill(Runtime, SkillLabelEntry, SaveGameLogic::ReadSkill(Runtime, 1));
		return;
	}

	if (Runtime.TextEquals(Choice, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine10)) != 0)
	{
		const GameValue SkillLabelEntry = Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels), 2);
		Behavior::SkillLabelSetSkill(Runtime, SkillLabelEntry, SaveGameLogic::ReadSkill(Runtime, 2));
		return;
	}

	if (Runtime.TextEquals(Choice, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine11)) != 0)
	{
		const GameValue SkillLabelEntry = Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels), 3);
		Behavior::SkillLabelSetSkill(Runtime, SkillLabelEntry, SaveGameLogic::ReadSkill(Runtime, 3));
		return;
	}

	if (Runtime.TextEquals(Choice, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine7)) != 0)
	{
		for (GameValue SkillLabelIndex = 0;
			SkillLabelIndex < Runtime.Length(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels));
			SkillLabelIndex = IntMath::Add(SkillLabelIndex, 1))
		{
			const GameValue SkillLabelEntry =
				Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels), SkillLabelIndex);
			Behavior::SkillLabelSetSkill(Runtime, SkillLabelEntry, SaveGameLogic::ReadSkill(Runtime, SkillLabelIndex));
		}

		return;
	}

	if (Runtime.TextEquals(Choice, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine2)) == 0 &&
		Runtime.TextEquals(Choice, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine3)) == 0)
	{
		return;
	}

	const GameValue SkillGauge = Runtime.Field(Self, FieldId::SkillsPanelSkillGauge);
	SkillGaugeLogic::SetHero(Runtime, SkillGauge, SaveGameLogic::CurrentHero(Runtime));

	for (GameValue SkillLabelIndex2 = 0;
		SkillLabelIndex2 < Runtime.Length(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels));
		SkillLabelIndex2 = IntMath::Add(SkillLabelIndex2, 1))
	{
		const GameValue SkillLabelEntry =
			Runtime.At(Runtime.Field(Self, FieldId::SkillsPanelChoiceLabels), SkillLabelIndex2);
		Behavior::SkillLabelSetSkill(Runtime, SkillLabelEntry, SaveGameLogic::ReadSkill(Runtime, SkillLabelIndex2));
	}
}

void SlidingPanelLogic::BuildSlidingPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	const GameValue HiddenY =
		IntMath::Subtract(0, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, HiddenY, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	const GameValue PanelIcons = Runtime.New(Kind::PanelIcons);
	PanelIconsLogic::BuildPanelIcons(Runtime, PanelIcons, WidgetLogic::Width(Runtime, Self));
	Runtime.Field(Self, FieldId::SlidingPanelLeftIcons) = PanelIcons;
	const GameValue RightIcons = Runtime.New(Kind::PanelIcons);
	PanelIconsLogic::BuildPanelIcons(Runtime, RightIcons, WidgetLogic::Width(Runtime, Self));
	Runtime.Field(Self, FieldId::SlidingPanelRightIcons) = RightIcons;
}

void SlidingPanelLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Top = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsTop);
	DrawingContextLogic::DrawImage(
		Runtime, Context, Top, IntMath::Add(ScreenX, LayoutRules::SlidingPanelDrawContentScreenXOffset), ScreenY, 0);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsTexture),
		ScreenX,
		ScreenY,
		20);
	const GameValue Texture = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsTexture);
	DrawingContextLogic::DrawTransformedImage(
		Runtime, Context, Texture, ScreenX, IntMath::Add(ScreenY, WidgetLogic::Height(Runtime, Self)), 36, 1);
	const GameValue Texture2 = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsTexture);
	DrawingContextLogic::DrawTransformedImage(
		Runtime, Context, Texture2, IntMath::Add(ScreenX, WidgetLogic::Width(Runtime, Self)), ScreenY, 24, 2);
	const GameValue Texture3 = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsTexture);
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, WidgetLogic::Width(Runtime, Self));
	DrawingContextLogic::DrawTransformedImage(
		Runtime, Context, Texture3, AdjustedScreenX, IntMath::Add(ScreenY, WidgetLogic::Height(Runtime, Self)), 40, 3);
	const GameValue LeftIcons = Runtime.Field(Self, FieldId::SlidingPanelLeftIcons);
	PanelIconsLogic::DrawContent(
		Runtime, LeftIcons, Context, ScreenX, IntMath::Add(ScreenY, LayoutRules::SlidingPanelDrawContentScreenYOffset));
	const GameValue RightIcons = Runtime.Field(Self, FieldId::SlidingPanelRightIcons);
	PanelIconsLogic::DrawContent(Runtime,
		RightIcons,
		Context,
		ScreenX,
		IntMath::Subtract(IntMath::Add(ScreenY, WidgetLogic::Height(Runtime, Self)),
			LayoutRules::SlidingPanelDrawContentScreenYInset));
}

bool SlidingPanelLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) == 1)
	{
		switch (int(EventType))
		{
			case 1:
			{
				switch (int(ButtonMask))
				{
					case 64:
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
	}

	return WidgetGroupLogic::HandleInput(Runtime, Self, EventType, ButtonMask);
}

void SlidingPanelLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(PanelLogic::Phase(Runtime, Self)))
	{
		case 0:
		{
			if (Behavior::WidgetScreenY(Runtime, Self) >= 0)
			{
				return;
			}

			const GameValue SlideStep = IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 2);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			WidgetLogic::MoveTo(Runtime,
				Self,
				ScreenX,
				std::min<GameValue>(0, IntMath::Add(Behavior::WidgetScreenY(Runtime, Self), SlideStep)));

			if (Behavior::WidgetScreenY(Runtime, Self) < 0)
			{
				return;
			}

			PanelLogic::Activate(Runtime, Self, 1);
			return;
		}
		case 2:
		{
			const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

			if (ScreenY <= IntMath::Subtract(0, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime))))
			{
				return;
			}

			const GameValue SlideStep = IntMath::ShiftRight(WidgetLogic::Height(Runtime, Self), 2);
			const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
			WidgetLogic::MoveTo(
				Runtime, Self, ScreenX, IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Self), SlideStep));
			const GameValue WidgetScreenY2 = Behavior::WidgetScreenY(Runtime, Self);

			if (WidgetScreenY2 >
				IntMath::Subtract(0, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime))))
			{
				return;
			}

			WidgetLogic::SetVisible(Runtime, Self, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void StatisticsPanelLogic::BuildStatisticsPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
}

void StatisticsPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StatisticsPanel, __FUNCTION__);

	const GameValue Headings = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(Headings,
		0,
		{Runtime.Intern(GameText::StatisticsPanelInitializeLine1),
			Runtime.Intern(GameText::StatisticsPanelInitializeLine2)});
	Runtime.Static(Kind::StatisticsPanel, Shared::StatisticsPanelHeadings) = Headings;
}

void StatisticsPanelLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue BorderWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::StatisticsPanelOnAttachWidthInset);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::StatisticsPanelOnAttachPanelBorderOriginX,
		LayoutRules::StatisticsPanelOnAttachPanelBorderOriginY,
		BorderWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::StatisticsPanelOnAttachHeightInset));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue ChoiceMenu = Runtime.New(Kind::ChoiceMenu);
	const GameValue Headings = Runtime.Static(Kind::StatisticsPanel, Shared::StatisticsPanelHeadings);
	const GameValue MenuWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::StatisticsPanelOnAttachWidthInset);
	ChoiceMenuLogic::BuildSelectableMenu(Runtime,
		ChoiceMenu,
		Self,
		Headings,
		LayoutRules::StatisticsPanelOnAttachSelectableMenuOriginX,
		LayoutRules::StatisticsPanelOnAttachSelectableMenuOriginY,
		MenuWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::StatisticsPanelOnAttachHeightInset),
		0);
	Behavior::WidgetGroupAddChild(Runtime, Self, ChoiceMenu);
	PanelLogic::SetHints(Runtime, Self, Runtime.Intern(GameText::BackpackCreateLine1), 0);
}

void StatisticsPanelLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue Choice)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) != 1)
	{
		return;
	}

	Behavior::PanelStartClosing(Runtime, Self);
	WidgetLogic::SetDrawEnabled(Runtime, Self, 0);
	WidgetLogic::SetVisible(Runtime, Self, 0);
	Behavior::WidgetSetEnabled(Runtime, Self, 0);

	if (Runtime.TextEquals(Choice, Runtime.Intern(GameText::StatisticsPanelInitializeLine1)) != 0)
	{
		const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
		const GameValue RankHistory = Runtime.New(Kind::RankHistory);
		RankHistoryLogic::BuildRankHistory(Runtime, RankHistory);
		Behavior::WidgetGroupAddChild(Runtime, ParentScene, RankHistory);
		return;
	}

	if (Runtime.TextEquals(Choice, Runtime.Intern(GameText::StatisticsPanelInitializeLine2)) == 0)
	{
		return;
	}

	const GameValue WidgetParentScene3 = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue EquipmentSlots = Runtime.New(Kind::EquipmentSlots);
	EquipmentSlotsLogic::BuildEquipmentSlots(Runtime, EquipmentSlots);
	Behavior::WidgetGroupAddChild(Runtime, WidgetParentScene3, EquipmentSlots);
}
