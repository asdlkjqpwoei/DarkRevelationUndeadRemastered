#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void BattleHotbarLogic::BuildBattleHotbar(
	Engine& Runtime, GameValue Self, GameValue IncomingCombat, GameValue IncomingEnemyActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::BattleHotbarTarget) = 0;
	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetBattleBottomBackgroundPng)));
	Runtime.Field(Self, FieldId::BattleHotbarPicture) = Picture;
	const GameValue HealthBar = Runtime.New(Kind::HealthBar);
	HealthBarLogic::BuildHealthBar(Runtime, HealthBar, Self);
	Runtime.Field(Self, FieldId::BattleHotbarHealthBar) = HealthBar;
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::BattleHotbarPicture));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::BattleHotbarHealthBar));
}

void BattleHotbarLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::Draw(Runtime, Self, Context);
	Runtime.Field(Self, FieldId::BattleHotbarDrawing) = 0;
}

void BattleHotbarLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::BattleHotbarVisibleTicks) =
		std::max<GameValue>(0, IntMath::Subtract(Runtime.Field(Self, FieldId::BattleHotbarVisibleTicks), 1));
}

GameValue BattleHotbarLogic::GetEnemy(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleHotbarTarget);
}

GameValue BattleHotbarLogic::GetHotbarImage(Engine& Runtime, GameValue BattleHotbar)
{
	Frame Scope(Runtime, Kind::BattleHotbar, __FUNCTION__);

	return Runtime.Field(BattleHotbar, FieldId::BattleHotbarHotbarImage);
}

GameValue BattleHotbarLogic::GetIconRows(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::BattleHotbar, __FUNCTION__);

	return Runtime.Static(Kind::BattleHotbar, Shared::BattleHotbarIconRows);
}

GameValue BattleHotbarLogic::GetSlotValues(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::BattleHotbar, __FUNCTION__);

	return Runtime.Static(Kind::BattleHotbar, Shared::BattleHotbarSlotValues);
}

void BattleHotbarLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::BattleHotbar, __FUNCTION__);

	const GameValue IconRows = Runtime.Array(Kind::ArrayOfObject, 12);
	Runtime.FillRows(IconRows, 0, Kind::ArrayOfByte, GameTables::BattleHotbarIconRows);
	Runtime.Static(Kind::BattleHotbar, Shared::BattleHotbarIconRows) = IconRows;
	Runtime.Static(Kind::BattleHotbar, Shared::BattleHotbarSlotValues) =
		Runtime.CopyRow(Kind::ArrayOfInt, GameTables::BattleHotbarSlotValues);
}

bool BattleHotbarLogic::IsDrawEnabled(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WidgetLogic::IsDrawEnabled(Runtime, Self) == 0)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::BattleHotbarTarget) == 0)
	{
		return false;
	}

	if (Behavior::WidgetIsVisible(Runtime, Runtime.Field(Self, FieldId::BattleHotbarTarget)) == 0)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::BattleHotbarVisibleTicks) > 0;
}

GameValue BattleHotbarLogic::ScreenY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenY = WidgetLogic::ScreenY(Runtime, Self);
	const GameValue Drawing = Runtime.Field(Self, FieldId::BattleHotbarDrawing) != 0;
	return IntMath::Add(ScreenY, Drawing);
}

void BattleHotbarLogic::ShowEnemy(Engine& Runtime, GameValue Self, GameValue EnemyActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Target = Runtime.Field(Self, FieldId::BattleHotbarTarget) != EnemyActor && EnemyActor != 0;
	Runtime.Field(Self, FieldId::BattleHotbarTarget) = EnemyActor;
	Runtime.Field(Self, FieldId::BattleHotbarVisibleTicks) = Timing::BattleHotbarShowEnemyVisibleTicks;
	Runtime.Field(Self, FieldId::BattleHotbarDrawing) = 1;

	if (Target == 0)
	{
		return;
	}

	if (EnemyActor == 0)
	{
		Runtime.Field(Self, FieldId::BattleHotbarHotbarImage) = 0;
		return;
	}

	Runtime.Field(Self, FieldId::BattleHotbarHotbarImage) = EnemyActorLogic::GetPortrait(Runtime, EnemyActor);
	HealthBarLogic::Refresh(Runtime, Runtime.Field(Self, FieldId::BattleHotbarHealthBar));
}

void BattleHudLogic::BuildBattleHud(Engine& Runtime, GameValue Self, GameValue IncomingCombat, GameValue HeroActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::BattleHudHeroActor) = HeroActor;
}

GameValue BattleHudLogic::GetHero(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleHudHeroActor);
}

GameValue BattleHudLogic::GetHudImage(Engine& Runtime, GameValue BattleHud)
{
	Frame Scope(Runtime, Kind::BattleHud, __FUNCTION__);

	return Runtime.Field(BattleHud, FieldId::BattleHudHudImage);
}

void BattleHudLogic::OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::OnAttach(Runtime, Self, WidgetGroup);
	Runtime.Field(Self, FieldId::BattleHudHudImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetBattleTopTexturePng));
	const GameValue LevelIndicator = Runtime.New(Kind::LevelIndicator);
	LevelIndicatorLogic::BuildLevelIndicator(Runtime,
		LevelIndicator,
		Self,
		HeroActorLogic::GetLevel(Runtime, Runtime.Field(Self, FieldId::BattleHudHeroActor)));
	Runtime.Field(Self, FieldId::BattleHudLevelIndicator) = LevelIndicator;
	const GameValue TargetMarker = Runtime.New(Kind::TargetMarker);
	TargetMarkerLogic::BuildTargetMarker(Runtime, TargetMarker, Self);
	Runtime.Field(Self, FieldId::BattleHudTargetMarker) = TargetMarker;
	const GameValue HeroMarker = Runtime.New(Kind::HeroMarker);
	HeroMarkerLogic::BuildHeroMarker(Runtime, HeroMarker, Self);
	Runtime.Field(Self, FieldId::BattleHudHeroMarker) = HeroMarker;
	const GameValue ExperienceBar = Runtime.New(Kind::ExperienceBar);
	ExperienceBarLogic::BuildExperienceBar(Runtime, ExperienceBar, Self);
	Runtime.Field(Self, FieldId::BattleHudExperienceBar) = ExperienceBar;
	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetBattleTopBackgroundPng)));
	Runtime.Field(Self, FieldId::BattleHudLeftPanel) = Picture;
	const GameValue RightPanel = Runtime.New(Kind::Picture);
	const GameValue LoadImageResource =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetHeroFacePng));
	PictureLogic::SetHorizontalCrop(Runtime,
		RightPanel,
		LoadImageResource,
		IntMath::Multiply(HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime)), 30),
		30,
		43);
	Runtime.Field(Self, FieldId::BattleHudRightPanel) = RightPanel;
	WidgetLogic::MoveTo(
		Runtime, Runtime.Field(Self, FieldId::BattleHudRightPanel), 0, LayoutRules::BattleHudOnAttachMoveToTargetY);
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::BattleHudRightPanel), 36);
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::BattleHudLevelIndicator));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::BattleHudTargetMarker));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::BattleHudHeroMarker));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::BattleHudLeftPanel));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::BattleHudExperienceBar));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::BattleHudRightPanel));
}

