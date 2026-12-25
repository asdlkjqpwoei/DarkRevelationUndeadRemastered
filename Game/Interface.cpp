#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void HeroStatLineLogic::BuildHeroStatLine(Engine& Runtime,
	GameValue Self,
	GameValue HeroStats,
	GameValue AttributeIndex,
	GameValue OriginX,
	GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StatLineLogic::BuildStatLine(Runtime, Self, OriginX, OriginY);
	Runtime.Field(Self, FieldId::HeroStatLineAttributeIndex) = AttributeIndex;
	Runtime.Field(Self, FieldId::HeroStatLineHeroStats) = HeroStats;
}

bool HeroStatLineLogic::IsEnabled(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HeroStats = Runtime.Field(Self, FieldId::HeroStatLineHeroStats);

	if (HeroStatsLogic::AllocatedAttribute(
			Runtime, HeroStats, Runtime.Field(Self, FieldId::HeroStatLineAttributeIndex)) >= 99)
	{
		return false;
	}

	return HeroStatsLogic::GetAttributePoints(Runtime, Runtime.Field(Self, FieldId::HeroStatLineHeroStats)) > 0;
}

void HeroStatLineLogic::SetHeroStats(Engine& Runtime, GameValue Self, GameValue HeroStats)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroStatLineHeroStats) = HeroStats;
}

void RankHistoryLogic::BuildRankHistory(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	const GameValue Headings = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(Headings,
		0,
		{Runtime.Intern(GameText::RankHistoryCreateLine1),
			Runtime.Intern(GameText::RankHistoryCreateLine2),
			Runtime.Intern(GameText::RankHistoryCreateLine3),
			Runtime.Intern(GameText::RankHistoryCreateLine4),
			Runtime.Intern(GameText::RankHistoryCreateLine5)});
	Runtime.Field(Self, FieldId::RankHistoryHeadings) = Headings;
}

bool RankHistoryLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) != 1)
	{
		return false;
	}

	if (EventType != 1)
	{
		return false;
	}

	switch (int(ButtonMask))
	{
		case 64:
		{
			Behavior::PanelStartClosing(Runtime, Self);
			return false;
		}
		default:
		{
			return false;
		}
	}
}

void RankHistoryLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue InnerWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::RankHistoryOnAttachWidthInset);
	const GameValue InnerHeight =
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::RankHistoryOnAttachHeightInset);
	const GameValue HeaderPanel4 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		HeaderPanel4,
		LayoutRules::RankHistoryOnAttachGroupBoundsOriginX,
		LayoutRules::RankHistoryOnAttachGroupBoundsOriginY,
		InnerWidth,
		LayoutRules::RankHistoryOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::RankHistoryHeaderPanel) = HeaderPanel4;
	Behavior::WidgetGroupAddChild(Runtime, Self, HeaderPanel4);
	const GameValue HeaderPanel = Runtime.Field(Self, FieldId::RankHistoryHeaderPanel);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::RankHistoryHeaderPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		0,
		0,
		Width,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::RankHistoryHeaderPanel)));
	Behavior::WidgetGroupAddChild(Runtime, HeaderPanel, PanelBorder);
	const GameValue RecordPanel4 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		RecordPanel4,
		LayoutRules::RankHistoryOnAttachGroupBoundsOriginX,
		LayoutRules::RankHistoryOnAttachGroupBoundsOriginYStep2,
		InnerWidth,
		LayoutRules::RankHistoryOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::RankHistoryRecordPanel) = RecordPanel4;
	Behavior::WidgetGroupAddChild(Runtime, Self, RecordPanel4);
	const GameValue RecordPanel = Runtime.Field(Self, FieldId::RankHistoryRecordPanel);
	const GameValue PanelBorder2 = Runtime.New(Kind::PanelBorder);
	const GameValue Width2 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::RankHistoryRecordPanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder2,
		0,
		0,
		Width2,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::RankHistoryRecordPanel)));
	Behavior::WidgetGroupAddChild(Runtime, RecordPanel, PanelBorder2);
	const GameValue NamePanel4 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		NamePanel4,
		LayoutRules::RankHistoryOnAttachGroupBoundsOriginX,
		LayoutRules::RankHistoryOnAttachGroupBoundsOriginYStep3,
		InnerWidth,
		LayoutRules::RankHistoryOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::RankHistoryNamePanel) = NamePanel4;
	Behavior::WidgetGroupAddChild(Runtime, Self, NamePanel4);
	const GameValue NamePanel = Runtime.Field(Self, FieldId::RankHistoryNamePanel);
	const GameValue PanelBorder3 = Runtime.New(Kind::PanelBorder);
	const GameValue Width3 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::RankHistoryNamePanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder3,
		0,
		0,
		Width3,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::RankHistoryNamePanel)));
	Behavior::WidgetGroupAddChild(Runtime, NamePanel, PanelBorder3);
	const GameValue ValuePanel4 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		ValuePanel4,
		LayoutRules::RankHistoryOnAttachGroupBoundsOriginX,
		LayoutRules::RankHistoryOnAttachGroupBoundsOriginYStep4,
		InnerWidth,
		IntMath::Subtract(InnerHeight, 96));
	Runtime.Field(Self, FieldId::RankHistoryValuePanel) = ValuePanel4;
	Behavior::WidgetGroupAddChild(Runtime, Self, ValuePanel4);
	const GameValue ValuePanel = Runtime.Field(Self, FieldId::RankHistoryValuePanel);
	const GameValue PanelBorder4 = Runtime.New(Kind::PanelBorder);
	const GameValue Width4 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::RankHistoryValuePanel));
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder4,
		0,
		0,
		Width4,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::RankHistoryValuePanel)));
	Behavior::WidgetGroupAddChild(Runtime, ValuePanel, PanelBorder4);
	const GameValue HeaderPanel2 = Runtime.Field(Self, FieldId::RankHistoryHeaderPanel);
	const GameValue Label = Runtime.New(Kind::Label);
	LabelLogic::InitializeLabelState(Runtime,
		Label,
		Runtime.Intern(GameText::RankHistoryOnAttachLine1),
		LayoutRules::RankHistoryOnAttachLabelOriginX,
		LayoutRules::RankHistoryOnAttachLabelOriginY,
		20,
		Palette::White,
		Palette::White,
		0);
	Behavior::WidgetGroupAddChild(Runtime, HeaderPanel2, Label);
	const GameValue HeaderPanel3 = Runtime.Field(Self, FieldId::RankHistoryHeaderPanel);
	const GameValue Label2 = Runtime.New(Kind::Label);
	const GameValue Text = Runtime.NumberText(SaveGameLogic::HighestDifficulty(Runtime));
	LabelLogic::InitializeLabelState(Runtime,
		Label2,
		Text,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::RankHistoryRecordPanel)),
			LayoutRules::RankHistoryOnAttachWidthInsetStep2),
		LayoutRules::RankHistoryOnAttachLabelOriginY,
		24,
		Palette::White,
		Palette::White,
		0);
	Behavior::WidgetGroupAddChild(Runtime, HeaderPanel3, Label2);
	const GameValue RecordPanel2 = Runtime.Field(Self, FieldId::RankHistoryRecordPanel);
	const GameValue Label3 = Runtime.New(Kind::Label);
	LabelLogic::InitializeLabelState(Runtime,
		Label3,
		Runtime.Intern(GameText::RankHistoryOnAttachLine2),
		LayoutRules::RankHistoryOnAttachLabelOriginX,
		LayoutRules::RankHistoryOnAttachLabelOriginY,
		20,
		Palette::White,
		Palette::White,
		0);
	Behavior::WidgetGroupAddChild(Runtime, RecordPanel2, Label3);
	const GameValue RecordPanel3 = Runtime.Field(Self, FieldId::RankHistoryRecordPanel);
	const GameValue Label4 = Runtime.New(Kind::Label);
	const GameValue Text2 =
		Runtime.NumberText(HeroRecordLogic::GetDefeatCount(Runtime, SaveGameLogic::ReadHeroRecord(Runtime)));
	LabelLogic::InitializeLabelState(Runtime,
		Label4,
		Text2,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::RankHistoryRecordPanel)),
			LayoutRules::RankHistoryOnAttachWidthInsetStep2),
		LayoutRules::RankHistoryOnAttachLabelOriginY,
		24,
		Palette::White,
		Palette::White,
		0);
	Behavior::WidgetGroupAddChild(Runtime, RecordPanel3, Label4);
	const GameValue NamePanel2 = Runtime.Field(Self, FieldId::RankHistoryNamePanel);
	const GameValue Label5 = Runtime.New(Kind::Label);
	LabelLogic::InitializeLabelState(Runtime,
		Label5,
		Runtime.Intern(GameText::RankHistoryOnAttachLine3),
		LayoutRules::RankHistoryOnAttachLabelOriginX,
		LayoutRules::RankHistoryOnAttachLabelOriginY,
		20,
		Palette::White,
		Palette::White,
		0);
	Behavior::WidgetGroupAddChild(Runtime, NamePanel2, Label5);
	const GameValue NamePanel3 = Runtime.Field(Self, FieldId::RankHistoryNamePanel);
	const GameValue Label6 = Runtime.New(Kind::Label);
	const GameValue Text3 =
		Runtime.NumberText(HeroRecordLogic::TotalDefeats(Runtime, SaveGameLogic::ReadHeroRecord(Runtime)));
	LabelLogic::InitializeLabelState(Runtime,
		Label6,
		Text3,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::RankHistoryNamePanel)),
			LayoutRules::RankHistoryOnAttachWidthInsetStep2),
		LayoutRules::RankHistoryOnAttachLabelOriginY,
		24,
		Palette::White,
		Palette::White,
		0);
	Behavior::WidgetGroupAddChild(Runtime, NamePanel3, Label6);

	for (GameValue HeadingIndex = 0; HeadingIndex < Runtime.Length(Runtime.Field(Self, FieldId::RankHistoryHeadings));
		HeadingIndex = IntMath::Add(HeadingIndex, 1))
	{
		const GameValue ValuePanel2 = Runtime.Field(Self, FieldId::RankHistoryValuePanel);
		const GameValue Label7 = Runtime.New(Kind::Label);
		const GameValue Heading = Runtime.At(Runtime.Field(Self, FieldId::RankHistoryHeadings), HeadingIndex);
		LabelLogic::InitializeLabelState(Runtime,
			Label7,
			Heading,
			LayoutRules::RankHistoryOnAttachLabelOriginX,
			IntMath::Add(8, IntMath::Multiply(HeadingIndex, LayoutRules::RankHistoryOnAttachSlotSpacing)),
			20,
			Palette::White,
			Palette::White,
			0);
		Behavior::WidgetGroupAddChild(Runtime, ValuePanel2, Label7);
		const GameValue ValuePanel3 = Runtime.Field(Self, FieldId::RankHistoryValuePanel);
		const GameValue Label8 = Runtime.New(Kind::Label);
		const GameValue Text4 = Runtime.NumberText(
			HeroRecordLogic::GetRecordAt(Runtime, SaveGameLogic::ReadHeroRecord(Runtime), HeadingIndex));
		const GameValue ValueLabelX =
			IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::RankHistoryValuePanel)),
				LayoutRules::RankHistoryOnAttachWidthInsetStep2);
		LabelLogic::InitializeLabelState(Runtime,
			Label8,
			Text4,
			ValueLabelX,
			IntMath::Add(8, IntMath::Multiply(HeadingIndex, LayoutRules::RankHistoryOnAttachSlotSpacing)),
			24,
			Palette::White,
			Palette::White,
			0);
		Behavior::WidgetGroupAddChild(Runtime, ValuePanel3, Label8);
	}

	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