void BattleHudLogic::SetLevel(Engine& Runtime, GameValue Self, GameValue HeroLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LevelIndicatorLogic::SetLevel(Runtime, Runtime.Field(Self, FieldId::BattleHudLevelIndicator), HeroLevel);
}

void ComboDisplayLogic::BuildComboDisplay(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::ComboDisplayCombat) = Combat;
	const GameValue ShownHits = Runtime.Field(Self, FieldId::ComboDisplayShownHits);
	const GameValue GaugeLeft = Runtime.New(Kind::GaugeLeft);
	GaugeLeftLogic::BuildGaugeLeft(
		Runtime, GaugeLeft, Runtime.NumberText(ShownHits), LayoutRules::ComboDisplayBuildGaugeLeftOriginX, 0, 0);
	Runtime.Field(Self, FieldId::ComboDisplayGaugeSegment) = GaugeLeft;
	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::PlaceCroppedBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetLianjiImg)),
		0,
		0,
		43,
		23,
		LayoutRules::ComboDisplayBuildPlaceCroppedBitmapOriginX,
		LayoutRules::ComboDisplayBuildPlaceCroppedBitmapOriginY);
	Behavior::WidgetGroupAddChild(Runtime, Self, Picture);
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::ComboDisplayGaugeSegment));
}

void ComboDisplayLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((CombatLogic::IsFadeActive(Runtime, Runtime.Field(Self, FieldId::ComboDisplayCombat)) != 0) &&
		(Runtime.Is(Runtime.Field(Self, FieldId::ComboDisplayCombat), Kind::Dungeon) != 0))
	{
		const GameValue Digits = Runtime.Static(Kind::ComboDisplay, Shared::ComboDisplayDigits);
		DrawingContextLogic::SetColor(
			Runtime, Context, Runtime.At(Digits, Runtime.Field(Self, FieldId::ComboDisplayColorIndex)));
		const GameValue Text = Runtime.Intern(GameText::ComboDisplayDrawLine1);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
		DrawingContextLogic::DrawString(Runtime, Context, Text, ScreenX, Behavior::WidgetScreenY(Runtime, Self), 40);
		const GameValue NextColorIndex = IntMath::Add(Runtime.Field(Self, FieldId::ComboDisplayColorIndex), 1);
		Runtime.Field(Self, FieldId::ComboDisplayColorIndex) = Runtime.Remainder(
			NextColorIndex, Runtime.Length(Runtime.Static(Kind::ComboDisplay, Shared::ComboDisplayDigits)));
		return;
	}

	if (Runtime.Field(Self, FieldId::ComboDisplayWindowTicks) <= 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::ComboDisplayShownHits) > 1)
	{
		WidgetGroupLogic::Draw(Runtime, Self, Context);
	}

	Runtime.Field(Self, FieldId::ComboDisplayWindowTicks) =
		IntMath::Subtract(Runtime.Field(Self, FieldId::ComboDisplayWindowTicks), 1);
}

void ComboDisplayLogic::Increment(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::ComboDisplayWindowTicks) <= 0)
	{
		ComboDisplayLogic::SetCombo(Runtime, Self, 1);
		Runtime.Field(Self, FieldId::ComboDisplayShownHits) = 1;
		const GameValue GaugeSegment = Runtime.Field(Self, FieldId::ComboDisplayGaugeSegment);
		GaugeSegmentLogic::SetDigits(Runtime, GaugeSegment, Runtime.Intern(GameText::OneDigit));
	}
	else
	{
		ComboDisplayLogic::SetCombo(
			Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::ComboDisplayTotalHits), 1));
	}

	Runtime.Field(Self, FieldId::ComboDisplayWindowTicks) = Timing::ComboWindowTicks;
}

void ComboDisplayLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ComboDisplay, __FUNCTION__);

	const GameValue Digits = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.WriteRow(Digits, 0, GameTables::ComboDisplayDigits);
	Runtime.Static(Kind::ComboDisplay, Shared::ComboDisplayDigits) = Digits;
}

void ComboDisplayLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (GaugeSegmentLogic::GetFill(Runtime, Runtime.Field(Self, FieldId::ComboDisplayGaugeSegment)) == 1)
	{
		const GameValue ShownHits = Runtime.Field(Self, FieldId::ComboDisplayShownHits);

		if (ShownHits >= Runtime.Field(Self, FieldId::ComboDisplayTotalHits))
		{
			return;
		}

		Runtime.Field(Self, FieldId::ComboDisplayShownHits) =
			IntMath::Add(Runtime.Field(Self, FieldId::ComboDisplayShownHits), 1);
		const GameValue GaugeSegment = Runtime.Field(Self, FieldId::ComboDisplayGaugeSegment);
		GaugeSegmentLogic::SetDigits(
			Runtime, GaugeSegment, Runtime.NumberText(Runtime.Field(Self, FieldId::ComboDisplayShownHits)));
		GaugeSegmentLogic::SetFill(Runtime, Runtime.Field(Self, FieldId::ComboDisplayGaugeSegment), 0);
		return;
	}

	GaugeSegmentLogic::SetFill(Runtime, Runtime.Field(Self, FieldId::ComboDisplayGaugeSegment), 1);
}

void ComboDisplayLogic::SetCombo(Engine& Runtime, GameValue Self, GameValue ComboCount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::ComboDisplayTotalHits) = ComboCount;
	const GameValue Combat = Runtime.Field(Self, FieldId::ComboDisplayCombat);
	CombatLogic::RecordCombo(Runtime, Combat, Runtime.Field(Self, FieldId::ComboDisplayTotalHits));
}