void ChapterDialogueLogic::BuildChapterDialogue(
	Engine& Runtime, GameValue Self, GameValue TownView, GameValue LineIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::ChapterDialogueLineIndex) = LineIndex;
	Runtime.Field(Self, FieldId::ChapterDialogueTownView) = TownView;
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
}

bool ChapterDialogueLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EventType))
	{
		case 1:
		{
			const int ButtonCode = int(ButtonMask);

			if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
			{
				if (Runtime.Field(Self, FieldId::ChapterDialogueParagraph) == 0)
				{
					return false;
				}

				if (ParagraphLogic::Finished(Runtime, Runtime.Field(Self, FieldId::ChapterDialogueParagraph)) != 0)
				{
					if (Behavior::WidgetIsVisible(Runtime, Self) != 0)
					{
						const int LineIndex = int(Runtime.Field(Self, FieldId::ChapterDialogueLineIndex));

						if (LineIndex == 0 || LineIndex == 1 || LineIndex == 2 || LineIndex == 3 || LineIndex == 4 ||
							LineIndex == 5 || LineIndex == 7 || LineIndex == 8 || LineIndex == 9 || LineIndex == 10 ||
							LineIndex == 11)
						{
							const GameValue NextLineIndex =
								IntMath::Add(Runtime.Field(Self, FieldId::ChapterDialogueLineIndex), 1);
							Runtime.Field(Self, FieldId::ChapterDialogueLineIndex) = NextLineIndex;
							const GameValue Speaker = Runtime.At(
								Runtime.Static(Kind::ChapterDialogue, Shared::ChapterDialogueSpeakers), NextLineIndex);
							const GameValue Picture = Runtime.Field(Self, FieldId::ChapterDialoguePicture);
							const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

							const GameValue Builder = Runtime.AppendText(TextBuilder,
								Runtime.At(
									Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueResponses), Speaker));
							PictureLogic::SetImage(Runtime,
								Picture,
								AssetLoaderLogic::LoadImageResource(Runtime,
									Runtime.FinishText(
										Runtime.AppendText(Builder, Runtime.Intern(GameResource::ImageExtension)))));
							PictureLogic::ResizeToImage(Runtime, Runtime.Field(Self, FieldId::ChapterDialoguePicture));
							const GameValue Paragraph = Runtime.Field(Self, FieldId::ChapterDialogueParagraph);
							ParagraphLogic::SetText(Runtime,
								Paragraph,
								Runtime.At(Runtime.Static(Kind::ChapterDialogue, Shared::ChapterDialogueLines),
									NextLineIndex));
							return false;
						}

						switch (LineIndex)
						{
							case 6:
							{
								SaveGameLogic::SetTownProgress(Runtime, 1);
								WidgetLogic::SetVisible(Runtime, Self, 0);
								return false;
							}
							case 12:
							{
								SaveGameLogic::SetTownProgress(Runtime, 2);
								WidgetLogic::SetVisible(Runtime, Self, 0);
								return false;
							}
							case 13:
							{
								SaveGameLogic::SetTownProgress(Runtime, 3);
								const GameValue BuildStartingWeapon = EquipmentLogic::BuildStartingWeapon(
									Runtime, HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime)));

								SaveGameLogic::AddToBag(Runtime, BuildStartingWeapon);
								const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
								const GameValue Notification = Runtime.New(Kind::Notification);
								const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

								const GameValue Builder =
									Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::RewardReceived));
								NotificationLogic::ShowMessage(Runtime,
									Notification,
									Runtime.FinishText(Runtime.AppendText(
										Builder, EquipmentLogic::ItemName(Runtime, BuildStartingWeapon))));
								Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
								WidgetLogic::SetVisible(Runtime, Self, 0);
								return false;
							}
							case 14:
							{
								SaveGameLogic::SetTownProgress(Runtime, 4);
								SaveGameLogic::AddGold(Runtime, QuestRewards::ChapterGold);
								const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
								const GameValue Notification = Runtime.New(Kind::Notification);
								NotificationLogic::ShowMessage(Runtime,
									Notification,
									Runtime.String(GameText::RewardReceived +
										std::to_wstring(QuestRewards::ChapterGold) + GameText::RewardGoldUnit));
								Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
								WidgetLogic::SetVisible(Runtime, Self, 0);
								break;
							}
							default:
							{
								break;
							}
						}
					}
				}
				else
				{
					ParagraphLogic::Reveal(Runtime, Runtime.Field(Self, FieldId::ChapterDialogueParagraph));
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

void ChapterDialogueLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ChapterDialogue, __FUNCTION__);

	const GameValue Lines = Runtime.Array(Kind::ArrayOfObject, 17);
	Runtime.Fill(Lines,
		0,
		{Runtime.Intern(GameText::ChapterDialogueInitializeLine1),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine2),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine3),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine4),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine5),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine6)});
	Runtime.At(Lines, 6) = Runtime.Intern(GameText::ChapterDialogueInitializeLine7);
	Runtime.Fill(Lines,
		7,
		{Runtime.Intern(GameText::ChapterDialogueInitializeLine8),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine9),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine10),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine11),
			Runtime.Intern(GameText::ChapterDialogueInitializeLine12)});
	Runtime.At(Lines, 12) = Runtime.Intern(GameText::ChapterDialogueInitializeLine13);
	Runtime.At(Lines, 13) = Runtime.Intern(GameText::ChapterDialogueInitializeLine14);
	Runtime.At(Lines, 14) = Runtime.Intern(GameText::ChapterDialogueInitializeLine15);
	Runtime.At(Lines, 15) = Runtime.Intern(GameText::ChapterDialogueInitializeLine16);
	Runtime.At(Lines, 16) = Runtime.Intern(GameText::ChapterDialogueInitializeLine17);
	Runtime.Static(Kind::ChapterDialogue, Shared::ChapterDialogueLines) = Lines;
	Runtime.Static(Kind::ChapterDialogue, Shared::ChapterDialogueSpeakers) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::ChapterDialogueSpeakers);
}

void ChapterDialogueLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue DialogueHeight =
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::ChapterDialogueOnAttachHeightInset);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		0,
		DialogueHeight,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::ChapterDialogueOnAttachPanelBorderPanelHeight);
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue Speakers = Runtime.Static(Kind::ChapterDialogue, Shared::ChapterDialogueSpeakers);
	const GameValue LineIndexEntry = Runtime.At(Speakers, Runtime.Field(Self, FieldId::ChapterDialogueLineIndex));
	const GameValue Picture = Runtime.New(Kind::Picture);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(
		TextBuilder, Runtime.At(Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueResponses), LineIndexEntry));
	PictureLogic::BindBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(
			Runtime, Runtime.FinishText(Runtime.AppendText(Builder, Runtime.Intern(GameResource::ImageExtension)))));
	Runtime.Field(Self, FieldId::ChapterDialoguePicture) = Picture;
	const GameValue Picture2 = Runtime.Field(Self, FieldId::ChapterDialoguePicture);
	WidgetLogic::MoveTo(Runtime,
		Picture2,
		0,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::ChapterDialogueOnAttachHeightInset));
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::ChapterDialoguePicture), 36);
	const GameValue Paragraph = Runtime.New(Kind::Paragraph);
	const GameValue Lines = Runtime.Static(Kind::ChapterDialogue, Shared::ChapterDialogueLines);
	const GameValue LineIndexEntry2 = Runtime.At(Lines, Runtime.Field(Self, FieldId::ChapterDialogueLineIndex));
	ParagraphLogic::WrapParagraphToBounds(Runtime,
		Paragraph,
		LineIndexEntry2,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::ChapterDialogueOnAttachWidthInset),
		64);
	Runtime.Field(Self, FieldId::ChapterDialogueParagraph) = Paragraph;
	const GameValue Paragraph2 = Runtime.Field(Self, FieldId::ChapterDialogueParagraph);
	WidgetLogic::MoveTo(Runtime,
		Paragraph2,
		LayoutRules::ChapterDialogueOnAttachMoveToTargetX,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::ChapterDialogueOnAttachHeightInsetStep2));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::ChapterDialoguePicture));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::ChapterDialogueParagraph));
}

void ChapterDialogueLogic::OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnDetach(Runtime, Self, WidgetGroup);
	SaveGameLogic::SaveSystem(Runtime);
	SaveGameLogic::SaveHeroes(Runtime);

	if (Runtime.Field(Self, FieldId::ChapterDialogueLineIndex) != 13)
	{
		return;
	}

	TownViewLogic::ShowGuide(Runtime, Runtime.Field(Self, FieldId::ChapterDialogueTownView), 8);
}

void BackPanelLogic::BuildBackPanel(Engine& Runtime, GameValue Self, GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::BackPanelHeroSkill) = HeroSkill;
}

void BackPanelLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	const GameValue InnerWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::BackPanelOnAttachWidthInset);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		LayoutRules::BackPanelOnAttachPanelBorderOriginX,
		LayoutRules::BackPanelOnAttachPanelBorderOriginY,
		InnerWidth,
		IntMath::Subtract(
			IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::BackPanelOnAttachHeightInsetStep2),
			LayoutRules::BackPanelOnAttachHeightInset));
	Runtime.Field(Self, FieldId::BackPanelPanelBorder) = PanelBorder;
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue SkillCostLabel = Runtime.New(Kind::SkillCostLabel);
	const GameValue HeroSkill = Runtime.Field(Self, FieldId::BackPanelHeroSkill);
	const GameValue DescriptionWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::BackPanelPanelBorder)),
			LayoutRules::BackPanelOnAttachWidthInsetStep2);
	SkillCostLabelLogic::BuildSkillDescription(Runtime,
		SkillCostLabel,
		HeroSkill,
		DescriptionWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::BackPanelPanelBorder)),
			LayoutRules::BackPanelOnAttachHeightInsetStep3));
	Behavior::WidgetGroupAddChild(Runtime, Self, SkillCostLabel);
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

void EquipmentSlotsLogic::BuildEquipmentSlots(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlidingPanelLogic::BuildSlidingPanel(Runtime, Self);
	PanelLogic::SetHints(Runtime, Self, 0, Runtime.Intern(GameText::RankHistoryOnAttachLine4));
}

void EquipmentSlotsLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool EquipmentSlotsLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) != 1)
	{
		return false;
	}

	switch (int(EventType))
	{
		case 1:
		{
			const int ButtonCode = int(ButtonMask);

			if (ButtonCode == 2 || ButtonCode == 131072)
			{
				if (Behavior::WidgetIsEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu)) != 0)
				{
					ChoiceListLogic::NextChoice(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu));
					return false;
				}
				else
				{
					ChoiceListLogic::NextChoice(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices));
					return false;
				}
			}
			else if (ButtonCode == 4 || ButtonCode == 8192)
			{
				if (Behavior::WidgetIsEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices)) == 0)
				{
					return false;
				}
				else
				{
					PanelChoicesLogic::SelectNext(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices));
					return false;
				}
			}
			else if (ButtonCode == 8 || ButtonCode == 32768)
			{
				if (Behavior::WidgetIsEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices)) != 0)
				{
					PanelChoicesLogic::SelectPrevious(
						Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices));
				}
			}
			else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
			{
				if (Behavior::WidgetIsEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu)) == 0)
				{
					return false;
				}
				else
				{
					Behavior::WidgetSetEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu), 0);
					PanelChoicesLogic::SetEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices), 1);
					return false;
				}
			}
			else
			{
				switch (ButtonCode)
				{
					case 1:
					{
						break;
					}
					case 2048:
					{
						break;
					}
					case 64:
					{
						if (Behavior::WidgetIsEnabled(
								Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices)) != 0)
						{
							PanelChoicesLogic::SetEnabled(
								Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices), 0);
							Behavior::WidgetSetEnabled(
								Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu), 1);
							const GameValue ItemIcon = Runtime.Field(Self, FieldId::EquipmentSlotsItemIcon);
							ItemIconLogic::SetEquipment(
								Runtime, ItemIcon, Runtime.Static(Kind::Equipment, Shared::EmptyEquipmentSlot));
						}
						else
						{
							Behavior::PanelStartClosing(Runtime, Self);
						}

						return false;
					}
					default:
					{
						return false;
					}
				}
			}

			if (Behavior::WidgetIsEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu)) != 0)
			{
				ChoiceListLogic::PreviousChoice(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu));
				return false;
			}

			ChoiceListLogic::PreviousChoice(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices));
			return false;
		}
		default:
		{
			return false;
		}
	}
}

void EquipmentSlotsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::EquipmentSlots, __FUNCTION__);

	const GameValue SlotNames = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(SlotNames,
		0,
		{Runtime.Intern(GameText::EquipmentSlotsInitializeLine1),
			Runtime.Intern(GameText::EquipmentSlotsInitializeLine2),
			Runtime.Intern(GameText::EquipmentSlotsInitializeLine3),
			Runtime.Intern(GameText::EquipmentSlotsInitializeLine4),
			Runtime.Intern(GameText::EquipmentSlotsInitializeLine5)});
	Runtime.Static(Kind::EquipmentSlots, Shared::EquipmentSlotsSlotNames) = SlotNames;
}

void EquipmentSlotsLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	const GameValue PanelBorder = Runtime.New(Kind::PanelBorder);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder,
		0,
		0,
		LayoutRules::EquipmentSlotsOnAttachPanelBorderPanelWidth,
		LayoutRules::EquipmentSlotsOnAttachPanelBorderPanelHeight);
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder);
	const GameValue PanelBorder2 = Runtime.New(Kind::PanelBorder);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder2,
		LayoutRules::EquipmentSlotsOnAttachPanelBorderOriginX,
		0,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::EquipmentSlotsOnAttachWidthInset),
		LayoutRules::EquipmentSlotsOnAttachPanelBorderPanelHeight);
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder2);
	const GameValue PanelBorder3 = Runtime.New(Kind::PanelBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	PanelBorderLogic::BuildPanelBorder(Runtime,
		PanelBorder3,
		0,
		LayoutRules::EquipmentSlotsOnAttachPanelBorderOriginY,
		Width,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::EquipmentSlotsOnAttachWidthInsetStep2));
	Behavior::WidgetGroupAddChild(Runtime, Self, PanelBorder3);
	const GameValue BackgroundPanel2 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		BackgroundPanel2,
		LayoutRules::EquipmentSlotsOnAttachGroupBoundsOriginX,
		LayoutRules::EquipmentSlotsOnAttachGroupBoundsOriginY,
		LayoutRules::EquipmentSlotsOnAttachGroupBoundsInitialWidth,
		LayoutRules::EquipmentSlotsOnAttachGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::EquipmentSlotsBackgroundPanel) = BackgroundPanel2;
	Behavior::WidgetGroupAddChild(Runtime, Self, BackgroundPanel2);
	const GameValue SlotPanel2 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		SlotPanel2,
		LayoutRules::EquipmentSlotsOnAttachGroupBoundsOriginXStep2,
		0,
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::EquipmentSlotsOnAttachWidthInsetStep3),
		LayoutRules::EquipmentSlotsOnAttachGroupBoundsInitialHeightStep2);
	Runtime.Field(Self, FieldId::EquipmentSlotsSlotPanel) = SlotPanel2;
	Behavior::WidgetGroupAddChild(Runtime, Self, SlotPanel2);
	const GameValue DetailPanel2 = Runtime.New(Kind::WidgetGroup);
	const GameValue SlotsWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Self), LayoutRules::EquipmentSlotsOnAttachWidthInsetStep4);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		DetailPanel2,
		LayoutRules::EquipmentSlotsOnAttachGroupBoundsOriginX,
		LayoutRules::EquipmentSlotsOnAttachGroupBoundsOriginYStep2,
		SlotsWidth,
		IntMath::Subtract(
			IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::EquipmentSlotsOnAttachHeightInsetStep2),
			LayoutRules::EquipmentSlotsOnAttachHeightInset));
	Runtime.Field(Self, FieldId::EquipmentSlotsDetailPanel) = DetailPanel2;
	Behavior::WidgetGroupAddChild(Runtime, Self, DetailPanel2);
	const GameValue BackgroundPanel = Runtime.Field(Self, FieldId::EquipmentSlotsBackgroundPanel);
	const GameValue ChoiceMenu = Runtime.New(Kind::ChoiceMenu);
	const GameValue SlotNames = Runtime.Static(Kind::EquipmentSlots, Shared::EquipmentSlotsSlotNames);
	const GameValue Width2 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsBackgroundPanel));
	ChoiceMenuLogic::BuildSelectableMenu(Runtime,
		ChoiceMenu,
		Self,
		SlotNames,
		0,
		0,
		Width2,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsBackgroundPanel)),
		0);
	Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu) = ChoiceMenu;
	Behavior::WidgetGroupAddChild(Runtime, BackgroundPanel, ChoiceMenu);
	const GameValue SlotPanel = Runtime.Field(Self, FieldId::EquipmentSlotsSlotPanel);
	const GameValue PanelChoices = Runtime.New(Kind::PanelChoices);
	const GameValue CollectEquipment = EquipmentLogic::CollectEquipment(Runtime, 0);
	const GameValue Width3 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsSlotPanel));
	PanelChoicesLogic::BuildPanelChoices(Runtime,
		PanelChoices,
		Self,
		CollectEquipment,
		Width3,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsSlotPanel)));
	Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices) = PanelChoices;
	Behavior::WidgetGroupAddChild(Runtime, SlotPanel, PanelChoices);
	const GameValue DetailPanel = Runtime.Field(Self, FieldId::EquipmentSlotsDetailPanel);
	const GameValue ItemIcon = Runtime.New(Kind::ItemIcon);
	const GameValue Equipment = Runtime.Static(Kind::Equipment, Shared::EmptyEquipmentSlot);
	const GameValue Width4 = WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsDetailPanel));
	ItemIconLogic::BuildItemIcon(Runtime,
		ItemIcon,
		Equipment,
		Width4,
		WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsDetailPanel)));
	Runtime.Field(Self, FieldId::EquipmentSlotsItemIcon) = ItemIcon;
	Behavior::WidgetGroupAddChild(Runtime, DetailPanel, ItemIcon);
	PanelChoicesLogic::SetEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices), 0);
}