void DirectionPromptLogic::BuildDirectionPrompt(Engine& Runtime, GameValue Self, GameValue HeroActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, Self, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetJtjlXma)));
	AnimationClipLogic::LoadSheets(Runtime, AnimatedSpriteLogic::GetClip(Runtime, Self));
	Runtime.Field(Self, FieldId::DirectionPromptHero) = HeroActor;
}

void DirectionPromptLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::DirectionPromptHiddenTicks) > 0)
	{
		return;
	}

	const std::array<GameValue, 6> Prompts = {Runtime.Intern(GameText::DirectionPromptDrawLine1),
		Runtime.Intern(GameText::DirectionPromptDrawLine2),
		Runtime.Intern(GameText::DirectionPromptDrawLine3),
		Runtime.Intern(GameText::DirectionPromptDrawLine4),
		Runtime.Intern(GameText::DirectionPromptDrawLine5),
		Runtime.Intern(GameText::DirectionPromptDrawLine6)};
	const GameValue Step = Runtime.Field(Self, FieldId::AnimatedSpriteAction);

	if (Step >= 0 && Step < GameValue(Prompts.size()))
	{
		const GameValue X = Behavior::WidgetScreenX(Runtime, Self);
		const GameValue Y = Behavior::WidgetScreenY(Runtime, Self);
		Scope.FollowWidget(Self, Context, std::clamp<GameValue>(X, 43, 197), Y, Step);
		DrawingContextLogic::DrawStyledText(
			Runtime, Context, Prompts[Step], std::clamp<GameValue>(X, 43, 197), Y, 17, 0, 0xffdc72);
	}
}

void DirectionPromptLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::Tick(Runtime, Self);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::DirectionPromptHero));
	WidgetLogic::MoveTo(Runtime,
		Self,
		ScreenX,
		IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::DirectionPromptHero)),
			LayoutRules::DirectionPromptTickScreenYInset));
	Runtime.Field(Self, FieldId::DirectionPromptHiddenTicks) =
		std::max<GameValue>(0, IntMath::Subtract(Runtime.Field(Self, FieldId::DirectionPromptHiddenTicks), 1));
}

void ExperienceBarLogic::BuildExperienceBar(Engine& Runtime, GameValue Self, GameValue BattleHud)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::ExperienceBarBattleHud) = BattleHud;
	WidgetLogic::MoveTo(
		Runtime, Self, LayoutRules::ExperienceBarBuildMoveToTargetX, LayoutRules::ExperienceBarBuildMoveToTargetY);
	Runtime.Field(Self, FieldId::ExperienceBarBarImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetBattleTopExpPng));
}

void ExperienceBarLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Experience = HeroActorLogic::Experience(
		Runtime, BattleHudLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::ExperienceBarBattleHud)));
	const GameValue Scale = GameRandomLogic::Scale(Runtime,
		Experience,
		HeroActorLogic::ExperienceThreshold(
			Runtime, BattleHudLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::ExperienceBarBattleHud))),
		LayoutRules::HeroExperienceFillWidth);
	const GameValue Clip = DrawingContextLogic::GetClip(Runtime, Context, 0);
	DrawingContextLogic::SetClip(
		Runtime, Context, ScreenX, ScreenY, Scale, LayoutRules::ExperienceBarDrawSetClipHeight);
	DrawingContextLogic::DrawImage(
		Runtime, Context, Runtime.Field(Self, FieldId::ExperienceBarBarImage), ScreenX, ScreenY, 20);
	DrawingContextLogic::RestoreClip(Runtime, Context, Clip);
}

void FloatingLabelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Text = LabelLogic::GetText(Runtime, Self);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, ScreenY, Text);
	const GameValue TextColor = Runtime.Field(Self, FieldId::FloatingLabelTextColor);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text,
		ScreenX,
		ScreenY,
		17,
		TextColor,
		Runtime.Field(Self, FieldId::FloatingLabelOutlineColor));
}

void FloatingLabelLogic::ShowColoredFloatingText(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue OriginX,
	GameValue OriginY,
	GameValue TextOffset,
	GameValue TextColor,
	GameValue OutlineColor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	FloatingLabelLogic::ShowDefaultFloatingText(Runtime, Self, Text, OriginX, OriginY, TextOffset);
	Runtime.Field(Self, FieldId::FloatingLabelTextColor) = TextColor;
	Runtime.Field(Self, FieldId::FloatingLabelOutlineColor) = OutlineColor;
}

void FloatingLabelLogic::ShowDefaultFloatingText(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue OriginX, GameValue OriginY, GameValue TextOffset)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelLogic::SetPlainLabel(Runtime, Self, Text);
	Runtime.Field(Self, FieldId::FloatingLabelTextColor) = Palette::Copper;
	Runtime.Field(Self, FieldId::FloatingLabelOutlineColor) = Palette::Parchment;
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	Runtime.Field(Self, FieldId::FloatingLabelTextOffset) = TextOffset;
}

void FloatingLabelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::FloatingLabelTextOffset) > 0)
	{
		WidgetLogic::MoveBy(
			Runtime, Self, 0, IntMath::Subtract(0, Runtime.Field(Self, FieldId::FloatingLabelTextOffset)));
		Runtime.Field(Self, FieldId::FloatingLabelTextOffset) =
			IntMath::Subtract(Runtime.Field(Self, FieldId::FloatingLabelTextOffset), 1);
		return;
	}

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void HealthBarLogic::BuildHealthBar(Engine& Runtime, GameValue Self, GameValue BattleHotbar)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::HealthBarFillWidth) = 0;
	Runtime.Field(Self, FieldId::HealthBarBattleHotbar) = BattleHotbar;
	WidgetLogic::MoveTo(
		Runtime, Self, LayoutRules::HealthBarBuildMoveToTargetX, LayoutRules::HealthBarBuildMoveToTargetY);
	Runtime.Field(Self, FieldId::HealthBarBarImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetBattleBottomHpPng));
	Runtime.Field(Self, FieldId::HealthBarFillWidth) = AttackRules::HealthBarBuildFillWidth;
}

void HealthBarLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Health = Behavior::CombatantHealth(
		Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)));
	const GameValue MaxHealth = EnemyActorLogic::MaxHealth(
		Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)));
	const GameValue HealthFillWidth =
		int32_t(GameRandomLogic::ScaleLong(Runtime, Health, MaxHealth, LayoutRules::PlayerHealthFillWidth));

	if (Runtime.Field(Self, FieldId::HealthBarFillWidth) != HealthFillWidth)
	{
		if (Runtime.Field(Self, FieldId::HealthBarFillWidth) > HealthFillWidth)
		{
			Runtime.Field(Self, FieldId::HealthBarFillWidth) =
				IntMath::Subtract(Runtime.Field(Self, FieldId::HealthBarFillWidth), 1);
		}
		else
		{
			Runtime.Field(Self, FieldId::HealthBarFillWidth) = HealthFillWidth;
		}
	}

	DrawingContextLogic::SetColor(Runtime, Context, Palette::Brown);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		ScreenX,
		ScreenY,
		Runtime.Field(Self, FieldId::HealthBarFillWidth),
		LayoutRules::HealthBarFillHeight);
	const GameValue Clip = DrawingContextLogic::GetClip(Runtime, Context, 0);
	DrawingContextLogic::SetClip(
		Runtime, Context, ScreenX, ScreenY, HealthFillWidth, LayoutRules::HealthBarDrawSetClipHeight);
	DrawingContextLogic::DrawImage(
		Runtime, Context, Runtime.Field(Self, FieldId::HealthBarBarImage), ScreenX, ScreenY, 20);
	DrawingContextLogic::RestoreClip(Runtime, Context, Clip);
	const GameValue SlotValues = BattleHotbarLogic::GetSlotValues(Runtime);
	DrawingContextLogic::SetColor(Runtime,
		Context,
		Runtime.At(SlotValues,
			EnemyActorLogic::GetRank(
				Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)))));
	const GameValue DisplayName = EnemyActorLogic::DisplayName(
		Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)));
	const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::HealthBarDrawScreenXOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		DisplayName,
		AdjustedScreenX,
		IntMath::Add(ScreenY, LayoutRules::HealthBarDrawScreenYOffset),
		3);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::LevelShort));
	const GameValue Text = Runtime.FinishText(Runtime.AppendNumber(Builder,
		Behavior::CombatantGetLevel(
			Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)))));
	const GameValue AdjustedScreenX2 = IntMath::Add(ScreenX, LayoutRules::HealthBarDrawScreenXOffsetStep2);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text,
		AdjustedScreenX2,
		IntMath::Subtract(ScreenY, LayoutRules::HealthBarDrawScreenYInset),
		36);

	if (BattleHotbarLogic::GetHotbarImage(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)) == 0)
	{
		return;
	}

	const GameValue DefinitionIndex = EnemyActorLogic::DefinitionIndex(
		Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)));
	const GameValue AnimationVariant = EnemyActorLogic::GetAnimationVariant(
		Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)));
	const GameValue IconWidth = Runtime.At(Runtime.At(BattleHotbarLogic::GetIconRows(Runtime), DefinitionIndex), 0);
	const GameValue IconHeight = Runtime.At(Runtime.At(BattleHotbarLogic::GetIconRows(Runtime), DefinitionIndex), 1);
	const GameValue GlyphAdvance = IntMath::Subtract(0, IconHeight);
	DrawingContextLogic::SetClip(Runtime, Context, ScreenX, GlyphAdvance, IconWidth, IconHeight);
	const GameValue HotbarImage =
		BattleHotbarLogic::GetHotbarImage(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar));
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		HotbarImage,
		IntMath::Subtract(ScreenX, IntMath::Multiply(AnimationVariant, IconWidth)),
		GlyphAdvance,
		0);
	DrawingContextLogic::RestoreClip(Runtime, Context, Clip);
}

void HealthBarLogic::Refresh(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Health = Behavior::CombatantHealth(
		Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar)));
	const GameValue TargetHealthWidth = int32_t(GameRandomLogic::ScaleLong(Runtime,
		Health,
		EnemyActorLogic::MaxHealth(
			Runtime, BattleHotbarLogic::GetEnemy(Runtime, Runtime.Field(Self, FieldId::HealthBarBattleHotbar))),
		LayoutRules::TargetHealthFillWidth));
	Runtime.Field(Self, FieldId::HealthBarFillWidth) = TargetHealthWidth;
}

void HeroMarkerLogic::BuildHeroMarker(Engine& Runtime, GameValue Self, GameValue BattleHud)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::HeroMarkerBattleHud) = BattleHud;
	Runtime.Field(Self, FieldId::HeroMarkerOriginY) =
		HeroStatsLogic::HeroClass(Runtime, SaveGameLogic::CurrentHero(Runtime));
	WidgetLogic::MoveTo(
		Runtime, Self, LayoutRules::HeroMarkerBuildMoveToTargetX, LayoutRules::HeroMarkerBuildMoveToTargetY);
	Runtime.Field(Self, FieldId::HeroMarkerMarkerImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetUiHeroPointPng));
}

void HeroMarkerLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue Resource = HeroActorLogic::GetResource(
		Runtime, BattleHudLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::HeroMarkerBattleHud)));
	const GameValue ResourceCapacity = HeroActorLogic::ResourceCapacity(
		Runtime, BattleHudLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::HeroMarkerBattleHud)));
	const GameValue ResourceWidth =
		int32_t(GameRandomLogic::ScaleLong(Runtime, Resource, ResourceCapacity, LayoutRules::HeroResourceFillWidth));
	const GameValue Clip = DrawingContextLogic::GetClip(Runtime, Context, 0);
	DrawingContextLogic::SetClip(
		Runtime, Context, ScreenX, ScreenY, ResourceWidth, LayoutRules::HeroMarkerDrawSetClipHeight);
	const GameValue MarkerImage = Runtime.Field(Self, FieldId::HeroMarkerMarkerImage);
	const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, LayoutRules::HeroMarkerDrawScreenYInset);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		MarkerImage,
		ScreenX,
		IntMath::Subtract(AdjustedScreenY,
			IntMath::Multiply(
				Runtime.Field(Self, FieldId::HeroMarkerOriginY), LayoutRules::HeroMarkerDrawOriginYSpacing)),
		0);
	const GameValue HudImage = BattleHudLogic::GetHudImage(Runtime, Runtime.Field(Self, FieldId::HeroMarkerBattleHud));
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, LayoutRules::HeroMarkerDrawScreenXInset);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		HudImage,
		IntMath::Add(AdjustedScreenX, Runtime.Field(Self, FieldId::HeroMarkerFrameIndex)),
		ScreenY,
		20);
	const GameValue HudImage2 = BattleHudLogic::GetHudImage(Runtime, Runtime.Field(Self, FieldId::HeroMarkerBattleHud));
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		HudImage2,
		IntMath::Add(ScreenX, Runtime.Field(Self, FieldId::HeroMarkerFrameIndex)),
		ScreenY,
		20);
	DrawingContextLogic::RestoreClip(Runtime, Context, Clip);
}

void HeroMarkerLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::HeroMarkerFrameIndex) =
		Runtime.Remainder(IntMath::Add(Runtime.Field(Self, FieldId::HeroMarkerFrameIndex), 1), 64);
}

void LevelIndicatorLogic::BuildLevelIndicator(
	Engine& Runtime, GameValue Self, GameValue IncomingBattleHud, GameValue HeroLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, Self, LayoutRules::LevelIndicatorBuildMoveToTargetX, 0);
	Runtime.Field(Self, FieldId::LevelIndicatorLevelImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetUiLvPng));
	Runtime.Field(Self, FieldId::LevelIndicatorGaugeSegment) = GaugeSegmentLogic::BuildNumericGauge(
		Runtime, HeroLevel, 0, LayoutRules::LevelIndicatorBuildNumericGaugeOriginX, 0);
}

void LevelIndicatorLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	DrawingContextLogic::DrawImage(
		Runtime, Context, Runtime.Field(Self, FieldId::LevelIndicatorLevelImage), ScreenX, ScreenY, 20);
	GaugeSegmentLogic::Draw(Runtime, Runtime.Field(Self, FieldId::LevelIndicatorGaugeSegment), Context);
}

void LevelIndicatorLogic::SetLevel(Engine& Runtime, GameValue Self, GameValue HeroLevel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue GaugeSegment = Runtime.Field(Self, FieldId::LevelIndicatorGaugeSegment);
	GaugeSegmentLogic::SetDigits(Runtime, GaugeSegment, Runtime.NumberText(HeroLevel));
}

void LootMessageLogic::AddNotification(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DisplayTicks = Runtime.Field(Self, FieldId::LootMessageDisplayTicks);
	const GameValue DropRateBonus = HeroStatsLogic::GetDropRateBonus(Runtime, SaveGameLogic::CurrentHero(Runtime));
	Runtime.Field(Self, FieldId::LootMessageEquipment) =
		EquipmentLogic::RollEquipment(Runtime, DisplayTicks, DropRateBonus, SaveGameLogic::GetDifficulty(Runtime));

	if (SaveGameLogic::AddToBag(Runtime, Runtime.Field(Self, FieldId::LootMessageEquipment)) != 0)
	{
		const GameValue ParentScene = Behavior::WidgetParentScene(Runtime, Self);
		const GameValue Notification = Runtime.New(Kind::Notification);
		const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

		const GameValue Builder =
			Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::LootMessageAddNotificationLine1));
		NotificationLogic::ShowMessage(Runtime,
			Notification,
			Runtime.FinishText(Runtime.AppendText(
				Builder, EquipmentLogic::ItemName(Runtime, Runtime.Field(Self, FieldId::LootMessageEquipment)))));
		Behavior::WidgetGroupAddChild(Runtime, ParentScene, Notification);
		return;
	}

	const GameValue WidgetParentScene3 = Behavior::WidgetParentScene(Runtime, Self);
	const GameValue Notification2 = Runtime.New(Kind::Notification);
	NotificationLogic::ShowMessage(Runtime, Notification2, Runtime.Intern(GameText::LootLayerOnTickLine1));
	Behavior::WidgetGroupAddChild(Runtime, WidgetParentScene3, Notification2);
	const GameValue Combat = Runtime.Field(Self, FieldId::LootMessageCombat);
	const GameValue Position = WidgetLogic::GetPosition(
		Runtime, CombatLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::LootMessageCombat)), 0);
	Behavior::CombatPlaceDroppedItem(Runtime, Combat, Position, Runtime.Field(Self, FieldId::LootMessageEquipment));
}

void LootMessageLogic::BuildLootMessage(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue LabelX, GameValue DisplayTicks, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	WidgetLogic::MoveTo(Runtime, Self, LabelX, LayoutRules::LootMessageBuildMoveToTargetY);
	Runtime.Field(Self, FieldId::LootMessageDisplayTicks) = DisplayTicks;
	Runtime.Field(Self, FieldId::LootMessageIcon) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetBonusBoxPng));
	Runtime.Field(Self, FieldId::LootMessageShowItem) = Enabled;
	Runtime.Field(Self, FieldId::LootMessageCombat) = Combat;
}

bool LootMessageLogic::CheckEquipmentB(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::LootMessageEquipment) != 0;
}

GameValue LootMessageLogic::CreateBounds(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bounds = Runtime.New(Kind::Bounds);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, LootMessageLogic::MessageWidth(Runtime, Self));
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue AdjustedScreenY = IntMath::Subtract(ScreenY, LootMessageLogic::MessageHeight(Runtime, Self));
	const GameValue MessageWidth = IntMath::ShiftLeft(LootMessageLogic::MessageWidth(Runtime, Self), 1);
	BoundsLogic::InitializeBoundsState(Runtime,
		Bounds,
		AdjustedScreenX,
		AdjustedScreenY,
		MessageWidth,
		IntMath::ShiftLeft(LootMessageLogic::MessageHeight(Runtime, Self), 1));
	return Bounds;
}

void LootMessageLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Scope.FollowWidget(Self,
		Context,
		Behavior::WidgetScreenX(Runtime, Self),
		Behavior::WidgetScreenY(Runtime, Self),
		Runtime.Field(Self, FieldId::LootMessageEquipment));

	if (Runtime.Field(Self, FieldId::LootMessageEquipment) != 0)
	{
		const GameValue Equipment = Runtime.Field(Self, FieldId::LootMessageEquipment);
		const GameValue IconLeft =
			IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::LootMessageDrawScreenXInset);
		EquipmentLogic::DrawIcon(Runtime,
			Equipment,
			Context,
			IconLeft,
			IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Self), LayoutRules::LootMessageDrawScreenYInset));
		return;
	}

	const GameValue Icon = Runtime.Field(Self, FieldId::LootMessageIcon);
	const GameValue ShowItem = Runtime.Field(Self, FieldId::LootMessageShowItem) != 0 ? 33 : 0;
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	Behavior::DrawingContextDrawRegion(Runtime,
		Context,
		Icon,
		ShowItem,
		0,
		LayoutRules::LootMessageDrawDrawRegionWidth,
		LayoutRules::LootMessageDrawDrawRegionHeight,
		0,
		ScreenX,
		Behavior::WidgetScreenY(Runtime, Self),
		3);
}