void EquipmentSlotsLogic::OnChoice(Engine& Runtime, GameValue Self, GameValue List, GameValue SelectedLabel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (List != Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu))
	{
		return;
	}

	Behavior::WidgetSetEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu), 0);
	PanelChoicesLogic::SetEnabled(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices), 1);
	const GameValue ItemIcon = Runtime.Field(Self, FieldId::EquipmentSlotsItemIcon);
	ItemIconLogic::SetEquipment(Runtime,
		ItemIcon,
		PanelChoicesLogic::SelectedEquipment(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices)));
}

void EquipmentSlotsLogic::OnSelection(Engine& Runtime, GameValue Self, GameValue ChoiceList, GameValue SelectedSlot)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ChoiceList == Runtime.Field(Self, FieldId::EquipmentSlotsChoiceMenu))
	{
		const GameValue PanelChoices = Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices);
		PanelChoicesLogic::SetOptions(Runtime, PanelChoices, EquipmentLogic::CollectEquipment(Runtime, SelectedSlot));
		const GameValue ItemIcon = Runtime.Field(Self, FieldId::EquipmentSlotsItemIcon);
		ItemIconLogic::SetEquipment(Runtime, ItemIcon, Runtime.Static(Kind::Equipment, Shared::EmptyEquipmentSlot));
		return;
	}

	if (ChoiceList != Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices))
	{
		return;
	}

	const GameValue ItemIcon2 = Runtime.Field(Self, FieldId::EquipmentSlotsItemIcon);
	ItemIconLogic::SetEquipment(Runtime,
		ItemIcon2,
		PanelChoicesLogic::SelectedEquipment(Runtime, Runtime.Field(Self, FieldId::EquipmentSlotsPanelChoices)));
}

void StatWidgetLogic::BuildStatWidget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	WidgetLogic::MoveTo(
		Runtime, Self, LayoutRules::StatWidgetBuildMoveToTargetX, LayoutRules::StatWidgetBuildMoveToTargetY);
}

void StatWidgetLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Left = Behavior::WidgetScreenX(Runtime, Self) + LayoutRules::StatWidgetDrawScreenXOffset - 7;
	const GameValue Top = Behavior::WidgetScreenY(Runtime, Self);

	for (GameValue Slot = 0; Slot < 4; ++Slot)
	{
		Runtime.DrawShortcut(Context, Slot, Left, Top + Slot * LayoutRules::StatWidgetDrawScreenYOffset);
	}
}

void StatWidgetLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StatWidget, __FUNCTION__);

	const GameValue Glyphs = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.FillRows(Glyphs, 0, Kind::ArrayOfByte, GameTables::StatWidgetGlyphs);
	Runtime.Static(Kind::StatWidget, Shared::StatWidgetGlyphs) = Glyphs;
}

void QuestDialogueLogic::ApplyQuestReward(Engine& Runtime, GameValue Self, GameValue Quest)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::ClearChildren(Runtime, Self);

	const int QuestId = int(Quest);

	if (QuestId == 0 || QuestId == 4 || QuestId == 7 || QuestId == 19 || QuestId == 26 || QuestId == 30 ||
		QuestId == 37 || QuestId == 42 || QuestId == 51 || QuestId == 56 || QuestId == 62 || QuestId == 65 ||
		QuestId == 72)
	{
		ProgressDataLogic::AdvanceChapter(Runtime, SaveGameLogic::ReadProgress(Runtime));
	}

	// A capped balance can receive less than the configured gold reward.
	GameValue SkillPoints = -1;
	GameValue AttributePoints = -1;
	GameValue GoldFactor = -1;
	Wide ItemLabel;

	const int CurrentQuestId = int(Quest);

	if (CurrentQuestId == 6 || CurrentQuestId == 42)
	{
		constexpr int FirstEquipment[] = {QuestRewards::Chapter6KnightEquipment,
			QuestRewards::Chapter6HunterEquipment,
			QuestRewards::Chapter6WitchEquipment};
		constexpr int LaterEquipment[] = {QuestRewards::Chapter42KnightEquipment,
			QuestRewards::Chapter42HunterEquipment,
			QuestRewards::Chapter42WitchEquipment};
		const GameValue Profession = HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime));
		const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
		GameValue EquipmentId = 0;

		if (Profession >= 0 && Profession < static_cast<GameValue>(std::size(FirstEquipment)))
		{
			const int TemplateIndex = Quest == 6 ? FirstEquipment[Profession] : LaterEquipment[Profession];
			EquipmentId = IntMath::Add(TemplateIndex, IntMath::Multiply(Difficulty, EquipmentPools::TemplatesPerGrade));
		}

		const GameValue Equipment = EquipmentLogic::BuildItemForDifficulty(Runtime, EquipmentId, Difficulty);

		if (SaveGameLogic::AddToBag(Runtime, Equipment))
		{
			ItemLabel = GameText::RewardReceived + Runtime.ToString(EquipmentLogic::ItemName(Runtime, Equipment));
		}
	}
	else
	{
		switch (CurrentQuestId)
		{
			case 2:
			{
				SkillPoints = QuestRewards::Chapter2SkillPoint;
				break;
			}
			case 18:
			{
				SkillPoints = QuestRewards::Chapter18SkillPoint;
				GoldFactor = QuestRewards::Chapter18GoldFactor;
				break;
			}
			case 26:
			{
				GoldFactor = QuestRewards::Chapter26Gold;
				break;
			}
			case 30:
			{
				AttributePoints = QuestRewards::Chapter30AttributePoints;
				break;
			}
			case 36:
			{
				SkillPoints = QuestRewards::Chapter36SkillPoint;
				GoldFactor = QuestRewards::Chapter36GoldFactor;
				break;
			}
			case 51:
			{
				SkillPoints = QuestRewards::Chapter51SkillPoint;
				GoldFactor = QuestRewards::Chapter51GoldFactor;
				break;
			}
			case 56:
			{
				GoldFactor = QuestRewards::Chapter56GoldFactor;
				break;
			}
			case 62:
			{
				SkillPoints = QuestRewards::Chapter62SkillPoint;
				GoldFactor = QuestRewards::Chapter62GoldFactor;
				break;
			}
			case 65:
			{
				AttributePoints = QuestRewards::Chapter65AttributePoints;
				break;
			}
			case 72:
			{
				SkillPoints = QuestRewards::Chapter72SkillPoint;
				GoldFactor = QuestRewards::Chapter72GoldFactor;
				break;
			}
			default:
			{
				break;
			}
		}
	}

	std::vector<Wide> Rewards;

	if (!ItemLabel.empty())
	{
		Rewards.push_back(ItemLabel);
	}

	if (SkillPoints >= 0)
	{
		HeroStatsLogic::AddSkillPoints(Runtime, SaveGameLogic::CurrentHero(Runtime), SkillPoints);
		Rewards.push_back(GameText::RewardReceived + std::to_wstring(SkillPoints) + GameText::RewardSkillPointUnit);
	}

	if (AttributePoints >= 0)
	{
		HeroStatsLogic::AddAttributePoints(Runtime, SaveGameLogic::CurrentHero(Runtime), AttributePoints);
		Rewards.push_back(
			GameText::RewardReceived + std::to_wstring(AttributePoints) + GameText::RewardAttributePointUnit);
	}

	if (GoldFactor >= 0)
	{
		const GameValue Multiplier = Quest == 26 ? 1 : SaveGameLogic::GetDifficulty(Runtime) + 1;
		const GameValue Before = SaveGameLogic::Gold(Runtime);
		SaveGameLogic::AddGold(Runtime, IntMath::Multiply(GoldFactor, Multiplier));
		const GameValue Received = SaveGameLogic::Gold(Runtime) - Before;

		if (Received > 0)
		{
			Rewards.push_back(GameText::RewardReceived + std::to_wstring(Received) + GameText::RewardGoldUnit);
		}
	}

	if (!Rewards.empty())
	{
		const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
		const GameValue Notification = Runtime.New(Kind::Notification);
		const GameValue Rows = Runtime.Array(Kind::ArrayOfObject, static_cast<GameValue>(Rewards.size()) + 1);
		Runtime.At(Rows, 0) = Runtime.Intern(GameText::QuestRewardHeading);
		GameValue RowIndex = 1;

		for (const Wide& Reward : Rewards)
		{
			Runtime.At(Rows, RowIndex) = Runtime.String(Reward);
			++RowIndex;
		}

		NotificationLogic::BuildNotification(Runtime, Notification, Rows);
		Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
	}

	const GameValue Progress = SaveGameLogic::ReadProgress(Runtime);
	ProgressDataLogic::SetChapter(Runtime, Progress, IntMath::Add(Quest, 1));
	SaveGameLogic::SaveHeroes(Runtime);
	Behavior::PanelStartClosing(Runtime, Self);
}

void QuestDialogueLogic::BuildQuestDialogue(Engine& Runtime, GameValue Self, GameValue DialogueStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::BuildPanel(Runtime, Self);
	Runtime.Field(Self, FieldId::QuestDialogueDialogueStep) = DialogueStep;
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));
	Behavior::WidgetSetBounds(
		Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime)));
	const GameValue StoryDefinitions = Runtime.Static(Kind::GameData, Shared::GameDataStoryDefinitions);
	Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition) =
		Runtime.At(StoryDefinitions, Runtime.Field(Self, FieldId::QuestDialogueDialogueStep));
}

void QuestDialogueLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, 0);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(
		Runtime, Context, 0, 0, Width, IntMath::ShiftRight(Runtime.Field(Self, FieldId::QuestDialogueTextProgress), 1));

	if (Runtime.Field(Self, FieldId::QuestDialogueDialogueIndex) != 0)
	{
		return;
	}

	const GameValue Height = WidgetLogic::Height(Runtime, Self);
	const GameValue AdjustedHeight = IntMath::Subtract(Height, Runtime.Field(Self, FieldId::QuestDialogueTextProgress));
	const GameValue Width2 = WidgetLogic::Width(Runtime, Self);
	DrawingContextLogic::FillRectangle(
		Runtime, Context, 0, AdjustedHeight, Width2, Runtime.Field(Self, FieldId::QuestDialogueTextProgress));
	WidgetGroupLogic::Draw(Runtime, Self, Context);
}