GameValue LootMessageLogic::MessageHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::LootMessageEquipment) == 0)
	{
		return 13;
	}

	return 12;
}

GameValue LootMessageLogic::MessageWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::LootMessageEquipment) == 0)
	{
		return 18;
	}

	return 13;
}

void MapBannerLogic::BuildMapBanner(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::MapBannerMapName) = Runtime.Intern(L"");
	Runtime.Field(Self, FieldId::MapBannerBannerImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetWordMAP4Img));
}

void MapBannerLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::WidgetIsDrawEnabled(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue BannerImage = Runtime.Field(Self, FieldId::MapBannerBannerImage);
	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	Scope.FollowWidget(Self, Context, ScreenX, Behavior::WidgetScreenY(Runtime, Self), BannerImage);
	DrawingContextLogic::DrawImage(Runtime, Context, BannerImage, ScreenX, Behavior::WidgetScreenY(Runtime, Self), 3);
	DrawingContextLogic::SetColor(Runtime, Context, Palette::White);
	const GameValue MapName = Runtime.Field(Self, FieldId::MapBannerMapName);
	const GameValue BannerLeft =
		IntMath::Subtract(Behavior::WidgetScreenX(Runtime, Self), LayoutRules::MapBannerDrawScreenXInset);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		MapName,
		BannerLeft,
		IntMath::Subtract(Behavior::WidgetScreenY(Runtime, Self), LayoutRules::MapBannerDrawScreenYInset),
		3,
		Palette::Copper,
		Palette::Parchment);
}

void MapBannerLogic::SetMapName(Engine& Runtime, GameValue Self, GameValue NewMapName)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::MapBannerMapName) = NewMapName;
}

void PotionButtonLogic::BuildPotionButton(Engine& Runtime, GameValue Self, GameValue Combat, GameValue HeroActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetGroupLogic::InitializeWidgetGroupState(Runtime, Self);
	Runtime.Field(Self, FieldId::PotionButtonCombat) = Combat;
	Runtime.Field(Self, FieldId::PotionButtonHeroActor) = HeroActor;
	Runtime.Field(Self, FieldId::PotionButtonItemCounts) = Runtime.Array(Kind::ArrayOfInt, 5);
	const GameValue Picture = Runtime.New(Kind::Picture);
	PictureLogic::BindBitmap(Runtime,
		Picture,
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetUiHelthBottlePng)));
	Runtime.Field(Self, FieldId::PotionButtonPicture) = Picture;
	WidgetLogic::MoveTo(Runtime,
		Runtime.Field(Self, FieldId::PotionButtonPicture),
		LayoutRules::PotionButtonBuildMoveToTargetX,
		LayoutRules::PotionButtonBuildMoveToTargetY);
	PictureLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::PotionButtonPicture), 33);
	const GameValue Text = Runtime.NumberText(SaveGameLogic::PotionCount(Runtime));
	const GameValue GaugeRight = Runtime.New(Kind::GaugeRight);
	GaugeRightLogic::BuildGaugeRight(Runtime,
		GaugeRight,
		Text,
		40,
		LayoutRules::PotionButtonBuildGaugeRightOriginX,
		LayoutRules::PotionButtonBuildGaugeRightOriginY,
		0);
	Runtime.Field(Self, FieldId::PotionButtonGaugeSegment) = GaugeRight;
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::PotionButtonPicture));
	Behavior::WidgetGroupAddChild(Runtime, Self, Runtime.Field(Self, FieldId::PotionButtonGaugeSegment));
}