GameValue QuestDialogueLogic::GetDialogueIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::QuestDialogueDialogueIndex);
}

GameValue QuestDialogueLogic::GetTextProgress(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::QuestDialogueTextProgress);
}

bool QuestDialogueLogic::HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::Phase(Runtime, Self) != 1)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::QuestDialogueDialogueIndex) != 0)
	{
		return false;
	}

	switch (int(EventType))
	{
		case 1:
		{
			const int ButtonCode = int(ButtonMask);

			if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 16384)
			{
				if (Runtime.Field(Self, FieldId::QuestDialogueParagraph) == 0)
				{
					return false;
				}

				if (ParagraphLogic::Finished(Runtime, Runtime.Field(Self, FieldId::QuestDialogueParagraph)) != 0)
				{
					if (Runtime.Field(Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition),
							FieldId::StoryDefinitionAdvanceType) > 0)
					{
						Behavior::QuestDialogueLoadDialogue(Runtime,
							Self,
							Runtime.Field(Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition),
								FieldId::StoryDefinitionAdvanceType));
						return false;
					}

					Behavior::QuestDialogueApplyQuestReward(
						Runtime, Self, Runtime.Field(Self, FieldId::QuestDialogueDialogueStep));
				}
				else
				{
					ParagraphLogic::Reveal(Runtime, Runtime.Field(Self, FieldId::QuestDialogueParagraph));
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

void QuestDialogueLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::QuestDialogue, __FUNCTION__);

	const GameValue Speakers = Runtime.Array(Kind::ArrayOfObject, 13);
	Runtime.Fill(Speakers,
		0,
		{Runtime.Intern(GameText::QuestDialogueInitializeLine1),
			Runtime.Intern(GameText::QuestDialogueInitializeLine2),
			Runtime.Intern(GameText::QuestDialogueInitializeLine3),
			Runtime.Intern(GameText::QuestDialogueInitializeLine4),
			Runtime.Intern(GameText::QuestDialogueInitializeLine5),
			Runtime.Intern(GameText::QuestDialogueInitializeLine6),
			Runtime.Intern(GameText::QuestDialogueInitializeLine7),
			Runtime.Intern(GameText::QuestDialogueInitializeLine8),
			Runtime.Intern(GameText::QuestDialogueInitializeLine9),
			Runtime.Intern(GameText::QuestDialogueInitializeLine10),
			Runtime.Intern(GameText::QuestDialogueInitializeLine11),
			Runtime.Intern(GameText::QuestDialogueInitializeLine12),
			Runtime.Intern(GameText::QuestDialogueInitializeLine13)});
	Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueSpeakers) = Speakers;
	const GameValue Lines = Runtime.Array(Kind::ArrayOfObject, 14);
	Runtime.Fill(Lines,
		0,
		{Runtime.Intern(GameText::QuestDialogueInitializeLine14),
			Runtime.Intern(GameText::QuestDialogueInitializeLine15),
			Runtime.Intern(GameText::QuestDialogueInitializeLine16),
			Runtime.Intern(GameText::QuestDialogueInitializeLine17),
			Runtime.Intern(GameText::QuestDialogueInitializeLine18),
			Runtime.Intern(GameText::QuestDialogueInitializeLine19),
			Runtime.Intern(GameText::QuestDialogueInitializeLine20),
			Runtime.Intern(GameText::QuestDialogueInitializeLine21),
			Runtime.Intern(GameText::QuestDialogueInitializeLine22),
			Runtime.Intern(GameText::QuestDialogueInitializeLine23),
			Runtime.Intern(GameText::QuestDialogueInitializeLine24),
			Runtime.Intern(GameText::QuestDialogueInitializeLine25),
			Runtime.Intern(GameText::QuestDialogueInitializeLine26),
			Runtime.Intern(GameText::QuestDialogueInitializeLine27)});
	Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueLines) = Lines;
	const GameValue Responses = Runtime.Array(Kind::ArrayOfObject, 14);
	Runtime.Fill(Responses,
		0,
		{Runtime.Intern(GameResource::AssetPhoto0),
			Runtime.Intern(GameResource::AssetPhoto1),
			Runtime.Intern(GameResource::AssetPhoto2),
			Runtime.Intern(GameResource::AssetNpc0),
			Runtime.Intern(GameResource::AssetNpc1),
			Runtime.Intern(GameResource::AssetNpc2),
			Runtime.Intern(GameResource::AssetNpc3),
			Runtime.Intern(GameResource::AssetNpc4),
			Runtime.Intern(GameResource::AssetMonsterFace6),
			Runtime.Intern(GameResource::AssetMonsterFace7),
			Runtime.Intern(GameResource::AssetMonsterFace8),
			Runtime.Intern(GameResource::AssetMonsterFace9),
			Runtime.Intern(GameResource::AssetMonsterFace10),
			Runtime.Intern(GameResource::AssetMonsterFace11)});
	Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueResponses) = Responses;
}

void QuestDialogueLogic::LoadDialogue(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::QuestDialogueDialogueStep) = Index;
	Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition) =
		Runtime.At(Runtime.Static(Kind::GameData, Shared::GameDataStoryDefinitions), Index);
	const GameValue Paragraph = Runtime.Field(Self, FieldId::QuestDialogueParagraph);
	ParagraphLogic::SetText(Runtime,
		Paragraph,
		Runtime.Field(Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition), FieldId::StoryDefinitionText));
	const GameValue Label = Runtime.Field(Self, FieldId::QuestDialogueLabel);
	const GameValue Lines = Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueLines);
	LabelLogic::SetText(Runtime,
		Label,
		Runtime.At(Lines,
			Runtime.Field(
				Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition), FieldId::StoryDefinitionSpeaker)));
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Responses = Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueResponses);
	const GameValue Builder = Runtime.AppendText(TextBuilder,
		Runtime.At(Responses,
			Runtime.Field(
				Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition), FieldId::StoryDefinitionSpeaker)));
	const GameValue LoadImageResource = AssetLoaderLogic::LoadImageResource(
		Runtime, Runtime.FinishText(Runtime.AppendText(Builder, Runtime.Intern(GameResource::ImageExtension))));
	PictureLogic::SetImage(Runtime, Runtime.Field(Self, FieldId::QuestDialoguePicture), LoadImageResource);
	const GameValue Picture = Runtime.Field(Self, FieldId::QuestDialoguePicture);
	const GameValue ImageWidth = Runtime.BitmapWidth(LoadImageResource);
	WidgetLogic::ResizeTo(Runtime, Picture, ImageWidth, Runtime.BitmapHeight(LoadImageResource));
}