void PotionButtonLogic::CycleShortcut(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CurrentHealth =
		HeroActorLogic::CurrentHealth(Runtime, Runtime.Field(Self, FieldId::PotionButtonHeroActor));

	if (LongMath::Compare(CurrentHealth,
			HeroActorLogic::MaximumValue(Runtime, Runtime.Field(Self, FieldId::PotionButtonHeroActor))) >= 0)
	{
		const GameValue EffectLayer =
			CombatLogic::GetEffectLayer(Runtime, Runtime.Field(Self, FieldId::PotionButtonCombat));
		const GameValue FloatingLabel = Runtime.New(Kind::FloatingLabel);
		const GameValue Text = Runtime.Intern(GameText::PotionButtonCycleShortcutLine1);
		const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::PotionButtonHeroActor));
		const GameValue AdjustedScreenX = IntMath::Add(ScreenX,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::PotionButtonCycleShortcutScreenXMinimum,
				RandomRanges::PotionButtonCycleShortcutScreenXMaximum));
		const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::PotionButtonHeroActor));
		const GameValue AdjustedScreenY =
			IntMath::Subtract(IntMath::Add(ScreenY,
								  GameRandomLogic::NextInRange(Runtime,
									  RandomRanges::PotionButtonCycleShortcutScreenYMinimum,
									  RandomRanges::PotionButtonCycleShortcutScreenYMaximum)),
				LayoutRules::PotionButtonCycleShortcutScreenYInset);
		FloatingLabelLogic::ShowDefaultFloatingText(Runtime,
			FloatingLabel,
			Text,
			AdjustedScreenX,
			AdjustedScreenY,
			GameRandomLogic::NextInRange(Runtime,
				RandomRanges::PotionButtonCycleShortcutScreenXMinimumStep2,
				RandomRanges::PotionButtonCycleShortcutScreenXMaximumStep2));
		Behavior::WidgetGroupAddChild(Runtime, EffectLayer, FloatingLabel);
		return;
	}

	if (SaveGameLogic::PotionCount(Runtime) <= 0)
	{
		return;
	}

	SaveGameLogic::SetPotionCount(Runtime, IntMath::Subtract(SaveGameLogic::PotionCount(Runtime), 1));
	const GameValue RecoverHealth =
		HeroActorLogic::RecoverHealth(Runtime, Runtime.Field(Self, FieldId::PotionButtonHeroActor));
	const GameValue GaugeSegment = Runtime.Field(Self, FieldId::PotionButtonGaugeSegment);
	GaugeSegmentLogic::SetDigits(Runtime, GaugeSegment, Runtime.NumberText(SaveGameLogic::PotionCount(Runtime)));
	const GameValue EffectLayer2 =
		CombatLogic::GetEffectLayer(Runtime, Runtime.Field(Self, FieldId::PotionButtonCombat));
	const GameValue FloatingLabel2 = Runtime.New(Kind::FloatingLabel);
	const GameValue TextBuilder = Runtime.New(Kind::StringBuffer);

	const GameValue Builder = Runtime.AppendText(TextBuilder, Runtime.Intern(GameText::PotionButtonCycleShortcutLine2));
	const GameValue Builder2 =
		Runtime.AppendNumber(Builder, Runtime.Divide(RecoverHealth, CombatUnits::BasisPoints, true));
	const GameValue Text2 =
		Runtime.FinishText(Runtime.AppendText(Builder2, Runtime.Intern(GameText::PotionButtonCycleShortcutLine3)));
	const GameValue WidgetScreenX2 =
		Behavior::WidgetScreenX(Runtime, Runtime.Field(Self, FieldId::PotionButtonHeroActor));
	const GameValue AdjustedScreenX2 = IntMath::Add(WidgetScreenX2,
		GameRandomLogic::NextInRange(Runtime,
			RandomRanges::PotionButtonCycleShortcutScreenX2Minimum,
			RandomRanges::PotionButtonCycleShortcutScreenX2Maximum));
	const GameValue WidgetScreenY2 =
		Behavior::WidgetScreenY(Runtime, Runtime.Field(Self, FieldId::PotionButtonHeroActor));
	const GameValue AdjustedScreenY2 =
		IntMath::Subtract(IntMath::Add(WidgetScreenY2,
							  GameRandomLogic::NextInRange(Runtime,
								  RandomRanges::PotionButtonCycleShortcutScreenYMinimum,
								  RandomRanges::PotionButtonCycleShortcutScreenYMaximum)),
			LayoutRules::PotionButtonCycleShortcutScreenYInset);
	FloatingLabelLogic::ShowColoredFloatingText(Runtime,
		FloatingLabel2,
		Text2,
		AdjustedScreenX2,
		AdjustedScreenY2,
		GameRandomLogic::NextInRange(Runtime,
			RandomRanges::PotionButtonCycleShortcutScreenXMinimumStep3,
			RandomRanges::PotionButtonCycleShortcutScreenXMaximumStep3),
		Palette::HealingOutline,
		Palette::HealingText);
	Behavior::WidgetGroupAddChild(Runtime, EffectLayer2, FloatingLabel2);
}

void PotionButtonLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);

	for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
	{
		const GameValue SkillIndex = HeroSkillLogic::GetSkillIndex(Runtime, SaveGameLogic::ReadSkill(Runtime, Index));

		if (SkillIndex >= 0)
		{
			const GameValue Resource = HeroActorLogic::GetResource(Runtime, HeroActorLogic::CurrentHero(Runtime));
			const GameValue Order =
				LongMath::Compare(
					Resource, HeroSkillLogic::ScaledSkillValue(Runtime, SaveGameLogic::ReadSkill(Runtime, Index))) >= 0;
			const GameValue SkillIcons =
				Runtime.Field(MenuAssetsLogic::Instance(Runtime), FieldId::MenuAssetsSkillIcons);
			const GameValue IconOffset =
				IntMath::Multiply(SkillIndex, LayoutRules::PotionButtonDrawContentIconOffsetSpacing);
			const GameValue IconRow = Order != 0 ? 0 : 20;
			const GameValue AdjustedScreenX = IntMath::Add(ScreenX, LayoutRules::PotionButtonDrawContentScreenXOffset);
			const GameValue AdjustedScreenX2 = IntMath::Add(
				AdjustedScreenX, IntMath::Multiply(Index, LayoutRules::PotionButtonDrawContentSlotSpacing));
			Behavior::DrawingContextDrawRegion(Runtime,
				Context,
				SkillIcons,
				IconOffset,
				IconRow,
				LayoutRules::PotionButtonDrawContentDrawRegionWidth,
				LayoutRules::PotionButtonDrawContentDrawRegionHeight,
				0,
				AdjustedScreenX2,
				IntMath::Add(ScreenY, LayoutRules::PotionButtonDrawContentScreenYOffset),
				20);

			if (HeroSkillLogic::HasCostFlag(Runtime, SaveGameLogic::ReadSkill(Runtime, Index)) != 0)
			{
				if (Order != 0)
				{
					const GameValue ByteValue = int8_t(IntMath::Add(Index, 32));
					const GameValue AdjustedScreenX3 =
						IntMath::Add(ScreenX, LayoutRules::PotionButtonDrawContentScreenXOffsetStep2);
					const GameValue AdjustedScreenX4 = IntMath::Add(
						AdjustedScreenX3, IntMath::Multiply(Index, LayoutRules::PotionButtonDrawContentSlotSpacing));
					const GameValue AdjustedScreenY =
						IntMath::Add(ScreenY, LayoutRules::PotionButtonDrawContentScreenYOffsetStep2);
					const GameValue IconFrames = Runtime.Static(Kind::PotionButton, Shared::PotionButtonIconFrames);
					Runtime.DrawShortcut(Context,
						ByteValue - 32,
						AdjustedScreenX4,
						IntMath::Add(AdjustedScreenY,
							Runtime.At(
								IconFrames, Runtime.At(Runtime.Field(Self, FieldId::PotionButtonItemCounts), Index))));
					const GameValue ItemCounts = Runtime.Field(Self, FieldId::PotionButtonItemCounts);
					const GameValue AdjustedIndex =
						IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::PotionButtonItemCounts), Index), 1);
					Runtime.At(ItemCounts, Index) = Runtime.Remainder(AdjustedIndex,
						Runtime.Length(Runtime.Static(Kind::PotionButton, Shared::PotionButtonIconFrames)));
				}
				else
				{
					const GameValue ByteValue = int8_t(IntMath::Add(Index, 32));
					const GameValue AdjustedScreenX3 =
						IntMath::Add(ScreenX, LayoutRules::PotionButtonDrawContentScreenXOffsetStep2);
					const GameValue AdjustedScreenX4 = IntMath::Add(
						AdjustedScreenX3, IntMath::Multiply(Index, LayoutRules::PotionButtonDrawContentSlotSpacing));
					Runtime.DrawShortcut(Context,
						ByteValue - 32,
						AdjustedScreenX4,
						IntMath::Add(ScreenY, LayoutRules::PotionButtonDrawContentScreenYOffsetStep2));
				}
			}
		}
	}

	if (SaveGameLogic::PotionCount(Runtime) <= 0)
	{
		const GameValue AdjustedScreenX =
			IntMath::Add(IntMath::Add(ScreenX, LayoutRules::PotionButtonDrawContentScreenXOffsetStep2),
				LayoutRules::PotionButtonDrawContentScreenXOffsetStep3);
		Runtime.DrawShortcut(Context,
			36 - 32,
			AdjustedScreenX,
			IntMath::Add(ScreenY, LayoutRules::PotionButtonDrawContentScreenYOffsetStep2));
		return;
	}

	const GameValue AdjustedScreenX5 =
		IntMath::Add(IntMath::Add(ScreenX, LayoutRules::PotionButtonDrawContentScreenXOffsetStep2),
			LayoutRules::PotionButtonDrawContentScreenXOffsetStep3);
	const GameValue AdjustedScreenY2 = IntMath::Add(ScreenY, LayoutRules::PotionButtonDrawContentScreenYOffsetStep2);
	const GameValue IconFrames2 = Runtime.Static(Kind::PotionButton, Shared::PotionButtonIconFrames);
	Runtime.DrawShortcut(Context,
		36 - 32,
		AdjustedScreenX5,
		IntMath::Add(AdjustedScreenY2,
			Runtime.At(IconFrames2, Runtime.At(Runtime.Field(Self, FieldId::PotionButtonItemCounts), 4))));
	const GameValue ItemCounts2 = Runtime.Field(Self, FieldId::PotionButtonItemCounts);
	const GameValue NextColorIndex =
		IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::PotionButtonItemCounts), 4), 1);
	Runtime.At(ItemCounts2, 4) = Runtime.Remainder(
		NextColorIndex, Runtime.Length(Runtime.Static(Kind::PotionButton, Shared::PotionButtonIconFrames)));
}

void PotionButtonLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::PotionButton, __FUNCTION__);

	Runtime.Static(Kind::PotionButton, Shared::PotionButtonIconFrames) =
		Runtime.CopyRow(Kind::ArrayOfByte, GameTables::PotionButtonIconFrames);
}

void PotionButtonLogic::SelectShortcut(Engine& Runtime, GameValue Self, GameValue ShortcutIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroSkillLogic::GetSkillIndex(Runtime, SaveGameLogic::ReadSkill(Runtime, ShortcutIndex)) < 0)
	{
		return;
	}

	const GameValue CursorFlash = Runtime.New(Kind::CursorFlash);
	CursorFlashLogic::SetCursorBounds(Runtime,
		CursorFlash,
		IntMath::Add(3, IntMath::Multiply(ShortcutIndex, 22)),
		LayoutRules::PotionButtonSelectShortcutSetCursorBoundsOriginY,
		20,
		20);
	Behavior::WidgetGroupAddChild(Runtime, Self, CursorFlash);
}

void TargetMarkerLogic::BuildTargetMarker(Engine& Runtime, GameValue Self, GameValue BattleHud)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::InitializeWidgetState(Runtime, Self);
	Runtime.Field(Self, FieldId::TargetMarkerBattleHud) = BattleHud;
	WidgetLogic::MoveTo(
		Runtime, Self, LayoutRules::TargetMarkerBuildMoveToTargetX, LayoutRules::TargetMarkerBuildMoveToTargetY);
	Runtime.Field(Self, FieldId::TargetMarkerMarkerImage) =
		AssetLoaderLogic::LoadImageResource(Runtime, Runtime.Intern(GameResource::AssetUiHeroPointPng));
}

void TargetMarkerLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = Behavior::WidgetScreenX(Runtime, Self);
	const GameValue ScreenY = Behavior::WidgetScreenY(Runtime, Self);
	const GameValue CurrentHealth = HeroActorLogic::CurrentHealth(
		Runtime, BattleHudLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::TargetMarkerBattleHud)));
	const GameValue MaximumValue = HeroActorLogic::MaximumValue(
		Runtime, BattleHudLogic::GetHero(Runtime, Runtime.Field(Self, FieldId::TargetMarkerBattleHud)));
	const GameValue Clip = DrawingContextLogic::GetClip(Runtime, Context, 0);
	const GameValue HealthWidth =
		int32_t(GameRandomLogic::ScaleLong(Runtime, CurrentHealth, MaximumValue, LayoutRules::EnemyHealthFillWidth));
	DrawingContextLogic::SetClip(
		Runtime, Context, ScreenX, ScreenY, HealthWidth, LayoutRules::TargetMarkerDrawSetClipHeight);
	DrawingContextLogic::DrawImage(
		Runtime, Context, Runtime.Field(Self, FieldId::TargetMarkerMarkerImage), ScreenX, ScreenY, 0);
	const GameValue HudImage =
		BattleHudLogic::GetHudImage(Runtime, Runtime.Field(Self, FieldId::TargetMarkerBattleHud));
	const GameValue AdjustedScreenX = IntMath::Subtract(ScreenX, LayoutRules::TargetMarkerDrawScreenXInset);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		HudImage,
		IntMath::Add(AdjustedScreenX, Runtime.Field(Self, FieldId::TargetMarkerFrameIndex)),
		ScreenY,
		20);
	const GameValue HudImage2 =
		BattleHudLogic::GetHudImage(Runtime, Runtime.Field(Self, FieldId::TargetMarkerBattleHud));
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		HudImage2,
		IntMath::Add(ScreenX, Runtime.Field(Self, FieldId::TargetMarkerFrameIndex)),
		ScreenY,
		20);
	DrawingContextLogic::RestoreClip(Runtime, Context, Clip);
}

void TargetMarkerLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.Field(Self, FieldId::TargetMarkerFrameIndex) =
		Runtime.Remainder(IntMath::Add(Runtime.Field(Self, FieldId::TargetMarkerFrameIndex), 1), 64);
}