void QuestDialogueLogic::OnActivate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue WidgetGroup = Runtime.New(Kind::WidgetGroup);
	const GameValue Width = WidgetLogic::Width(Runtime, Self);
	WidgetGroupLogic::InitializeGroupBounds(Runtime, WidgetGroup, 0, 0, Width, WidgetLogic::Height(Runtime, Self));
	Behavior::WidgetGroupAddChild(Runtime, Self, WidgetGroup);
	const GameValue BackgroundPanel2 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		BackgroundPanel2,
		0,
		0,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::QuestDialogueOnActivateGroupBoundsInitialHeight);
	Runtime.Field(Self, FieldId::QuestDialogueBackgroundPanel) = BackgroundPanel2;
	Behavior::WidgetGroupAddChild(Runtime, Self, BackgroundPanel2);
	const GameValue SpeakerPanel3 = Runtime.New(Kind::WidgetGroup);
	const GameValue DialogueHeight =
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::QuestDialogueOnActivateHeightInset);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		SpeakerPanel3,
		0,
		DialogueHeight,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::QuestDialogueOnActivateGroupBoundsInitialHeightStep2);
	Runtime.Field(Self, FieldId::QuestDialogueSpeakerPanel) = SpeakerPanel3;
	Behavior::WidgetGroupAddChild(Runtime, Self, SpeakerPanel3);
	const GameValue TextPanel2 = Runtime.New(Kind::WidgetGroup);
	WidgetGroupLogic::InitializeGroupBounds(Runtime,
		TextPanel2,
		0,
		0,
		LayoutRules::QuestDialogueOnActivateGroupBoundsInitialWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Self), LayoutRules::QuestDialogueOnActivateHeightInset));
	Runtime.Field(Self, FieldId::QuestDialogueTextPanel) = TextPanel2;
	Behavior::WidgetGroupAddChild(Runtime, Self, TextPanel2);
	const GameValue BackgroundPanel = Runtime.Field(Self, FieldId::QuestDialogueBackgroundPanel);
	const GameValue Label = Runtime.New(Kind::Label);
	const GameValue Speakers = Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueSpeakers);
	const GameValue StoryDefinitionEntry = Runtime.At(Speakers,
		Runtime.Field(
			Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition), FieldId::StoryDefinitionActivationType));
	const GameValue DialogueCenterX =
		IntMath::ShiftRight(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::QuestDialogueBackgroundPanel)), 1);
	LabelLogic::InitializeLabelState(Runtime,
		Label,
		StoryDefinitionEntry,
		DialogueCenterX,
		IntMath::ShiftRight(
			WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::QuestDialogueBackgroundPanel)), 1),
		3,
		Palette::Copper,
		Palette::Parchment,
		1);
	Behavior::WidgetGroupAddChild(Runtime, BackgroundPanel, Label);
	const GameValue SpeakerPanel = Runtime.Field(Self, FieldId::QuestDialogueSpeakerPanel);
	const GameValue Paragraph = Runtime.New(Kind::Paragraph);
	const GameValue Text =
		Runtime.Field(Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition), FieldId::StoryDefinitionText);
	const GameValue SpeechWidth =
		IntMath::Subtract(WidgetLogic::Width(Runtime, Runtime.Field(Self, FieldId::QuestDialogueSpeakerPanel)),
			LayoutRules::QuestDialogueOnActivateWidthInset);
	ParagraphLogic::WrapParagraphToBounds(Runtime,
		Paragraph,
		Text,
		SpeechWidth,
		IntMath::Subtract(WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::QuestDialogueSpeakerPanel)),
			LayoutRules::QuestDialogueOnActivateHeightInsetStep2));
	Runtime.Field(Self, FieldId::QuestDialogueParagraph) = Paragraph;
	Behavior::WidgetGroupAddChild(Runtime, SpeakerPanel, Paragraph);
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::QuestDialogueParagraph),
		LayoutRules::QuestDialogueOnActivateMoveToTargetX,
		LayoutRules::QuestDialogueOnActivateMoveToTargetY);
	const GameValue SpeakerPanel2 = Runtime.Field(Self, FieldId::QuestDialogueSpeakerPanel);
	const GameValue Label2 = Runtime.New(Kind::Label);
	const GameValue Lines = Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueLines);
	LabelLogic::InitializeLabelState(Runtime,
		Label2,
		Runtime.At(Lines,
			Runtime.Field(Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition), FieldId::StoryDefinitionSpeaker)),
		LayoutRules::QuestDialogueOnActivateLabelOriginX,
		LayoutRules::QuestDialogueOnActivateLabelOriginY,
		20,
		Palette::Copper,
		Palette::Parchment,
		1);
	Runtime.Field(Self, FieldId::QuestDialogueLabel) = Label2;
	Behavior::WidgetGroupAddChild(Runtime, SpeakerPanel2, Label2);
	const GameValue Picture = Runtime.New(Kind::Picture);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Responses = Runtime.Static(Kind::QuestDialogue, Shared::QuestDialogueResponses);
	const GameValue Builder = Runtime.AppendText(TextBuilder,
		Runtime.At(Responses,
			Runtime.Field(
				Runtime.Field(Self, FieldId::QuestDialogueStoryDefinition), FieldId::StoryDefinitionSpeaker)));
	PictureLogic::BindBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(
			Runtime, Runtime.FinishText(Runtime.AppendText(Builder, Runtime.Intern(GameResource::ImageExtension)))));
	Runtime.Field(Self, FieldId::QuestDialoguePicture) = Picture;
	const GameValue Picture2 = Runtime.Field(Self, FieldId::QuestDialoguePicture);
	WidgetLogic::MoveTo(
		Runtime, Picture2, 0, WidgetLogic::Height(Runtime, Runtime.Field(Self, FieldId::QuestDialogueTextPanel)));
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::QuestDialoguePicture), 36);
	const GameValue TextPanel = Runtime.Field(Self, FieldId::QuestDialogueTextPanel);
	Behavior::WidgetGroupAddChild(Runtime, TextPanel, Runtime.Field(Self, FieldId::QuestDialoguePicture));
}

void QuestDialogueLogic::OnDialogueFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void QuestDialogueLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(PanelLogic::Phase(Runtime, Self)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::QuestDialogueTextProgress) < Timing::DialogueSlideDistance)
			{
				Runtime.Field(Self, FieldId::QuestDialogueTextProgress) =
					IntMath::Add(Runtime.Field(Self, FieldId::QuestDialogueTextProgress), Timing::DialogueSlideStep);
				return;
			}

			PanelLogic::Activate(Runtime, Self, 1);
			return;
		}
		case 1:
		{
			if (Runtime.Field(Self, FieldId::QuestDialogueDialogueIndex) == 0)
			{
				WidgetGroupLogic::OnTick(Runtime, Self);
				return;
			}

			Behavior::QuestDialogueOnDialogueFinished(Runtime, Self);
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::QuestDialogueTextProgress) > 0)
			{
				Runtime.Field(Self, FieldId::QuestDialogueTextProgress) = IntMath::Subtract(
					Runtime.Field(Self, FieldId::QuestDialogueTextProgress), Timing::DialogueSlideStep);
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

void QuestDialogueLogic::SetDialogueIndex(Engine& Runtime, GameValue Self, GameValue NewDialogueIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::QuestDialogueDialogueIndex) = NewDialogueIndex;
}

void CursorFlashLogic::BuildCursorFlash(Engine& Runtime, GameValue Self, GameValue SelectionBorder)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, SelectionBorder);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, SelectionBorder);
	const GameValue Width = WidgetLogic::Width(Runtime, SelectionBorder);
	CursorFlashLogic::SetCursorBounds(
		Runtime, Self, ScreenX, ScreenY, Width, WidgetLogic::Height(Runtime, SelectionBorder));
}

void CursorFlashLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	const GameValue Corners = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsSelectionCorners);
	const GameValue Offset = Runtime.Field(Self, FieldId::CursorFlashOffset);
	const GameValue Left = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue Top = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Right = IntMath::Add(Left, WidgetLogic::Width(Runtime, Self));
	const GameValue Bottom = IntMath::Add(Top, WidgetLogic::Height(Runtime, Self));
	DrawingContextLogic::DrawCorners(Runtime,
		Context,
		Corners,
		LayoutRules::SelectionCornerWidth,
		LayoutRules::SelectionCornerHeight,
		IntMath::Subtract(Left, Offset),
		IntMath::Subtract(Top, Offset),
		IntMath::Add(Right, Offset),
		IntMath::Add(Bottom, Offset));
}

void CursorFlashLogic::SetCursorBounds(Engine& Runtime,
	GameValue Self,
	GameValue OriginX,
	GameValue OriginY,
	GameValue CursorWidth,
	GameValue CursorHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Behavior::WidgetSetBounds(Runtime, Self, OriginX, OriginY, CursorWidth, CursorHeight);
	Runtime.Field(Self, FieldId::CursorFlashOffset) = 9;
}

void CursorFlashLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CursorFlashOffset) > 0)
	{
		Runtime.Field(Self, FieldId::CursorFlashOffset) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::CursorFlashOffset), 3);
		return;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void PanelChoicesLogic::AddEquipmentSlot(Engine& Runtime, GameValue Self, GameValue SlotIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PanelChoicesSlotSize) = SlotIndex;
	const GameValue SlotSize = Runtime.Field(Self, FieldId::PanelChoicesSlotSize);
	GameValue OccupiedSlots = IntMath::Multiply(SlotSize, Runtime.Field(Self, FieldId::PanelChoicesColumns));

	if (Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots) != 0)
	{
		for (GameValue EquipmentSlotIndex = 0;
			EquipmentSlotIndex < Runtime.Length(Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots));
			EquipmentSlotIndex = IntMath::Add(EquipmentSlotIndex, 1))
		{
			if (OccupiedSlots >= Runtime.Length(Runtime.Field(Self, FieldId::PanelChoicesSlots)))
			{
				const GameValue EquipmentSlotEntry =
					Runtime.At(Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots), EquipmentSlotIndex);
				EquipmentSlotLogic::SetEquipment(
					Runtime, EquipmentSlotEntry, Runtime.Static(Kind::Equipment, Shared::EmptyEquipmentSlot));
			}
			else
			{
				const GameValue EquipmentSlotEntry =
					Runtime.At(Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots), EquipmentSlotIndex);
				const GameValue Slot = Runtime.At(Runtime.Field(Self, FieldId::PanelChoicesSlots), OccupiedSlots);
				Runtime.Check(Slot, Kind::Equipment);
				EquipmentSlotLogic::SetEquipment(Runtime, EquipmentSlotEntry, Slot);
			}

			OccupiedSlots = IntMath::Add(OccupiedSlots, 1);
		}

		return;
	}

	Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots) =
		Runtime.Array(Kind::ArrayOfObject, Runtime.Field(Self, FieldId::PanelChoicesColumns));

	for (GameValue EquipmentSlotIndex2 = 0;
		EquipmentSlotIndex2 < Runtime.Length(Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots));
		EquipmentSlotIndex2 = IntMath::Add(EquipmentSlotIndex2, 1))
	{
		if (OccupiedSlots >= Runtime.Length(Runtime.Field(Self, FieldId::PanelChoicesSlots)))
		{
			const GameValue EquipmentSlots = Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots);
			const GameValue EquipmentSlot = Runtime.New(Kind::EquipmentSlot);
			EquipmentSlotLogic::BuildEquipmentSlot(
				Runtime, EquipmentSlot, Runtime.Static(Kind::Equipment, Shared::EmptyEquipmentSlot));
			Runtime.At(EquipmentSlots, EquipmentSlotIndex2) = EquipmentSlot;
		}
		else
		{
			const GameValue EquipmentSlots = Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots);
			const GameValue EquipmentSlot = Runtime.New(Kind::EquipmentSlot);
			const GameValue Slot = Runtime.At(Runtime.Field(Self, FieldId::PanelChoicesSlots), OccupiedSlots);
			Runtime.Check(Slot, Kind::Equipment);
			EquipmentSlotLogic::BuildEquipmentSlot(Runtime, EquipmentSlot, Slot);
			Runtime.At(EquipmentSlots, EquipmentSlotIndex2) = EquipmentSlot;
		}

		const GameValue EquipmentSlotEntry =
			Runtime.At(Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots), EquipmentSlotIndex2);
		const GameValue NextSlotIndex = IntMath::Add(EquipmentSlotIndex2, 1);
		WidgetLogic::MoveTo(Runtime,
			EquipmentSlotEntry,
			LayoutRules::PanelChoicesAddEquipmentSlotMoveToTargetX,
			IntMath::Multiply(NextSlotIndex, Runtime.Field(Self, FieldId::PanelChoicesRows)));
		Behavior::WidgetGroupAddChild(
			Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots), EquipmentSlotIndex2));
		OccupiedSlots = IntMath::Add(OccupiedSlots, 1);
	}
}

void PanelChoicesLogic::BuildPanelChoices(
	Engine& Runtime, GameValue Self, GameValue Panel, GameValue Vector, GameValue PanelWidth, GameValue PanelHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceListLogic::BuildChoiceList(Runtime, Self);
	Runtime.Field(Self, FieldId::PanelChoicesSlotSize) = -1;
	Behavior::WidgetSetBounds(Runtime, Self, 0, 0, PanelWidth, PanelHeight);
	Runtime.Field(Self, FieldId::PanelChoicesPanel) = Panel;
	Runtime.Field(Self, FieldId::PanelChoicesColumns) = 9;
	Runtime.Field(Self, FieldId::PanelChoicesRows) =
		Runtime.Divide(PanelHeight, IntMath::Add(Runtime.Field(Self, FieldId::PanelChoicesColumns), 1));
	const GameValue SelectionBorder = Runtime.New(Kind::SelectionBorder);
	SelectionBorderLogic::BuildSelectionBorder(Runtime,
		SelectionBorder,
		LayoutRules::PanelChoicesBuildSelectionBorderOriginX,
		IntMath::Subtract(Runtime.Field(Self, FieldId::PanelChoicesRows), 12),
		PanelWidth,
		24);
	Runtime.Field(Self, FieldId::PanelChoicesSelectionBorder) = SelectionBorder;
	PanelChoicesLogic::SetOptions(Runtime, Self, Vector);
}

void PanelChoicesLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	if (Behavior::WidgetIsEnabled(Runtime, Self) == 0)
	{
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, Palette::DarkRed);
	const GameValue SelectedRow = IntMath::Add(ChoiceListLogic::SelectedIndex(Runtime, Self), 1);
	const GameValue ScaledSum = IntMath::Multiply(SelectedRow, Runtime.Field(Self, FieldId::PanelChoicesRows));
	const GameValue AdjustedScreenY =
		IntMath::Subtract(IntMath::Add(ScreenY, ScaledSum), LayoutRules::PanelChoicesDrawContentScreenYInset);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		ScreenX,
		AdjustedScreenY,
		WidgetLogic::Width(Runtime, Self),
		LayoutRules::PanelChoicesFillHeight);
	const GameValue SelectionBorder = Runtime.Field(Self, FieldId::PanelChoicesSelectionBorder);
	WidgetLogic::MoveTo(Runtime,
		SelectionBorder,
		ScreenX,
		IntMath::Subtract(IntMath::Add(ScreenY, ScaledSum), LayoutRules::PanelChoicesDrawContentScreenYInsetStep2));
	SelectionBorderLogic::Draw(Runtime, Runtime.Field(Self, FieldId::PanelChoicesSelectionBorder), Context);
}

GameValue PanelChoicesLogic::SelectedEquipment(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue EquipmentSlots = Runtime.Field(Self, FieldId::PanelChoicesEquipmentSlots);
	return EquipmentSlotLogic::GetEquipment(
		Runtime, Runtime.At(EquipmentSlots, ChoiceListLogic::SelectedIndex(Runtime, Self)));
}

void PanelChoicesLogic::SelectionChanged(
	Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelOnSelection(Runtime, Runtime.Field(Self, FieldId::PanelChoicesPanel), Self, CurrentSelection);
}

void PanelChoicesLogic::SelectNext(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::PanelChoicesSlotSize) <= 0)
	{
		return;
	}

	PanelChoicesLogic::AddEquipmentSlot(
		Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::PanelChoicesSlotSize), 1));
	const GameValue Panel = Runtime.Field(Self, FieldId::PanelChoicesPanel);
	Behavior::PanelOnSelection(Runtime, Panel, Self, ChoiceListLogic::SelectedIndex(Runtime, Self));
}

void PanelChoicesLogic::SelectPrevious(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SlotSize = Runtime.Field(Self, FieldId::PanelChoicesSlotSize);

	if (SlotSize >= IntMath::Subtract(Runtime.Field(Self, FieldId::PanelChoicesCurrentSlot), 1))
	{
		return;
	}

	PanelChoicesLogic::AddEquipmentSlot(
		Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::PanelChoicesSlotSize), 1));
	const GameValue Panel = Runtime.Field(Self, FieldId::PanelChoicesPanel);
	Behavior::PanelOnSelection(Runtime, Panel, Self, ChoiceListLogic::SelectedIndex(Runtime, Self));
}

void PanelChoicesLogic::SetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::SetEnabled(Runtime, Self, Enabled);

	if (Enabled != 0)
	{
		ChoiceListLogic::SelectIndex(Runtime, Self, 0);
		Behavior::PanelOnSelection(Runtime, Runtime.Field(Self, FieldId::PanelChoicesPanel), Self, 0);
		return;
	}

	ChoiceListLogic::SelectIndex(Runtime, Self, -1);
}

void PanelChoicesLogic::SetOptions(Engine& Runtime, GameValue Self, GameValue Vector)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PanelChoicesSlots) = Vector;
	const GameValue VectorSize = Runtime.Length(Vector);
	const GameValue ScaledVectorSize = Runtime.Divide(VectorSize, Runtime.Field(Self, FieldId::PanelChoicesColumns));
	const GameValue VectorSize2 = Runtime.Length(Vector);
	const GameValue HasPartialRow =
		Runtime.Remainder(VectorSize2, Runtime.Field(Self, FieldId::PanelChoicesColumns)) != 0;
	Runtime.Field(Self, FieldId::PanelChoicesCurrentSlot) = IntMath::Add(ScaledVectorSize, HasPartialRow);
	PanelChoicesLogic::AddEquipmentSlot(Runtime, Self, 0);
	ChoiceListLogic::SelectIndex(Runtime, Self, 0);
}

void PanelIconsLogic::BuildPanelIcons(Engine& Runtime, GameValue Self, GameValue IconOffset)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::PanelIconsIconOffset) = IconOffset;
	Runtime.Field(Self, FieldId::PanelIconsIconIndex) = Runtime.Divide(IntMath::Subtract(IconOffset, 48), 32);
}

void PanelIconsLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 0; Index < Runtime.Field(Self, FieldId::PanelIconsIconIndex); Index = IntMath::Add(Index, 1))
	{
		const GameValue AdjustedX =
			IntMath::Add(IntMath::Add(X, IntMath::ShiftLeft(Index, 5)), LayoutRules::PanelIconsDrawContentXOffset);
		Behavior::DrawingContextDrawRegion(Runtime,
			Context,
			Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsTitle),
			24,
			0,
			LayoutRules::PanelIconsDrawContentDrawRegionWidth,
			LayoutRules::PanelIconsDrawContentDrawRegionHeight,
			0,
			AdjustedX,
			Y,
			0);
	}

	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsTitle),
		0,
		0,
		LayoutRules::PanelIconsDrawContentDrawRegionWidthStep2,
		LayoutRules::PanelIconsDrawContentDrawRegionHeight,
		0,
		X,
		Y,
		0);
	const GameValue Title = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsTitle);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Title,
		56,
		0,
		LayoutRules::PanelIconsDrawContentDrawRegionWidthStep2,
		LayoutRules::PanelIconsDrawContentDrawRegionHeight,
		0,
		IntMath::Add(X, Runtime.Field(Self, FieldId::PanelIconsIconOffset)),
		Y,
		24);
}

void SkillActionsLogic::BuildSkillActions(Engine& Runtime,
	GameValue Self,
	GameValue Panel,
	GameValue StringList,
	GameValue OriginX,
	GameValue OriginY,
	GameValue HeroSkill)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MenuLeft = IntMath::Add(OriginX, LayoutRules::SkillActionsBuildOriginXOffset);
	const GameValue AdjustedValue = IntMath::Add(OriginY, LayoutRules::SkillActionsBuildValueOffset);
	const GameValue Count = Runtime.Length(StringList);
	ChoiceMenuLogic::BuildPositionedMenu(Runtime,
		Self,
		Panel,
		StringList,
		MenuLeft,
		AdjustedValue,
		LayoutRules::SkillActionsBuildPositionedMenuMenuWidth,
		IntMath::Add(
			IntMath::Multiply(Count,
				IntMath::Add(Runtime.FontHeight(Runtime.Static(Kind::GameFonts, Shared::GameFontsDefaultFont)), 1)),
			LayoutRules::SkillActionsBuildHeightOffset));
	Runtime.Field(Self, FieldId::SkillActionsHeroSkill) = HeroSkill;
	const GameValue AbsoluteX = WidgetLogic::AbsoluteX(Runtime, Self);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime, GameLoopLogic::Instance(Runtime));

	if (AbsoluteX >= IntMath::Subtract(ScreenWidth, WidgetLogic::Width(Runtime, Self)))
	{
		WidgetLogic::MoveBy(Runtime, Self, IntMath::Subtract(0, WidgetLogic::Width(Runtime, Self)), 0);
	}

	const GameValue AbsoluteY = WidgetLogic::AbsoluteY(Runtime, Self);
	const GameValue ScreenHeight = GameLoopLogic::ScreenHeight(Runtime, GameLoopLogic::Instance(Runtime));

	if (AbsoluteY < IntMath::Subtract(ScreenHeight, WidgetLogic::Height(Runtime, Self)))
	{
		return;
	}

	WidgetLogic::MoveBy(Runtime, Self, 0, IntMath::Subtract(0, WidgetLogic::Height(Runtime, Self)));
}

void SkillActionsLogic::HandleSkillChoice(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.TextEquals(Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine1)) != 0)
	{
		const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
		const GameValue BackPanel = Runtime.New(Kind::BackPanel);
		BackPanelLogic::BuildBackPanel(Runtime, BackPanel, Runtime.Field(Self, FieldId::SkillActionsHeroSkill));
		Behavior::WidgetGroupAddChild(Runtime, ParentScene, BackPanel);
	}
	else
	{
		if (Runtime.TextEquals(Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine2)) == 0)
		{
			if (Runtime.TextEquals(Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine3)) != 0)
			{
				if (HeroSkillLogic::GetLevel(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill)) <
					CombatRules::LearnedSkillCap)
				{
					if (HeroStatsLogic::GetSkillPoints(Runtime, SaveGameLogic::CurrentHero(Runtime)) > 0)
					{
						const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
						HeroStatsLogic::SetSkillPoints(Runtime,
							CurrentHero,
							IntMath::Subtract(
								HeroStatsLogic::GetSkillPoints(Runtime, SaveGameLogic::CurrentHero(Runtime)), 1));
						HeroSkillLogic::Upgrade(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill));
						HeroStatsLogic::Recalculate(Runtime, SaveGameLogic::CurrentHero(Runtime));
					}
					else
					{
						const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
						const GameValue Notification = Runtime.New(Kind::Notification);
						NotificationLogic::ShowMessage(
							Runtime, Notification, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine4));
						Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
					}
				}
				else
				{
					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue Notification = Runtime.New(Kind::Notification);
					const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

					const GameValue Builder =
						Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine5));
					NotificationLogic::ShowMessage(Runtime,
						Notification,
						Runtime.FinishText(Runtime.AppendText(Builder,
							HeroSkillLogic::Name(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill)))));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
				}
			}
			else
			{
				if (Runtime.TextEquals(Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine6)) != 0)
				{
					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue SkillActions = Runtime.New(Kind::SkillActions);
					const GameValue OwnerPanel = ChoiceMenuLogic::OwnerPanel(Runtime, Self);
					const GameValue Choices = Runtime.Static(Kind::SkillActions, Shared::SkillActionsChoices);
					const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
					const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
					SkillActionsLogic::BuildSkillActions(Runtime,
						SkillActions,
						OwnerPanel,
						Choices,
						ScreenX,
						ScreenY,
						Runtime.Field(Self, FieldId::SkillActionsHeroSkill));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, SkillActions);
				}
				else
				{
					if (Runtime.TextEquals(Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine7)) != 0)
					{
						SaveGameLogic::UpdateSkill(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill));

						if (HeroActorLogic::CurrentHero(Runtime) != 0)
						{
							const GameValue CurrentHero = HeroActorLogic::CurrentHero(Runtime);
							Behavior::HeroActorRefreshSkill(
								Runtime, CurrentHero, Runtime.Field(Self, FieldId::SkillActionsHeroSkill));
						}
					}
					else
					{
						if (Runtime.TextEquals(Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine8)) != 0)
						{
							SaveGameLogic::SetShortcut(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill), 0);
						}
						else
						{
							if (Runtime.TextEquals(
									Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine9)) != 0)
							{
								SaveGameLogic::SetShortcut(
									Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill), 1);
							}
							else
							{
								if (Runtime.TextEquals(
										Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine10)) != 0)
								{
									SaveGameLogic::SetShortcut(
										Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill), 2);
								}
								else
								{
									if (Runtime.TextEquals(
											Text, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine11)) != 0)
									{
										SaveGameLogic::SetShortcut(
											Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill), 3);
									}
								}
							}
						}
					}
				}
			}
		}
		else
		{
			if (HeroStatsLogic::GetSkillPoints(Runtime, SaveGameLogic::CurrentHero(Runtime)) <= 0)
			{
				const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
				const GameValue Notification = Runtime.New(Kind::Notification);
				NotificationLogic::ShowMessage(
					Runtime, Notification, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine4));
				Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
			}
			else
			{
				const GameValue RequiredLevel =
					HeroSkillLogic::RequiredLevel(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill));

				if (HeroStatsLogic::Level(Runtime, SaveGameLogic::CurrentHero(Runtime)) < RequiredLevel)
				{
					const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
					const GameValue Notification = Runtime.New(Kind::Notification);
					NotificationLogic::ShowMessage(
						Runtime, Notification, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine12));
					Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
				}
				else
				{
					const GameValue Prerequisite =
						HeroSkillLogic::Prerequisite(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill));

					if (Prerequisite != -1)
					{
						const GameValue SkillValues = Runtime.Static(Kind::HeroSkill, Shared::HeroSkillSkillValues);
						const GameValue Level = HeroSkillLogic::GetLevel(Runtime,
							SaveGameLogic::ReadSlotSkill(Runtime,
								IntMath::Subtract(Prerequisite,
									Runtime.At(SkillValues,
										HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime))))));

						if (Level < HeroSkillLogic::PrerequisiteLevel(
										Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill)))
						{
							const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
							const GameValue Notification = Runtime.New(Kind::Notification);
							NotificationLogic::ShowMessage(
								Runtime, Notification, Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine13));
							Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
						}
						else
						{
							if (HeroSkillLogic::GetLevel(
									Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill)) == 0)
							{
								const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
								HeroStatsLogic::SetSkillPoints(Runtime,
									CurrentHero,
									IntMath::Subtract(
										HeroStatsLogic::GetSkillPoints(Runtime, SaveGameLogic::CurrentHero(Runtime)),
										1));
								HeroSkillLogic::Upgrade(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill));

								if (HeroSkillLogic::HasShortcutFlag(
										Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill)) != 0)
								{
									GameValue Index = 0;

									while (Index < 4)
									{
										if (HeroSkillLogic::GetSkillIndex(
												Runtime, SaveGameLogic::ReadSkill(Runtime, Index)) < 0)
										{
											SaveGameLogic::SetShortcut(
												Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill), Index);
											break;
										}
										else
										{
											Index = IntMath::Add(Index, 1);
										}
									}
								}
							}
						}
					}
					else
					{
						if (HeroSkillLogic::GetLevel(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill)) == 0)
						{
							const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
							HeroStatsLogic::SetSkillPoints(Runtime,
								CurrentHero,
								IntMath::Subtract(
									HeroStatsLogic::GetSkillPoints(Runtime, SaveGameLogic::CurrentHero(Runtime)), 1));
							HeroSkillLogic::Upgrade(Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill));

							if (HeroSkillLogic::HasShortcutFlag(
									Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill)) != 0)
							{
								GameValue Index = 0;

								while (Index < 4)
								{
									if (HeroSkillLogic::GetSkillIndex(
											Runtime, SaveGameLogic::ReadSkill(Runtime, Index)) < 0)
									{
										SaveGameLogic::SetShortcut(
											Runtime, Runtime.Field(Self, FieldId::SkillActionsHeroSkill), Index);
										break;
									}
									else
									{
										Index = IntMath::Add(Index, 1);
									}
								}
							}
						}
					}
				}
			}
		}
	}

	ChoiceMenuLogic::Activate(Runtime, Self, Text);
	ChoiceMenuLogic::Dismiss(Runtime, Self);
}

void SkillActionsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SkillActions, __FUNCTION__);

	const GameValue Choices = Runtime.Array(Kind::ArrayOfObject, 5);
	Runtime.Fill(Choices,
		0,
		{Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine8),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine9),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine10),
			Runtime.Intern(GameText::SkillActionsHandleSkillChoiceLine11),
			Runtime.Intern(GameText::RankHistoryOnAttachLine4)});
	Runtime.Static(Kind::SkillActions, Shared::SkillActionsChoices) = Choices;
}

void StatPainterLogic::BuildStatPainter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void StatPainterLogic::DrawContent(Engine& Runtime, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Kind::StatPainter, __FUNCTION__);

	const GameValue NextGlyphIndex = IntMath::Add(Runtime.Static(Kind::StatPainter, Shared::StatPainterGlyphWidth), 1);
	Runtime.Static(Kind::StatPainter, Shared::StatPainterGlyphWidth) = Runtime.Remainder(
		NextGlyphIndex, Runtime.Length(Runtime.Static(Kind::StatPainter, Shared::StatPainterGlyphOrder)));
	const GameValue Notification = Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsNotification);
	const GameValue GlyphOrder = Runtime.Static(Kind::StatPainter, Shared::StatPainterGlyphOrder);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Notification,
		X,
		IntMath::Add(Y, Runtime.At(GlyphOrder, Runtime.Static(Kind::StatPainter, Shared::StatPainterGlyphWidth))),
		33);
}

void StatPainterLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StatPainter, __FUNCTION__);

	Runtime.Static(Kind::StatPainter, Shared::StatPainterGlyphOrder) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::StatPainterGlyphOrder);
}

void AttributeWidgetLogic::BuildAttributeWidget(Engine& Runtime, GameValue Self, GameValue OriginX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, Self, OriginX, LayoutRules::AttributeWidgetBuildMoveToTargetY);
}

void AttributeWidgetLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index =
		IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::AttributeWidgetDrawScreenXInset);
	GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	for (GameValue GlyphIndex = 0;
		GlyphIndex < Runtime.Length(Runtime.Static(Kind::AttributeWidget, Shared::AttributeWidgetGlyphs));
		GlyphIndex = IntMath::Add(GlyphIndex, 1))
	{
		for (GameValue Index3 = 0;
			Index3 < Runtime.Length(
						 Runtime.At(Runtime.Static(Kind::AttributeWidget, Shared::AttributeWidgetGlyphs), GlyphIndex));
			Index3 = IntMath::Add(Index3, 1))
		{
			StatSymbolsLogic::DrawStatSymbol(Runtime,
				Context,
				Runtime.At(Runtime.At(Runtime.Static(Kind::AttributeWidget, Shared::AttributeWidgetGlyphs), GlyphIndex),
					Index3),
				Index,
				ScreenY);
			Index = IntMath::Add(Index, 15);
		}

		Index = IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::AttributeWidgetDrawScreenXInset);
		ScreenY = IntMath::Add(ScreenY, LayoutRules::AttributeWidgetDrawScreenYOffset);
	}
}

void AttributeWidgetLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AttributeWidget, __FUNCTION__);

	const GameValue Glyphs = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.At(Glyphs, 0) = Runtime.CopyRow(Kind::ArrayOfByte, GameTables::AttributeWidgetGlyphs);
	Runtime.Static(Kind::AttributeWidget, Shared::AttributeWidgetGlyphs) = Glyphs;
}
