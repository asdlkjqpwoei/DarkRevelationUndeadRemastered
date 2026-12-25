#pragma once
#include "Engine.h"

class AnimatedSpriteLogic
{
	public:
		static void BindAnimationClip(Engine& Runtime, GameValue Self, GameValue AnimationClip);
		static void BindClipAtAction(Engine& Runtime, GameValue Self, GameValue AnimationClip, GameValue InitialAction);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawAt(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TransformMode);
		static GameValue GetAction(Engine& Runtime, GameValue Self);
		static GameValue GetClip(Engine& Runtime, GameValue Self);
		static GameValue GetFrame(Engine& Runtime, GameValue Self);
		static GameValue GetTransform(Engine& Runtime, GameValue Self);
		static bool IsLastFrame(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SeekFrame(Engine& Runtime, GameValue Self, GameValue TargetFrame);
		static void SetElapsedTicks(Engine& Runtime, GameValue Self, GameValue ElapsedTicks);
		static void SetFrame(Engine& Runtime, GameValue Self, GameValue FrameIndex, GameValue TargetFrame);
		static void SetTransform(Engine& Runtime, GameValue Self, GameValue Transform);
		static void StartAction(Engine& Runtime, GameValue Self, GameValue Action);
		static void Tick(Engine& Runtime, GameValue Sprite);
};

class AnimationClipLogic
{
	public:
		static void DrawFrame(Engine& Runtime,
			GameValue Clip,
			GameValue Graphics,
			GameValue Action,
			GameValue FrameIndex,
			GameValue OriginX,
			GameValue OriginY,
			GameValue Facing);
		static GameValue GetName(Engine& Runtime, GameValue Self);
		static GameValue HoldTicks(Engine& Runtime, GameValue Self, GameValue Index, GameValue FrameIndex);
		static bool IsLastFrame(Engine& Runtime, GameValue Self, GameValue Index, GameValue FrameIndex);
		static void LoadSheets(Engine& Runtime, GameValue Self);
		static GameValue PoseIndex(Engine& Runtime, GameValue Self, GameValue Index, GameValue FrameIndex);
		static void ReadAnimationClipRecord(Engine& Runtime, GameValue Clip, GameValue Stream);
		static void ReleaseSheets(Engine& Runtime, GameValue Self);
};

class AppBootstrapLogic
{
	public:
		static GameValue CreateFirstScene(Engine& Runtime, GameValue Self);
		static GameValue GetApplication(Engine& Runtime, GameValue Self);
		static void InitializeAppBootstrapState(Engine& Runtime, GameValue Self, GameValue UndeadApp);
		static bool IsBack(Engine& Runtime, GameValue Self, GameValue InputCode);
		static bool IsConfirm(Engine& Runtime, GameValue Self, GameValue InputCode);
};

class AppraisalPreviewLogic
{
	public:
		static void BuildAppraisalPreview(
			Engine& Runtime, GameValue Self, GameValue Equipment, GameValue OriginX, GameValue OriginY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void ShowItem(Engine& Runtime, GameValue Self, GameValue Equipment);
};

class AppraisalShopLogic
{
	public:
		static void BuildAppraisalShop(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue ParentWidget);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel);
		static void SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex);
};

class AssetLoaderLogic
{
	public:
		static GameValue FindAnimation(Engine& Runtime, GameValue Text);
		static GameValue FindBackground(Engine& Runtime, GameValue Text);
		static GameValue FindTileMap(Engine& Runtime, GameValue Text);
		static void Initialize(Engine& Runtime);
		static void InitializeAssetLoaderState(Engine& Runtime, GameValue Self);
		static GameValue LoadBitmapResource(Engine& Runtime, GameValue Path);
		static GameValue LoadImageResource(Engine& Runtime, GameValue Path);
		static GameValue LoadOptionalImage(Engine& Runtime, GameValue Path);
		static void ReadAnimations(Engine& Runtime);
		static void ReadBackgrounds(Engine& Runtime);
		static void ReadTileMaps(Engine& Runtime);
		static void ReleaseImages(Engine& Runtime);
};

class AudioPanelLogic
{
	public:
		static void BuildAudioPanel(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue List, GameValue SelectedLabel);
};

class BackgroundLayerSetLogic
{
	public:
		static GameValue GetHeight(Engine& Runtime, GameValue Self);
		static GameValue GetLayerAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetResourceName(Engine& Runtime, GameValue Self);
		static GameValue GetWidth(Engine& Runtime, GameValue Self);
		static GameValue LayerCount(Engine& Runtime, GameValue Self);
		static void LoadLayers(Engine& Runtime, GameValue Self);
		static void ReadBackgroundLayerSetRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static void ReleaseLayers(Engine& Runtime, GameValue Self);
};

class BackpackLogic
{
	public:
		static void BuildBackpack(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex);
};

class BagPageLogic
{
	public:
		static void BuildBagPage(Engine& Runtime, GameValue Self, GameValue PageState);
		static bool CanSelect(Engine& Runtime, GameValue Self);
		static void Deselect(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static bool IsSelected(Engine& Runtime, GameValue Self);
		static bool IsUnlocked(Engine& Runtime, GameValue Self);
		static void ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static void Select(Engine& Runtime, GameValue Self);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class BagTabLogic
{
	public:
		static void BuildBagTab(
			Engine& Runtime, GameValue Self, GameValue BagPage, GameValue TabIndex, GameValue TabStyle);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue Page(Engine& Runtime, GameValue Self);
};

class BattlefieldLogic
{
	public:
		static GameValue AddChild(Engine& Runtime, GameValue Self, GameValue Widget);
		static void ChildAdded(Engine& Runtime, GameValue Self, GameValue Widget);
		static void ChildRemoved(Engine& Runtime, GameValue Self, GameValue Widget);
		static GameValue CopyEnemies(Engine& Runtime, GameValue Self);
		static GameValue CountVisibleEnemies(Engine& Runtime, GameValue Self);
		static GameValue FindSummon(Engine& Runtime, GameValue Self);
		static void InitializeBattlefieldState(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
};

class BattleSceneLogic
{
	public:
		static GameValue AddChild(Engine& Runtime, GameValue Self, GameValue Widget);
		static void BeginStageBattle(Engine& Runtime, GameValue Self, GameValue StageIndex, GameValue RoomIndex);
		static void EnterBattle(Engine& Runtime, GameValue Self);
		static void LeaveBattle(Engine& Runtime, GameValue Self);
		static void OnFadeComplete(Engine& Runtime, GameValue Self);
};

class BoundsLogic
{
	public:
		static void ClearBounds(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void InitializeBoundsState(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static GameValue RightEdge(Engine& Runtime, GameValue Self);
};

class ChoiceListLogic
{
	public:
		static void Activate(Engine& Runtime, GameValue Self, GameValue SelectedLabel);
		static void BuildChoiceList(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue List, GameValue EventType, GameValue ButtonMask);
		static void NextChoice(Engine& Runtime, GameValue List);
		static void PreviousChoice(Engine& Runtime, GameValue List);
		static GameValue SelectedIndex(Engine& Runtime, GameValue Self);
		static void SelectIndex(Engine& Runtime, GameValue Self, GameValue NewIndex);
		static void SelectionChanged(
			Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection);
};

class ChoiceMenuLogic
{
	public:
		static void Activate(Engine& Runtime, GameValue Menu, GameValue SelectedLabel);
		static void BuildChoiceMenu(Engine& Runtime,
			GameValue Self,
			GameValue Panel,
			GameValue StringList,
			GameValue MenuWidth,
			GameValue MenuHeight);
		static void BuildPositionedMenu(Engine& Runtime,
			GameValue Self,
			GameValue Panel,
			GameValue StringList,
			GameValue OriginX,
			GameValue OriginY,
			GameValue MenuWidth,
			GameValue MenuHeight);
		static void BuildSelectableMenu(Engine& Runtime,
			GameValue Self,
			GameValue Panel,
			GameValue StringList,
			GameValue OriginX,
			GameValue OriginY,
			GameValue MenuWidth,
			GameValue MenuHeight,
			GameValue Enabled);
		static GameValue ChoiceLabel(Engine& Runtime, GameValue Self, GameValue Index);
		static void ClearPendingChoice(Engine& Runtime, GameValue Self);
		static void Dismiss(Engine& Runtime, GameValue Self);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static GameValue OwnerPanel(Engine& Runtime, GameValue Self);
		static void SelectionChanged(
			Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection);
};

class CombatLogic
{
	public:
		static void AddDefeatCountdown(Engine& Runtime, GameValue Self);
		static void AddFloatingLabel(Engine& Runtime, GameValue Self, GameValue Equipment);
		static void AddScreenFade(Engine& Runtime, GameValue Self, GameValue FadeTicks);
		static void Attack(Engine& Runtime, GameValue Self);
		static void BeginDefeat(Engine& Runtime, GameValue Self);
		static bool CanReturnToTown(Engine& Runtime, GameValue Self);
		static void CheckChapterDialogue(Engine& Runtime, GameValue Self);
		static void CollectCoinDrop(Engine& Runtime, GameValue Self, GameValue CoinDrop);
		static GameValue CopyEnemies(Engine& Runtime, GameValue Self);
		static void CountHitTaken(Engine& Runtime, GameValue Self);
		static void CreateDirectionPrompt(Engine& Runtime, GameValue Self, GameValue HeroX);
		static GameValue CreateDungeon(Engine& Runtime, GameValue StageIndex, GameValue RoomIndex);
		static void CreateExits(Engine& Runtime, GameValue Self);
		static GameValue CreateFloorCombat(Engine& Runtime, GameValue StageIndex);
		static GameValue CreateTutorial(Engine& Runtime);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void DropCoins(Engine& Runtime, GameValue Self, GameValue DropOrigin, GameValue CoinCount);
		static void DropEquipment(Engine& Runtime, GameValue Self, GameValue EnemyActor, GameValue Equipment);
		static GameValue GetArena(Engine& Runtime, GameValue Self);
		static GameValue GetBattlefieldData(Engine& Runtime);
		static GameValue GetBattleLayer(Engine& Runtime, GameValue Self);
		static GameValue GetBestCombo(Engine& Runtime, GameValue Self);
		static GameValue GetEffectLayer(Engine& Runtime, GameValue Self);
		static GameValue GetEnemiesDefeated(Engine& Runtime, GameValue Self);
		static GameValue GetEnemyLayer(Engine& Runtime, GameValue Self);
		static GameValue GetHero(Engine& Runtime, GameValue Self);
		static GameValue GetHitsTaken(Engine& Runtime, GameValue Self);
		static GameValue GetStageIndex(Engine& Runtime, GameValue Self);
		static void GrantDefeatRewards(Engine& Runtime, GameValue Self, GameValue EnemyActor);
		static bool HandleInput(Engine& Runtime, GameValue Combat, GameValue EventType, GameValue ButtonMask);
		static void IncrementCombo(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static bool IsFadeActive(Engine& Runtime, GameValue Self);
		static void LoadBattlefield(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnEnemyDefeated(Engine& Runtime, GameValue Self, GameValue IncomingEnemyActor);
		static void OnHeroLevelUp(Engine& Runtime, GameValue Self, GameValue HeroActor);
		static void PlaceDroppedItem(
			Engine& Runtime, GameValue Self, GameValue IncomingPoint, GameValue IncomingEquipment);
		static void PlaceEnemies(Engine& Runtime, GameValue Self);
		static void PrepareBattle(Engine& Runtime, GameValue Self, GameValue StageIndex);
		static void PrepareEncounter(Engine& Runtime, GameValue Self);
		static void RecordCombo(Engine& Runtime, GameValue Self, GameValue ComboCount);
		static void RefreshShortcuts(Engine& Runtime, GameValue Self);
		static void ResetPhase(Engine& Runtime, GameValue Self);
		static void ReturnToWorldMap(Engine& Runtime, GameValue Self);
		static void SetBoundsY(Engine& Runtime, GameValue Self, GameValue Bounds);
		static void SetupBattleHud(Engine& Runtime, GameValue Self);
		static void SetWidgetX(Engine& Runtime, GameValue Self, GameValue Widget);
		static void ShowEnemyHealth(Engine& Runtime, GameValue Self, GameValue EnemyActor);
		static void SpawnHero(Engine& Runtime, GameValue Self);
		static GameValue StageLowerLevel(Engine& Runtime, GameValue Self);
		static GameValue StageUpperLevel(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
};

class CreditsPanelLogic
{
	public:
		static void BuildCreditsPanel(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class CursorFlashLogic
{
	public:
		static void BuildCursorFlash(Engine& Runtime, GameValue Self, GameValue SelectionBorder);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetCursorBounds(Engine& Runtime,
			GameValue Self,
			GameValue OriginX,
			GameValue OriginY,
			GameValue CursorWidth,
			GameValue CursorHeight);
		static void Tick(Engine& Runtime, GameValue Self);
};

class DirectionPromptLogic
{
	public:
		static void BuildDirectionPrompt(Engine& Runtime, GameValue Self, GameValue HeroActor);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Tick(Engine& Runtime, GameValue Self);
};

class DrawingContextLogic
{
	public:
		static void BindGraphics(Engine& Runtime, GameValue Self, GameValue Canvas);
		static GameValue ClipHeight(Engine& Runtime, GameValue Self);
		static GameValue ClipWidth(Engine& Runtime, GameValue Self);
		static void DrawCorners(Engine& Runtime,
			GameValue Context,
			GameValue Sheet,
			GameValue Width,
			GameValue Height,
			GameValue Left,
			GameValue Top,
			GameValue Right,
			GameValue Bottom);
		static void DrawImage(
			Engine& Runtime, GameValue Self, GameValue SourceBitmap, GameValue X, GameValue Y, GameValue Anchor);
		static void DrawLine(
			Engine& Runtime, GameValue Self, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY);
		static void DrawRectangle(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static void DrawRegion(Engine& Runtime,
			GameValue Self,
			GameValue SourceBitmap,
			GameValue SourceX,
			GameValue SourceY,
			GameValue Width,
			GameValue Height,
			GameValue Transform,
			GameValue X,
			GameValue Y,
			GameValue Anchor);
		static void DrawString(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue X, GameValue Y, GameValue Anchor);
		static void DrawStyledText(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue X,
			GameValue Y,
			GameValue Anchor,
			GameValue OutlineColor,
			GameValue TextColor);
		static void DrawTransformedImage(Engine& Runtime,
			GameValue Self,
			GameValue SourceBitmap,
			GameValue X,
			GameValue Y,
			GameValue Anchor,
			GameValue Transform);
		static void FillArc(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static void FillRectangle(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static GameValue GetClip(Engine& Runtime, GameValue Self, GameValue IncomingBounds);
		static void IntersectClip(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static void RestoreClip(Engine& Runtime, GameValue Self, GameValue Bounds);
		static void SetClip(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static void SetColor(Engine& Runtime, GameValue Self, GameValue Color);
		static void Translate(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
};

class DungeonLogic
{
	public:
		static void AddQuestDialogue(Engine& Runtime, GameValue Self);
		static void AddRetreatPanel(Engine& Runtime, GameValue Self);
		static void AddStageResults(Engine& Runtime, GameValue Self);
		static void Attack(Engine& Runtime, GameValue Self);
		static void ChangeRoom(Engine& Runtime, GameValue Self, GameValue ExitDirection);
		static void CheckChapterDialogue(Engine& Runtime, GameValue Self);
		static void CreateExits(Engine& Runtime, GameValue Self);
		static void DropCoins(Engine& Runtime, GameValue Self, GameValue DropOrigin, GameValue CoinCount);
		static GameValue GetMapHeight(Engine& Runtime, GameValue Self);
		static GameValue GetMapWidth(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void LoadBattlefield(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnEnemyDefeated(Engine& Runtime, GameValue Self, GameValue EnemyActor);
		static void PlaceDroppedItem(Engine& Runtime, GameValue Self, GameValue Point, GameValue Equipment);
		static void PlaceEnemies(Engine& Runtime, GameValue Self);
		static void PrepareDungeon(Engine& Runtime, GameValue Self, GameValue StageIndex, GameValue RoomIndex);
		static GameValue RoomCount(Engine& Runtime, GameValue Self);
		static void SetupBattleHud(Engine& Runtime, GameValue Self);
		static void ShowCoinPickup(Engine& Runtime, GameValue Self, GameValue CombatPoint);
		static void ShowItemPickup(Engine& Runtime, GameValue Self, GameValue Equipment);
		static void SpawnHero(Engine& Runtime, GameValue Self);
		static GameValue VisitedRoomCount(Engine& Runtime, GameValue Self);
};

class EnemyActorLogic
{
	public:
		static void AddFlameSprite(Engine& Runtime, GameValue Self);
		static GameValue AttackOffsetX(Engine& Runtime, GameValue Self);
		static GameValue AttackOffsetY(Engine& Runtime, GameValue Self);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static GameValue BaseResistance(Engine& Runtime, GameValue Self);
		static GameValue BuildFirstPath(
			Engine& Runtime, GameValue StartValue, GameValue EndValue, GameValue StartIndex, GameValue PathLength);
		static GameValue BuildSecondPath(
			Engine& Runtime, GameValue StartValue, GameValue EndValue, GameValue StartIndex, GameValue PathLength);
		static GameValue BuildThirdPath(
			Engine& Runtime, GameValue StartValue, GameValue EndValue, GameValue StartIndex, GameValue PathLength);
		static GameValue CalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit);
		static bool CanBeHit(Engine& Runtime, GameValue Self);
		static bool CanBeKnockedBack(Engine& Runtime, GameValue Self);
		static bool CanMove(Engine& Runtime, GameValue Self);
		static void ChooseDirection(Engine& Runtime, GameValue Self, GameValue MovementPhase);
		static void ChooseNextAction(Engine& Runtime, GameValue Self);
		static GameValue DefinitionIndex(Engine& Runtime, GameValue Self);
		static void Despawn(Engine& Runtime, GameValue Self);
		static GameValue DirectionParameter(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static void DrawAt(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TransformMode);
		static GameValue EnemyType(Engine& Runtime, GameValue Self);
		static GameValue EvasionAgainstLevel(Engine& Runtime, GameValue Self, GameValue AttackerLevel);
		static GameValue Experience(Engine& Runtime, GameValue Self);
		static GameValue GetAnimationVariant(Engine& Runtime, GameValue Self);
		static GameValue GetEncounterIndex(Engine& Runtime, GameValue Self);
		static GameValue GetPortrait(Engine& Runtime, GameValue Self);
		static GameValue GetRank(Engine& Runtime, GameValue Self);
		static GameValue HitHeight(Engine& Runtime, GameValue Self);
		static GameValue HitOffsetX(Engine& Runtime, GameValue Self);
		static GameValue HitOffsetY(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static bool IsBossRank(Engine& Runtime, GameValue Self);
		static bool IsEarlyEncounter(Engine& Runtime, GameValue Self);
		static bool IsEliteRank(Engine& Runtime, GameValue Self);
		static bool IsNormalEnemy(Engine& Runtime, GameValue Self);
		static bool IsNormalOrIdle(Engine& Runtime, GameValue Self);
		static void LoadEnemyStats(Engine& Runtime, GameValue Self);
		static GameValue MaxHealth(Engine& Runtime, GameValue Self);
		static GameValue MovementLimitX(Engine& Runtime, GameValue Self);
		static GameValue MovementLimitY(Engine& Runtime, GameValue Self);
		static GameValue MovementMinimumX(Engine& Runtime, GameValue Self);
		static GameValue MovementMinimumY(Engine& Runtime, GameValue Self);
		static GameValue NameOffsetX(Engine& Runtime, GameValue Self);
		static GameValue NameOffsetY(Engine& Runtime, GameValue Self);
		static void OnActionComplete(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue ElapsedTime);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
		static void ProcessHit(Engine& Runtime, GameValue Self, GameValue HitTest);
		static GameValue ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit);
		static GameValue RollGold(Engine& Runtime, GameValue Self);
		static void SetCombatStats(Engine& Runtime,
			GameValue Self,
			GameValue EnemyLevel,
			GameValue StartingHealth,
			GameValue AttackPower,
			GameValue DefenseRating);
		static void SetFrame(Engine& Runtime, GameValue Self, GameValue FrameIndex, GameValue TargetY);
		static void SetSpawnIndex(Engine& Runtime, GameValue Self, GameValue NewSpawnIndex);
		static void SetStageFlag(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetTargetPosition(Engine& Runtime, GameValue Self, GameValue DestinationX, GameValue DestinationY);
		static void SpawnEnemy(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue DefinitionIndex,
			GameValue,
			GameValue RankIndex,
			GameValue);
		static GameValue SpawnForType(Engine& Runtime, GameValue Battle, GameValue Type, GameValue Variant);
		static void SpawnRankedEnemy(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Index,
			GameValue AnimationVariant,
			GameValue RankIndex);
		static void UpdateActor(Engine& Runtime, GameValue Self);
		static bool UsesEarlyEncounterRules(Engine& Runtime, GameValue Self);
};

class EquipmentLogic
{
	public:
		static GameValue AccuracyBonus(Engine& Runtime, GameValue Self);
		static GameValue ArmorBonus(Engine& Runtime, GameValue Self);
		static GameValue AttackAtUpgrade(
			Engine& Runtime, GameValue Item, GameValue ExtraBasisPoints, GameValue UpgradeRank);
		static GameValue AttackValue(Engine& Runtime, GameValue Self);
		static GameValue AttributeAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue BasePrice(Engine& Runtime, GameValue Self);
		static GameValue BuildItemForDifficulty(Engine& Runtime, GameValue ItemIndex, GameValue Difficulty);
		static GameValue BuildShopStock(
			Engine& Runtime, GameValue MinimumLevel, GameValue MaximumLevel, GameValue Slot, GameValue Category);
		static GameValue BuildStartingWeapon(Engine& Runtime, GameValue Profession);
		static GameValue BuyPrice(Engine& Runtime, GameValue Self);
		static void Clear(Engine& Runtime, GameValue Self);
		static GameValue CollectAttributes(Engine& Runtime, GameValue ItemLevel, GameValue EquipmentFlags);
		static GameValue CollectClassEquipment(Engine& Runtime, GameValue ItemLevel, GameValue Difficulty);
		static GameValue CollectEquipment(Engine& Runtime, GameValue SlotIndex);
		static void CopyEquipmentInstance(Engine& Runtime, GameValue Self, GameValue Equipment);
		static void CopyFrom(Engine& Runtime, GameValue Self, GameValue Equipment);
		static GameValue CriticalChanceBonus(Engine& Runtime, GameValue Self);
		static GameValue CriticalDamageBonus(Engine& Runtime, GameValue Self);
		static GameValue CurrentStat(Engine& Runtime, GameValue Self, GameValue BonusPercent);
		static GameValue DefenseAtUpgrade(
			Engine& Runtime, GameValue Item, GameValue ExtraBasisPoints, GameValue UpgradeRank);
		static GameValue DefenseValue(Engine& Runtime, GameValue Self);
		static GameValue DefinitionIndex(Engine& Runtime, GameValue Self);
		static GameValue DemonDamageBonus(Engine& Runtime, GameValue Self);
		static GameValue DemonReduction(Engine& Runtime, GameValue Self);
		static void Downgrade(Engine& Runtime, GameValue Self);
		static void DrawEnhancementCost(Engine& Runtime, GameValue Context, GameValue X, GameValue Y);
		static void DrawEquipmentBaseStats(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue PanelWidth);
		static void DrawEquipmentComparison(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue Enabled);
		static void DrawEquipmentGrade(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue PanelWidth);
		static void DrawEquipmentIndex(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static void DrawEquipmentProperties(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static void DrawEquipmentRequirements(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static void DrawEquipmentSummary(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static void DrawIcon(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static void DrawName(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static GameValue DropRateBonus(Engine& Runtime, GameValue Self);
		static GameValue EquipmentSlot(Engine& Runtime, GameValue Self);
		static GameValue EvasionBonus(Engine& Runtime, GameValue Self);
		static GameValue FindSet(Engine& Runtime, GameValue Definition);
		static GameValue FindSetBonus(Engine& Runtime, GameValue EquipmentList);
		static GameValue FireBonus(Engine& Runtime, GameValue Self);
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue GenerateItem(Engine& Runtime, GameValue Level, GameValue Quality);
		static GameValue GetAttributesAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetUpgradeParameterAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue HealthBonus(Engine& Runtime, GameValue Self);
		static GameValue IceBonus(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static GameValue IconGroup(Engine& Runtime, GameValue Self);
		static GameValue IconIndex(Engine& Runtime, GameValue Self);
		static void Identify(Engine& Runtime, GameValue Self);
		static GameValue IdentifyCost(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeEmptySlot(Engine& Runtime, GameValue Self);
		static bool IsEmpty(Engine& Runtime, GameValue Self);
		static bool IsIdentified(Engine& Runtime, GameValue Self);
		static GameValue ItemName(Engine& Runtime, GameValue Self);
		static GameValue LifeSteal(Engine& Runtime, GameValue Self);
		static GameValue LightningBonus(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static GameValue NameColor(Engine& Runtime, GameValue Self);
		static GameValue OutlineColor(Engine& Runtime, GameValue Self);
		static GameValue Rank(Engine& Runtime, GameValue Self);
		static void ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static GameValue RecoveryContribution(Engine& Runtime, GameValue Self);
		static void RefreshQuality(Engine& Runtime, GameValue Item);
		static GameValue RequiredClass(Engine& Runtime, GameValue Self);
		static GameValue RequiredLevel(Engine& Runtime, GameValue Self);
		static GameValue RollClassEquipment(
			Engine& Runtime, GameValue ItemLevel, GameValue DropBonus, GameValue Difficulty);
		static GameValue RollEquipment(Engine& Runtime, GameValue ItemLevel, GameValue DropBonus, GameValue Difficulty);
		static void RollEquipmentInstance(Engine& Runtime, GameValue Self, GameValue DefinitionId);
		static GameValue RollGambleItem(Engine& Runtime);
		static GameValue SelectLevelDrop(Engine& Runtime, GameValue ItemLevel, GameValue Difficulty);
		static GameValue SellPrice(Engine& Runtime, GameValue Self);
		static GameValue SkillLevelBonus(Engine& Runtime, GameValue Self);
		static GameValue SlotName(Engine& Runtime, GameValue Self);
		static GameValue StatAtUpgrade(Engine& Runtime, GameValue Self, GameValue BonusPercent, GameValue UpgradeLevel);
		static GameValue StunChance(Engine& Runtime, GameValue Self);
		static GameValue UndeadDamageBonus(Engine& Runtime, GameValue Self);
		static GameValue UndeadReductionContribution(Engine& Runtime, GameValue Self);
		static void Upgrade(Engine& Runtime, GameValue Self);
		static GameValue UpgradeChance(Engine& Runtime, GameValue Self);
		static GameValue UpgradeCost(Engine& Runtime, GameValue Self);
		static GameValue ValueAtUpgrade(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue WeaponBonus(Engine& Runtime, GameValue Self);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);

	protected:
		static GameValue SumAttributes(Engine& Runtime, GameValue Item, AttributeReader Reader);
};

class EquipmentChangeLogic
{
	public:
		static void BuildEquipmentChange(Engine& Runtime, GameValue Self, GameValue Equipment);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget);
};

class EquipmentShopLogic
{
	public:
		static void BuildEquipmentShop(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel);
		static void PositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex);
		static void SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex);
};

class EquippedCellLogic
{
	public:
		static void BuildEquippedCell(
			Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
};

class ErrorScreenLogic
{
	public:
		static void InitializeErrorScreenState(Engine& Runtime, GameValue Self, GameValue Text);
};

class GambleShopLogic
{
	public:
		static void BuildGambleShop(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget);
		static void OnChoice(Engine& Runtime, GameValue Panel, GameValue SourceMenu, GameValue SelectedLabel);
		static void PositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex);
		static void SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex);
};

class GameCanvasLogic
{
	public:
		static void AllocateCanvas(Engine& Runtime,
			GameValue Self,
			GameValue GameLoop,
			GameValue BufferMode,
			GameValue CanvasWidth,
			GameValue CanvasHeight);
		static void HideNotify(Engine& Runtime, GameValue Self);
		static GameValue KeyMask(Engine& Runtime, GameValue Canvas, GameValue Key);
		static void KeyPressed(Engine& Runtime, GameValue Self, GameValue Key);
		static void KeyReleased(Engine& Runtime, GameValue Self, GameValue Key);
		static void Paint(Engine& Runtime, GameValue Self, GameValue Canvas);
		static void PointerDragged(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerPressed(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerReleased(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void ShowNotify(Engine& Runtime, GameValue Self);
};

class GameDataLogic
{
	public:
		static void BuildGameData(Engine& Runtime, GameValue Self);
};

class GameLoopLogic
{
	public:
		static GameValue BackgroundImage(Engine& Runtime, GameValue IncomingGameLoop);
		static void BindRuntimeLoop(Engine& Runtime, GameValue Self);
		static GameValue CanvasOffsetX(Engine& Runtime, GameValue IncomingGameLoop);
		static GameValue CanvasOffsetY(Engine& Runtime, GameValue IncomingGameLoop);
		static void ChangeScene(Engine& Runtime, GameValue Loop, GameValue Next);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetBootstrap(Engine& Runtime, GameValue GameLoop);
		static void Initialize(Engine& Runtime);
		static GameValue Instance(Engine& Runtime);
		static void OnHide(Engine& Runtime, GameValue Self);
		static void OnShow(Engine& Runtime, GameValue Self);
		static void PressKey(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static void ReleaseKey(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static void RequestExit(Engine& Runtime, GameValue Self);
		static void Resume(Engine& Runtime, GameValue Self);
		static void Run(Engine& Runtime, GameValue Loop);
		static GameValue ScreenHeight(Engine& Runtime, GameValue Self);
		static GameValue ScreenWidth(Engine& Runtime, GameValue Self);
		static void SetPointer(Engine& Runtime, GameValue Self, GameValue Pointer, GameValue PointerY);
		static void SetTickInterval(Engine& Runtime, GameValue Self, GameValue Milliseconds);
		static void Start(Engine& Runtime, GameValue Loop, GameValue Bootstrap);
		static void Suspend(Engine& Runtime, GameValue Self);
};

class GameMenuLogic
{
	public:
		static void BuildGameMenu(Engine& Runtime, GameValue Self, GameValue Enabled);
		static bool HandleInput(Engine& Runtime, GameValue Menu, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OpenMenuAtTab(Engine& Runtime, GameValue Self, GameValue IncomingWidget, GameValue SelectedTab);
		static void SelectTab(Engine& Runtime, GameValue Self, GameValue TabIndex);
		static void Tick(Engine& Runtime, GameValue Self);
};

class GameRandomLogic
{
	public:
		static GameValue Absolute(Engine& Runtime, GameValue Operand);
		static GameValue BuildTransitionTable(Engine& Runtime, GameValue ElapsedTime, GameValue IncomingElapsedTime);
		static GameValue Clamp(Engine& Runtime, GameValue Candidate, GameValue LowerBound, GameValue UpperBound);
		static GameValue ClampToZero(Engine& Runtime, GameValue LowerBound, GameValue Amount);
		static GameValue Cosine(Engine& Runtime, GameValue Degrees);
		static GameValue DirectionDegrees(
			Engine& Runtime, GameValue FromX, GameValue FromY, GameValue ToX, GameValue ToY);
		static void Initialize(Engine& Runtime);
		static void InitializeGameRandomState(Engine& Runtime, GameValue Self);
		static GameValue LookupAngle(Engine& Runtime, GameValue Rise, GameValue Run);
		static GameValue Maximum(Engine& Runtime, GameValue Left, GameValue Right);
		static GameValue Minimum(Engine& Runtime, GameValue Left, GameValue Right);
		static GameValue MinimumLong(Engine& Runtime, GameValue Left, GameValue Right);
		static GameValue NextBelow(Engine& Runtime, GameValue Limit);
		static GameValue NextInRange(Engine& Runtime, GameValue Minimum, GameValue Maximum);
		static GameValue Scale(Engine& Runtime, GameValue Numerator, GameValue Maximum, GameValue Range);
		static GameValue ScaleLong(Engine& Runtime, GameValue Numerator, GameValue Denominator, GameValue Magnitude);
		static GameValue Sine(Engine& Runtime, GameValue Degrees);
		static GameValue WrapParagraph(
			Engine& Runtime, GameValue Text, GameValue Font, GameValue Separator, GameValue MaximumWidth);
		static GameValue WrapText(Engine& Runtime, GameValue Text, GameValue Font, GameValue Width);
};

class GameSceneLogic
{
	public:
		static void OnLeave(Engine& Runtime, GameValue Self);
		static void OnResume(Engine& Runtime, GameValue Self);
		static void OnSuspend(Engine& Runtime, GameValue Self);
		static void PrepareGameScene(Engine& Runtime, GameValue Self);
};

class GoldDisplayLogic
{
	public:
		static void BuildGoldDisplay(
			Engine& Runtime, GameValue Self, GameValue GoldAmount, GameValue OriginX, GameValue OriginY);
		static GameValue Digits(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetAmount(Engine& Runtime, GameValue Self, GameValue Amount);
};

class HelpPanelLogic
{
	public:
		static void BuildHelpPanel(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class HeroActorLogic
{
	public:
		static GameValue Accuracy(Engine& Runtime, GameValue Self);
		static void AddExperience(Engine& Runtime, GameValue Self, GameValue ExperienceGain);
		static void AddLevelUpEffect(Engine& Runtime, GameValue Self);
		static void AssignSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static GameValue BaseResistance(Engine& Runtime, GameValue Self);
		static GameValue BuildElementalHit(Engine& Runtime,
			GameValue Self,
			GameValue CenterX,
			GameValue CenterY,
			GameValue CenterZ,
			GameValue HalfWidth,
			GameValue LaneRadius,
			GameValue VerticalRadius,
			GameValue ExtraFire,
			GameValue ExtraIce,
			GameValue ExtraLightning,
			GameValue Knockback,
			GameValue LaunchSpeed,
			GameValue ReactionTicks,
			GameValue StunTicks);
		static GameValue BuildPhysicalHit(Engine& Runtime,
			GameValue Self,
			GameValue CenterX,
			GameValue CenterY,
			GameValue CenterZ,
			GameValue HalfWidth,
			GameValue LaneRadius,
			GameValue VerticalRadius,
			GameValue PhysicalDamage,
			GameValue Knockback,
			GameValue LaunchSpeed,
			GameValue ReactionTicks,
			GameValue StunTicks);
		static GameValue CalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit);
		static bool CanBeHit(Engine& Runtime, GameValue Self);
		static GameValue CreateCurrentHero(Engine& Runtime, GameValue Combat);
		static GameValue CreateHeroByClass(Engine& Runtime, GameValue Combat, GameValue Profession);
		static GameValue CriticalChance(Engine& Runtime, GameValue Self);
		static GameValue CriticalMultiplier(Engine& Runtime, GameValue Self);
		static GameValue CurrentHealth(Engine& Runtime, GameValue Self);
		static GameValue CurrentHero(Engine& Runtime);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue Evasion(Engine& Runtime, GameValue Self);
		static GameValue Experience(Engine& Runtime, GameValue Self);
		static GameValue ExperienceThreshold(Engine& Runtime, GameValue Self);
		static GameValue FireDamage(Engine& Runtime, GameValue Self);
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue GetLevel(Engine& Runtime, GameValue Self);
		static GameValue GetResource(Engine& Runtime, GameValue Self);
		static GameValue GetSkillState(Engine& Runtime, GameValue Self);
		static GameValue GetStats(Engine& Runtime, GameValue Self);
		static GameValue GetWeaponIconGroup(Engine& Runtime, GameValue Self);
		static GameValue HeroScreenX(Engine& Runtime, GameValue Self);
		static GameValue HitHeight(Engine& Runtime, GameValue Self);
		static GameValue HitOffsetX(Engine& Runtime, GameValue Self);
		static GameValue HitOffsetY(Engine& Runtime, GameValue Self);
		static GameValue HorizontalBonus(Engine& Runtime, GameValue Self);
		static GameValue IceDamage(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeHeroActorState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text);
		static bool IsSkillReady(Engine& Runtime, GameValue Self);
		static GameValue LightningDamage(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static GameValue MaximumValue(Engine& Runtime, GameValue Self);
		static void Move(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
		static GameValue MovementLimitX(Engine& Runtime, GameValue Self);
		static GameValue MovementLimitY(Engine& Runtime, GameValue Self);
		static GameValue MovementMinimumX(Engine& Runtime, GameValue Self);
		static GameValue MovementMinimumY(Engine& Runtime, GameValue Self);
		static void OnActionComplete(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage);
		static void ProcessHit(Engine& Runtime, GameValue Self, GameValue HitTest);
		static GameValue ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit);
		static GameValue RecoverHealth(Engine& Runtime, GameValue Self);
		static void RefreshEquipment(Engine& Runtime, GameValue Self);
		static void RefreshSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill);
		static void ResetResource(Engine& Runtime, GameValue Self);
		static GameValue ResourceCapacity(Engine& Runtime, GameValue Self);
		static void RestoreResource(Engine& Runtime, GameValue Self, GameValue ResourceGain);
		static void SetActiveHero(Engine& Runtime, GameValue HeroActor);
		static void SetMovementBounds(Engine& Runtime, GameValue Self, GameValue Bounds);
		static void SpendResource(Engine& Runtime, GameValue Self, GameValue Cost);
		static void TakeDamage(Engine& Runtime, GameValue Self, GameValue Damage);
		static void Tick(Engine& Runtime, GameValue Self);
		static void UpdateAnimation(Engine& Runtime, GameValue Self, GameValue SkillState);
		static void UseSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill);
};

class HeroPortraitLogic
{
	public:
		static void BuildHeroPortrait(
			Engine& Runtime, GameValue Self, GameValue HeroSelect, GameValue Index, GameValue InitialAngle);
		static GameValue Destination(Engine& Runtime, GameValue HeroPortrait);
		static void DrawChildren(Engine& Runtime, GameValue Self, GameValue Context);
		static void OnTick(Engine& Runtime, GameValue Self);
		static GameValue Position(Engine& Runtime, GameValue HeroPortrait);
		static GameValue SetDestination(Engine& Runtime, GameValue HeroPortrait, GameValue TargetPosition);
};

class HeroSceneLogic
{
	public:
		static void OnEnter(Engine& Runtime, GameValue Self);
		static void OnFadeComplete(Engine& Runtime, GameValue Self);
		static void PrepareHeroScene(Engine& Runtime, GameValue Self);
};

class HeroSelectLogic
{
	public:
		static void BuildHeroSelection(Engine& Runtime, GameValue Select);
		static GameValue GetClassNames(Engine& Runtime);
		static GameValue GetDescription(Engine& Runtime, GameValue HeroSelect);
		static GameValue GetHeroFrames(Engine& Runtime);
		static GameValue GetLevel(Engine& Runtime, GameValue HeroSelect);
		static GameValue GetName(Engine& Runtime, GameValue HeroSelect);
		static GameValue GetPortrait(Engine& Runtime, GameValue HeroSelect);
		static GameValue GetSelectionFrames(Engine& Runtime);
		static GameValue GetSlot(Engine& Runtime, GameValue Slot);
		static GameValue GetStats(Engine& Runtime, GameValue HeroSelect);
		static bool HandleInput(Engine& Runtime, GameValue Selection, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void NextHero(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnChoice(Engine& Runtime, GameValue Select, GameValue List, GameValue Choice);
};

class HeroStatsLogic
{
	public:
		static void AddAttributePoints(Engine& Runtime, GameValue Self, GameValue AwardedPoints);
		static void AddExperience(Engine& Runtime, GameValue Self, GameValue ExperienceGain);
		static void AddSkillPoints(Engine& Runtime, GameValue Self, GameValue AwardedPoints);
		static GameValue AllocatedAttribute(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue AllocatedFirstAttribute(Engine& Runtime, GameValue Hero);
		static GameValue AllocatedFourthAttribute(Engine& Runtime, GameValue Hero);
		static GameValue AllocatedSecondAttribute(Engine& Runtime, GameValue Hero);
		static GameValue AllocatedThirdAttribute(Engine& Runtime, GameValue Hero);
		static GameValue BaseSecondAttribute(Engine& Runtime, GameValue Self);
		static GameValue ClassText(Engine& Runtime, GameValue Self);
		static GameValue CombinedAttribute(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue CompareStatColor(Engine& Runtime, GameValue Current, GameValue Proposed);
		static GameValue ExperienceThreshold(Engine& Runtime, GameValue Self);
		static GameValue FirstAttribute(Engine& Runtime, GameValue Self);
		static GameValue FourthAttribute(Engine& Runtime, GameValue Self);
		static GameValue GetAccuracyBonus(Engine& Runtime, GameValue Self);
		static GameValue GetAllocatedAttributeAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetAttackPower(Engine& Runtime, GameValue Self);
		static GameValue GetAttributePoints(Engine& Runtime, GameValue Self);
		static GameValue GetAttributeTable(Engine& Runtime, GameValue Self);
		static GameValue GetBaseResistance(Engine& Runtime, GameValue Self);
		static GameValue GetCriticalChance(Engine& Runtime, GameValue Self);
		static GameValue GetCriticalMultiplier(Engine& Runtime, GameValue Self);
		static GameValue GetDefensePower(Engine& Runtime, GameValue Self);
		static GameValue GetDemonDamageBonus(Engine& Runtime, GameValue Self);
		static GameValue GetDemonReduction(Engine& Runtime, GameValue Self);
		static GameValue GetDropRateBonus(Engine& Runtime, GameValue Self);
		static GameValue GetElementBonus(Engine& Runtime, GameValue Self);
		static GameValue GetEquipmentAttributeAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetEvasion(Engine& Runtime, GameValue Self);
		static GameValue GetExperience(Engine& Runtime, GameValue Self);
		static GameValue GetFireBonus(Engine& Runtime, GameValue Self);
		static GameValue GetFireResistance(Engine& Runtime, GameValue Self);
		static GameValue GetIceBonus(Engine& Runtime, GameValue Self);
		static GameValue GetIceResistance(Engine& Runtime, GameValue Self);
		static GameValue GetLifeSteal(Engine& Runtime, GameValue Self);
		static GameValue GetLightningBonus(Engine& Runtime, GameValue Self);
		static GameValue GetLightningResistance(Engine& Runtime, GameValue Self);
		static GameValue GetMaxHealth(Engine& Runtime, GameValue Self);
		static GameValue GetMaxResource(Engine& Runtime, GameValue Self);
		static GameValue GetSkillAttributeAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetSkillLevelBonus(Engine& Runtime, GameValue Self);
		static GameValue GetSkillPoints(Engine& Runtime, GameValue Self);
		static GameValue GetStunChance(Engine& Runtime, GameValue Self);
		static GameValue GetUndeadDamageBonus(Engine& Runtime, GameValue Self);
		static GameValue GetUndeadReduction(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static GameValue HeroClass(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeClassStats(Engine& Runtime, GameValue Self, GameValue Profession);
		static GameValue Level(Engine& Runtime, GameValue Self);
		static void LevelUp(Engine& Runtime, GameValue Self);
		static void ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static void Recalculate(Engine& Runtime, GameValue Self);
		static void RecalculateEquipmentStats(Engine& Runtime, GameValue Self);
		static void RecalculateSkills(Engine& Runtime, GameValue Self);
		static GameValue SecondAttribute(Engine& Runtime, GameValue Self);
		static void SetExperience(Engine& Runtime, GameValue Self, GameValue NewExperience);
		static void SetLevel(Engine& Runtime, GameValue Self, GameValue NewLevel);
		static void SetSkillPoints(Engine& Runtime, GameValue Self, GameValue NewSkillPoints);
		static GameValue Snapshot(Engine& Runtime, GameValue Self);
		static GameValue ThirdAttribute(Engine& Runtime, GameValue Self);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class HeroStatusLogic
{
	public:
		static void AddCursorFlash(Engine& Runtime, GameValue Self, GameValue Index);
		static void BuildHeroStatus(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class ItemActionsLogic
{
	public:
		static void Activate(Engine& Runtime, GameValue Menu, GameValue SelectedLabel);
		static void BuildItemActions(Engine& Runtime,
			GameValue Menu,
			GameValue Owner,
			GameValue Choices,
			GameValue CellLeft,
			GameValue CellTop,
			GameValue Item);
};

class ItemCellLogic
{
	public:
		static void BuildItemCell(
			Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue Item(Engine& Runtime, GameValue Self);
		static void SetItem(Engine& Runtime, GameValue Self, GameValue Equipment);
};

class ItemDetailsLogic
{
	public:
		static void BuildItemDetails(Engine& Runtime, GameValue Self, GameValue Equipment);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class KeyMapLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void InitializeKeyMapState(Engine& Runtime, GameValue Self);
};

class LabelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void EnableOutline(Engine& Runtime, GameValue Self);
		static GameValue GetText(Engine& Runtime, GameValue Self);
		static void InitializeLabelState(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue OriginX,
			GameValue OriginY,
			GameValue AnchorMode,
			GameValue OutlineColor,
			GameValue TextColor,
			GameValue Enabled);
		static void SetAnchor(Engine& Runtime, GameValue Self, GameValue NewAnchor);
		static void SetOutlineColor(Engine& Runtime, GameValue Self, GameValue NewOutlineColor);
		static void SetPlainLabel(Engine& Runtime, GameValue Self, GameValue Text);
		static void SetText(Engine& Runtime, GameValue Self, GameValue Text);
		static void SetTextColor(Engine& Runtime, GameValue Self, GameValue NewTextColor);
		static GameValue ToString(Engine& Runtime, GameValue Self);
};

class MenuAssetsLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void InitializeMenuAssetsState(Engine& Runtime, GameValue Self);
		static GameValue Instance(Engine& Runtime);
		static void LoadArtwork(Engine& Runtime, GameValue Self);
};

class MusicPlayerLogic
{
	public:
		static GameValue GetVolume(Engine& Runtime);
		static void Initialize(Engine& Runtime);
		static void InitializeMusicPlayerState(Engine& Runtime, GameValue Self);
		static void LoopTrack(Engine& Runtime, GameValue Text);
		static void Play(Engine& Runtime, GameValue Path, GameValue Loops);
		static void Restart(Engine& Runtime);
		static void SetVolume(Engine& Runtime, GameValue Level);
		static void Stop(Engine& Runtime);
};

class NotificationLogic
{
	public:
		static void BuildNotification(Engine& Runtime, GameValue Self, GameValue StringList);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void ShowMessage(Engine& Runtime, GameValue Self, GameValue Text);
		static void Tick(Engine& Runtime, GameValue Self);
};

class PanelLogic
{
	public:
		static void Activate(Engine& Runtime, GameValue Self, GameValue SelectedLabel);
		static void BuildPanel(Engine& Runtime, GameValue Self);
		static void DrawChildren(Engine& Runtime, GameValue Panel, GameValue Context);
		static void OnActivate(Engine& Runtime, GameValue Self);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel);
		static void OnSelection(Engine& Runtime, GameValue Self, GameValue IncomingChoiceList, GameValue Index);
		static GameValue Phase(Engine& Runtime, GameValue Self);
		static void SetHints(Engine& Runtime, GameValue Self, GameValue Hints, GameValue Text);
		static void SetPhase(Engine& Runtime, GameValue Self);
};

class PanelBorderLogic
{
	public:
		static void BuildPanelBorder(Engine& Runtime,
			GameValue Self,
			GameValue OriginX,
			GameValue OriginY,
			GameValue PanelWidth,
			GameValue PanelHeight);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(
			Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue PanelWidth, GameValue PanelHeight);
		static void Initialize(Engine& Runtime);
};

class ParagraphLogic
{
	public:
		static void AdvanceText(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool Finished(Engine& Runtime, GameValue Self);
		static bool HasMoreCharacters(Engine& Runtime, GameValue Self);
		static bool HasMoreLines(Engine& Runtime, GameValue Self);
		static bool IsPageComplete(Engine& Runtime, GameValue Self);
		static void Reveal(Engine& Runtime, GameValue Self);
		static void SetAnchor(Engine& Runtime, GameValue Self);
		static void SetLines(Engine& Runtime, GameValue Self, GameValue StringList);
		static void SetPageMode(Engine& Runtime, GameValue Self);
		static void SetText(Engine& Runtime, GameValue Self, GameValue Text);
		static void SetTextColor(Engine& Runtime, GameValue Self, GameValue NewTextColor);
		static void SetWrappedParagraph(
			Engine& Runtime, GameValue Self, GameValue StringList, GameValue WrapWidth, GameValue BoxHeight);
		static GameValue TextHeight(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
		static void WrapParagraphToBounds(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue WrapWidth, GameValue BoxHeight);
};

class PauseDialogLogic
{
	public:
		static void BuildPauseDialog(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
};

class PictureLogic
{
	public:
		static void BindBitmap(Engine& Runtime, GameValue Self, GameValue SourceBitmap);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(Engine& Runtime,
			GameValue Self,
			GameValue Context,
			GameValue X,
			GameValue Y,
			GameValue RegionWidth,
			GameValue RegionHeight,
			GameValue TransformMode,
			GameValue TargetX,
			GameValue TargetY,
			GameValue AnchorMode);
		static GameValue GetAnchor(Engine& Runtime, GameValue Self);
		static void PlaceCroppedBitmap(Engine& Runtime,
			GameValue Self,
			GameValue SourceBitmap,
			GameValue CropX,
			GameValue CropY,
			GameValue CropWidth,
			GameValue CropHeight,
			GameValue OriginX,
			GameValue OriginY);
		static void PlaceFullBitmap(
			Engine& Runtime, GameValue Self, GameValue SourceBitmap, GameValue CropWidth, GameValue CropHeight);
		static void ResizeToImage(Engine& Runtime, GameValue Self);
		static void SetAnchor(Engine& Runtime, GameValue Self, GameValue NewAnchor);
		static void SetHorizontalCrop(Engine& Runtime,
			GameValue Self,
			GameValue SourceBitmap,
			GameValue CropX,
			GameValue CropWidth,
			GameValue CropHeight);
		static void SetImage(Engine& Runtime, GameValue Self, GameValue SourceBitmap);
		static void SetOffset(Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue OffsetY);
		static void SetTransform(Engine& Runtime, GameValue Self);
};

class PointLogic
{
	public:
		static void CopyPoint(Engine& Runtime, GameValue Self, GameValue Point);
		static void ResetCoordinates(Engine& Runtime, GameValue Self);
		static void SetCoordinates(Engine& Runtime, GameValue Self, GameValue X, GameValue Y);
};

class PotionShopLogic
{
	public:
		static void BuildPotionShop(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
		static void OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget);
		static void SetQuantity(Engine& Runtime, GameValue Panel, GameValue Quantity);
};

class PrologueLogic
{
	public:
		static void ChangeSlide(Engine& Runtime, GameValue Self, GameValue Index);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Scene, GameValue EventType, GameValue ButtonMask);
		static void OnLeave(Engine& Runtime, GameValue Self);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void PreparePrologue(Engine& Runtime, GameValue Self);
		static void StartStory(Engine& Runtime, GameValue Self);
};

class RegionRendererLogic
{
	public:
		static void DrawRegion(Engine& Runtime,
			GameValue Self,
			GameValue SourceBitmap,
			GameValue SourceX,
			GameValue SourceY,
			GameValue Width,
			GameValue Height,
			GameValue Transform,
			GameValue X,
			GameValue Y,
			GameValue Anchor);
		static void InitializeRegionRendererState(Engine& Runtime, GameValue Self, GameValue Canvas);
};

class ReturnToTitleLogic
{
	public:
		static void BuildReturnToTitle(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Dialog, GameValue EventType, GameValue ButtonMask);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class SaveGameLogic
{
	public:
		static void AddGold(Engine& Runtime, GameValue Index);
		static bool AddToBag(Engine& Runtime, GameValue Equipment);
		static GameValue BagItem(Engine& Runtime, GameValue PageIndex, GameValue SlotIndex);
		static GameValue BagPageAt(Engine& Runtime, GameValue Index);
		static void CompleteTutorial(Engine& Runtime, GameValue);
		static GameValue CurrentHero(Engine& Runtime);
		static GameValue CurrentSetBonus(Engine& Runtime);
		static GameValue CurrentSlot(Engine& Runtime);
		static GameValue EquippedItem(Engine& Runtime, GameValue Index);
		static GameValue ExperienceForLevel(Engine& Runtime, GameValue HeroLevel);
		static GameValue FindSkillShortcut(Engine& Runtime, GameValue HeroSkill);
		static GameValue GetDifficulty(Engine& Runtime);
		static GameValue GetSlotValueAt(Engine& Runtime, GameValue Index);
		static GameValue Gold(Engine& Runtime);
		static bool HasAffixBoost(Engine& Runtime);
		static bool HasCompletedTutorial(Engine& Runtime);
		static bool HasHero(Engine& Runtime, GameValue Slot);
		static bool HasRewardBoost(Engine& Runtime);
		static GameValue HeroStatsAt(Engine& Runtime, GameValue Index);
		static GameValue HighestDifficulty(Engine& Runtime);
		static void Initialize(Engine& Runtime);
		static void InitializeSaveState(Engine& Runtime, GameValue Self);
		static void InitializeWarehouse(Engine& Runtime);
		static bool IsEquipped(Engine& Runtime, GameValue Equipment);
		static bool LoadHeroes(Engine& Runtime);
		static bool LoadSystem(Engine& Runtime);
		static GameValue PotionCapacity(Engine& Runtime);
		static GameValue PotionCount(Engine& Runtime);
		static GameValue ReadEquipment(Engine& Runtime, GameValue Index);
		static GameValue ReadHeroRecord(Engine& Runtime);
		static GameValue ReadProgress(Engine& Runtime);
		static GameValue ReadSkill(Engine& Runtime, GameValue Index);
		static GameValue ReadSlotSkill(Engine& Runtime, GameValue Index);
		static void ResetSlot(Engine& Runtime, GameValue Slot);
		static void SaveHeroes(Engine& Runtime);
		static void SaveSystem(Engine& Runtime);
		static void SelectSlot(Engine& Runtime, GameValue Slot);
		static void SetDifficulty(Engine& Runtime, GameValue Difficulty);
		static void SetPotionCount(Engine& Runtime, GameValue PotionCount);
		static void SetShortcut(Engine& Runtime, GameValue HeroSkill, GameValue Index);
		static void SetSlotProgress(Engine& Runtime, GameValue ProgressIndex);
		static void SetTownProgress(Engine& Runtime, GameValue TownProgress);
		static void SpendGold(Engine& Runtime, GameValue Index);
		static GameValue StoredItem(Engine& Runtime, GameValue Index);
		static bool StoreItem(Engine& Runtime, GameValue Equipment);
		static GameValue TownProgress(Engine& Runtime);
		static void UnlockDifficulty(Engine& Runtime, GameValue DifficultyIndex);
		static GameValue UnlockedDifficulty(Engine& Runtime);
		static void UpdateSkill(Engine& Runtime, GameValue HeroSkill);
};

class SceneLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Scene, GameValue EventType, GameValue ButtonMask);
		static void OnEnter(Engine& Runtime, GameValue Self);
		static void OnFadeComplete(Engine& Runtime, GameValue Self);
		static void OnLeave(Engine& Runtime, GameValue Self);
		static void OnResume(Engine& Runtime, GameValue Self);
		static void OnSuspend(Engine& Runtime, GameValue Self);
		static GameValue ParentScene(Engine& Runtime, GameValue Self);
		static void PrepareScene(Engine& Runtime, GameValue Self);
		static GameValue ScreenX(Engine& Runtime, GameValue Self);
		static GameValue ScreenY(Engine& Runtime, GameValue Self);
		static void StartShake(Engine& Runtime, GameValue Self, GameValue Amplitude, GameValue Axis);
		static void Tick(Engine& Runtime, GameValue Scene);
};

class SceneTransitionLogic
{
	public:
		static void BeginSceneFade(Engine& Runtime, GameValue Self, GameValue Scene, GameValue FadeTicks);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue HalfSize);
		static void FinishFade(Engine& Runtime, GameValue Self);
		static void PrepareSceneTransition(Engine& Runtime, GameValue Self, GameValue Scene);
		static void Tick(Engine& Runtime, GameValue Self);
};

class SelectionBorderLogic
{
	public:
		static void BuildSelectionBorder(Engine& Runtime,
			GameValue Self,
			GameValue OriginX,
			GameValue OriginY,
			GameValue BorderWidth,
			GameValue BorderHeight);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
};

class ShopPanelLogic
{
	public:
		static GameValue BagArea(Engine& Runtime, GameValue Self);
		static GameValue BagCell(Engine& Runtime, GameValue Self, GameValue BagSlot);
		static void BuildShopPanel(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue Cursor(Engine& Runtime, GameValue Self);
		static void DrawContent(Engine& Runtime, GameValue Panel, GameValue Context);
		static void DrawFooter(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue EquipmentArea(Engine& Runtime, GameValue Self);
		static GameValue EquippedCell(Engine& Runtime, GameValue Self, GameValue EquipmentSlot);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
		static void OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget);
		static void PositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex);
		static void SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex);
		static GameValue SelectedIndex(Engine& Runtime, GameValue Self);
		static GameValue StockArea(Engine& Runtime, GameValue Self);
		static GameValue Tab(Engine& Runtime, GameValue Self, GameValue TabIndex);
		static GameValue TabArea(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Panel);
};

class SkillsPanelLogic
{
	public:
		static void AddCursorFlash(Engine& Runtime, GameValue Self, GameValue SkillIndex);
		static void BuildSkillsPanel(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue Choice);
};

class SlidingPanelLogic
{
	public:
		static void BuildSlidingPanel(Engine& Runtime, GameValue Self);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class SoundPromptLogic
{
	public:
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static GameValue LoadResourceGroup(Engine& Runtime, GameValue Group);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void PrepareSoundPrompt(Engine& Runtime, GameValue Self);
};

class SpriteTransformLogic
{
	public:
		static GameValue Compose(Engine& Runtime, GameValue FirstTransform, GameValue SecondTransform);
		static void Initialize(Engine& Runtime);
		static void InitializeSpriteTransformState(Engine& Runtime, GameValue Self);
};

class StatComparisonLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
		static void InitializeStatComparisonState(
			Engine& Runtime, GameValue Self, GameValue CurrentStats, GameValue PreviewStats);
};

class StatisticsPanelLogic
{
	public:
		static void BuildStatisticsPanel(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue Choice);
};

class SystemMenuLogic
{
	public:
		static void BuildSystemMenu(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnChoice(Engine& Runtime, GameValue Menu, GameValue SourceMenu, GameValue SelectedLabel);
};

class TileMapLogic
{
	public:
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static GameValue GetColumns(Engine& Runtime, GameValue Self);
		static GameValue GetLayerAt(Engine& Runtime, GameValue Self);
		static GameValue GetPixelHeight(Engine& Runtime, GameValue Self);
		static GameValue GetPixelWidth(Engine& Runtime, GameValue Self);
		static GameValue GetResourceName(Engine& Runtime, GameValue Self);
		static GameValue GetRows(Engine& Runtime, GameValue Self);
		static GameValue GetTileHeight(Engine& Runtime, GameValue Self);
		static GameValue GetTileWidth(Engine& Runtime, GameValue Self);
		static void LoadTiles(Engine& Runtime, GameValue Self);
		static void ReadTileMapRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static void ReleaseTiles(Engine& Runtime, GameValue Self);
};

class TitleMenuLogic
{
	public:
		static void BuildTitleMenu(Engine& Runtime, GameValue Self);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void SelectAction(Engine& Runtime, GameValue Self, GameValue Selection);
};

class TitleSceneLogic
{
	public:
		static void PrepareTitleScene(Engine& Runtime, GameValue Self);
		static void ShowTitle(Engine& Runtime, GameValue Self);
};

class TownChoicesLogic
{
	public:
		static void Activate(Engine& Runtime, GameValue Panel, GameValue SelectedLabel);
		static void BuildTownChoices(Engine& Runtime,
			GameValue Self,
			GameValue TownDialogue,
			GameValue StringList,
			GameValue MenuWidth,
			GameValue MenuHeight);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
};

class TownCloudLogic
{
	public:
		static void BuildTownCloud(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Tick(Engine& Runtime, GameValue Self);
};

class TownControllerLogic
{
	public:
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void PrepareTownController(Engine& Runtime, GameValue Self);
		static void ShowGuide(Engine& Runtime, GameValue Self, GameValue GuideStep);
};

class TownDialogueLogic
{
	public:
		static void BuildTownDialogue(
			Engine& Runtime, GameValue Self, GameValue TownController, GameValue SpeakerIndex);
		static GameValue Controller(Engine& Runtime, GameValue Panel);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static GameValue Text(Engine& Runtime, GameValue Panel);
		static void Tick(Engine& Runtime, GameValue Self);
};

class TownLabelLogic
{
	public:
		static void BuildTownLabel(Engine& Runtime,
			GameValue Self,
			GameValue IncomingTownView,
			GameValue LocationIndex,
			GameValue OriginX,
			GameValue OriginY);
		static void Collapse(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Label, GameValue Context);
		static void Expand(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void Tick(Engine& Runtime, GameValue Self);
};

class TownMapLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Cursor, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void OnMove(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static void PrepareTownMap(
			Engine& Runtime, GameValue Self, GameValue TownView, GameValue OriginX, GameValue OriginY);
		static void SelectDestination(Engine& Runtime, GameValue Self, GameValue Index);
		static void SetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
};

class TownPanelLogic
{
	public:
		static void BuildTownPanel(Engine& Runtime, GameValue Self);
};

class TownParticleLogic
{
	public:
		static void BuildTownParticle(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Panel);
};

class TownSceneLogic
{
	public:
		static void EnterTown(Engine& Runtime, GameValue Self);
		static void LeaveTown(Engine& Runtime, GameValue Self);
		static void OnFadeComplete(Engine& Runtime, GameValue Self);
		static void PrepareTownScene(Engine& Runtime, GameValue Self);
};

class TownViewLogic
{
	public:
		static void BuildTownView(
			Engine& Runtime, GameValue Panel, GameValue TownController, GameValue Width, GameValue Height);
		static GameValue ChapterTargets(Engine& Runtime);
		static GameValue Controller(Engine& Runtime, GameValue TownView);
		static GameValue Coordinates(Engine& Runtime);
		static void DrawContent(Engine& Runtime, GameValue Panel, GameValue Context);
		static void FlashLocation(Engine& Runtime, GameValue Self, GameValue Index);
		static void Initialize(Engine& Runtime);
		static GameValue Labels(Engine& Runtime, GameValue TownView);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void ShowGuide(Engine& Runtime, GameValue Self, GameValue GuideStep);

	protected:
		static GameValue TargetCoordinates(Engine& Runtime);
};

class TradePreviewLogic
{
	public:
		static void BuildTradePreview(
			Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetBuying(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetGambling(Engine& Runtime, GameValue Self);
		static void ShowItem(Engine& Runtime, GameValue Self, GameValue Equipment);
};

class TutorialLogic
{
	public:
		static void AddDirectionPrompt(Engine& Runtime, GameValue Self);
		static bool AdvancePrompt(Engine& Runtime, GameValue Self);
		static bool CanReturnToTown(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void EnterStage(Engine& Runtime, GameValue Self, GameValue InTutorialStage);
		static bool HandleInput(Engine& Runtime, GameValue Tutorial, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void InitializeTutorialState(Engine& Runtime, GameValue Self, GameValue StageIndex);
		static void LoadBattlefield(Engine& Runtime, GameValue Self);
		static void PrepareEncounter(Engine& Runtime, GameValue Self);
		static void SetupBattleHud(Engine& Runtime, GameValue Self);
		static void ShowPage(Engine& Runtime, GameValue Self, GameValue Index);
		static void SpawnWave(Engine& Runtime, GameValue Self, GameValue WaveIndex);
		static void Tick(Engine& Runtime, GameValue Self);
};

class UndeadAppLogic
{
	public:
		static void DestroyApp(Engine& Runtime, GameValue Self, GameValue);
		static void InitializeUndeadAppState(Engine& Runtime, GameValue Self);
		static void PauseApp(Engine& Runtime, GameValue Self);
		static void StartApp(Engine& Runtime, GameValue Self);
};

class GameFontsLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void InitializeGameFontsState(Engine& Runtime, GameValue Self);
};

class ImageFactoryLogic
{
	public:
		static void Initialize(Engine& Runtime);
};

class CanvasDefaultsLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void InitializeCanvasDefaultsState(Engine& Runtime, GameValue Self);
};

class BackgroundLayerLogic
{
	public:
		static void DrawContent(Engine& Runtime,
			GameValue Self,
			GameValue Context,
			GameValue X,
			GameValue Y,
			GameValue ViewportWidth,
			GameValue ViewportHeight);
		static GameValue GetEntryCount(Engine& Runtime, GameValue Self);
		static GameValue GetHeight(Engine& Runtime, GameValue Self);
		static GameValue GetImageIndexAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetResourceAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetTransformAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetWidth(Engine& Runtime, GameValue Self);
		static GameValue GetXAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetYAt(Engine& Runtime, GameValue Self, GameValue Index);
		static void LoadImages(Engine& Runtime, GameValue Self);
		static void ReadBackgroundLayerRecord(
			Engine& Runtime, GameValue Self, GameValue IncomingBackgroundLayerSet, GameValue DataInputStream);
		static void ReleaseImages(Engine& Runtime, GameValue Self);
};

class MapTileLogic
{
	public:
		static void DrawContent(Engine& Runtime,
			GameValue Self,
			GameValue Context,
			GameValue X,
			GameValue Y,
			GameValue RegionWidth,
			GameValue RegionHeight,
			GameValue CropWidth,
			GameValue CropHeight);
		static GameValue GetTile(Engine& Runtime, GameValue Self, GameValue Column, GameValue Row);
		static void LoadImageResource(Engine& Runtime, GameValue Self);
		static void ReadMapTileRecord(Engine& Runtime, GameValue Self, GameValue TileMap, GameValue DataInputStream);
		static void ReleaseImage(Engine& Runtime, GameValue Self);
		static void SetTile(Engine& Runtime, GameValue Self, GameValue Column, GameValue Row, GameValue TileIndex);
};

class BackgroundStripLogic
{
	public:
		static void DrawChildren(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void InitializeBackgroundStripState(
			Engine& Runtime, GameValue Self, GameValue IncomingLayerViewport, GameValue BackgroundLayer);
};

class LayerViewportLogic
{
	public:
		static GameValue BottomEdge(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetLayerSet(Engine& Runtime, GameValue Self);
		static GameValue GetStripAt(Engine& Runtime, GameValue Self, GameValue Index);
		static void InitializeLayerViewportState(Engine& Runtime,
			GameValue Self,
			GameValue BackgroundLayerSet,
			GameValue ViewportWidth,
			GameValue ViewportHeight);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static GameValue RightEdge(Engine& Runtime, GameValue Self);
		static void ScrollTo(Engine& Runtime, GameValue Self, GameValue ScrollOffset);
};

class TileViewportLogic
{
	public:
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetTileMap(Engine& Runtime, GameValue Self);
		static void InitializeTileViewportState(Engine& Runtime, GameValue Self, GameValue TileMap);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void SetTileMap(Engine& Runtime, GameValue Self, GameValue TileMap);
};

class ViewCoordinatesLogic
{
	public:
		static void InitializeViewCoordinatesState(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static void ResetViewport(Engine& Runtime, GameValue Self);
};

class HeroStatLineLogic
{
	public:
		static void BuildHeroStatLine(Engine& Runtime,
			GameValue Self,
			GameValue HeroStats,
			GameValue AttributeIndex,
			GameValue OriginX,
			GameValue OriginY);
		static bool IsEnabled(Engine& Runtime, GameValue Self);
		static void SetHeroStats(Engine& Runtime, GameValue Self, GameValue HeroStats);
};

class RankHistoryLogic
{
	public:
		static void BuildRankHistory(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class ChapterDialogueLogic
{
	public:
		static void BuildChapterDialogue(Engine& Runtime, GameValue Self, GameValue TownView, GameValue LineIndex);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class BackPanelLogic
{
	public:
		static void BuildBackPanel(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class EquipmentSlotsLogic
{
	public:
		static void BuildEquipmentSlots(Engine& Runtime, GameValue Self);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue List, GameValue SelectedLabel);
		static void OnSelection(Engine& Runtime, GameValue Self, GameValue ChoiceList, GameValue SelectedSlot);
};

class StatWidgetLogic
{
	public:
		static void BuildStatWidget(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
};

class QuestDialogueLogic
{
	public:
		static void ApplyQuestReward(Engine& Runtime, GameValue Self, GameValue Quest);
		static void BuildQuestDialogue(Engine& Runtime, GameValue Self, GameValue DialogueStep);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetDialogueIndex(Engine& Runtime, GameValue Self);
		static GameValue GetTextProgress(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void LoadDialogue(Engine& Runtime, GameValue Self, GameValue Index);
		static void OnActivate(Engine& Runtime, GameValue Self);
		static void OnDialogueFinished(Engine& Runtime, GameValue Self);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void SetDialogueIndex(Engine& Runtime, GameValue Self, GameValue NewDialogueIndex);
};

class PanelChoicesLogic
{
	public:
		static void AddEquipmentSlot(Engine& Runtime, GameValue Self, GameValue SlotIndex);
		static void BuildPanelChoices(Engine& Runtime,
			GameValue Self,
			GameValue Panel,
			GameValue Vector,
			GameValue PanelWidth,
			GameValue PanelHeight);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue SelectedEquipment(Engine& Runtime, GameValue Self);
		static void SelectionChanged(
			Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection);
		static void SelectNext(Engine& Runtime, GameValue Self);
		static void SelectPrevious(Engine& Runtime, GameValue Self);
		static void SetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetOptions(Engine& Runtime, GameValue Self, GameValue Vector);
};

class PanelIconsLogic
{
	public:
		static void BuildPanelIcons(Engine& Runtime, GameValue Self, GameValue IconOffset);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
};

class SkillActionsLogic
{
	public:
		static void BuildSkillActions(Engine& Runtime,
			GameValue Self,
			GameValue Panel,
			GameValue StringList,
			GameValue OriginX,
			GameValue OriginY,
			GameValue HeroSkill);
		static void HandleSkillChoice(Engine& Runtime, GameValue Self, GameValue Text);
		static void Initialize(Engine& Runtime);
};

class StatPainterLogic
{
	public:
		static void BuildStatPainter(Engine& Runtime, GameValue Self);
		static void DrawContent(Engine& Runtime, GameValue Context, GameValue X, GameValue Y);
		static void Initialize(Engine& Runtime);
};

class AttributeWidgetLogic
{
	public:
		static void BuildAttributeWidget(Engine& Runtime, GameValue Self, GameValue OriginX);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
};

class WorldOverlayLogic
{
	public:
		static void BuildWorldOverlay(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class FloorPickerLogic
{
	public:
		static void BuildFloorPicker(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void SelectFloor(Engine& Runtime, GameValue Self, GameValue FloorIndex);
};

class StagePreviewLogic
{
	public:
		static void BuildStagePreview(Engine& Runtime, GameValue Self, GameValue StageIndex);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnSelection(Engine& Runtime, GameValue Self, GameValue IncomingChoiceList, GameValue Index);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class StageChoicesLogic
{
	public:
		static void Activate(Engine& Runtime, GameValue Self, GameValue Text);
		static void BuildStageChoices(Engine& Runtime,
			GameValue Self,
			GameValue Panel,
			GameValue StringList,
			GameValue PanelWidth,
			GameValue PanelHeight,
			GameValue CurrentChoice,
			GameValue Enabled);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void SelectionChanged(
			Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection);
};

class WorldRouteLogic
{
	public:
		static void BuildWorldRoute(
			Engine& Runtime, GameValue Self, GameValue WorldMap, GameValue OriginX, GameValue OriginY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetSelectedStage(Engine& Runtime, GameValue Self);
		static void OnMove(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static void SelectStage(Engine& Runtime, GameValue Self, GameValue Index);
		static void SetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
};

class WorldMapLogic
{
	public:
		static void AddCursorFlash(Engine& Runtime, GameValue Self, GameValue Index);
		static void BuildWorldMap(
			Engine& Runtime, GameValue Self, GameValue IncomingWorldOverlay, GameValue MapWidth, GameValue MapHeight);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetStageCoordinates(Engine& Runtime);
		static GameValue GetStageNames(Engine& Runtime, GameValue WorldMap);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
};

class StageNameLogic
{
	public:
		static void BuildStageName(Engine& Runtime,
			GameValue Self,
			GameValue IncomingWorldMap,
			GameValue NameIndex,
			GameValue OriginX,
			GameValue OriginY);
		static void ClearHighlight(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void EnableHighlight(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void Tick(Engine& Runtime, GameValue Self);
};

class StoryDefinitionLogic
{
	public:
		static void ReadStoryDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class ItemAttributeDefinitionLogic
{
	public:
		static void ReadItemAttributeDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class ItemDescriptorLogic
{
	public:
		static void ReadItemDescriptorRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class EquipmentDefinitionLogic
{
	public:
		static void ReadEquipmentDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class SkillGrowthLogic
{
	public:
		static void ReadSkillGrowthRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class EncounterDefinitionLogic
{
	public:
		static void ReadEncounterDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class ItemModifierLogic
{
	public:
		static void ReadItemModifierRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class EnemyDefinitionLogic
{
	public:
		static void ReadEnemyDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class ItemGradeDefinitionLogic
{
	public:
		static void ReadItemGradeDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class StageDefinitionLogic
{
	public:
		static void ReadStageDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class HeroDefinitionLogic
{
	public:
		static void ReadHeroDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class BackdropDefinitionLogic
{
	public:
		static void ReadBackdropDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class SkillDefinitionLogic
{
	public:
		static void ReadSkillDefinitionRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
};

class GaugeSegmentLogic
{
	public:
		static void BuildGaugeSegment(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue DigitCount,
			GameValue OriginX,
			GameValue OriginY,
			GameValue FillMode);
		static GameValue BuildNumericGauge(
			Engine& Runtime, GameValue DisplayedNumber, GameValue DigitCount, GameValue OriginX, GameValue OriginY);
		static GameValue BuildTextGauge(Engine& Runtime, GameValue Text, GameValue OriginX, GameValue OriginY);
		static GameValue DigitHeight(Engine& Runtime, GameValue Self);
		static GameValue DigitWidth(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex);
		static GameValue GetFill(Engine& Runtime, GameValue Self);
		static void SetDigits(Engine& Runtime, GameValue Self, GameValue Text);
		static void SetFill(Engine& Runtime, GameValue Self, GameValue NewFill);
};

class AnimatedGaugeLogic
{
	public:
		static void BuildAnimatedGauge(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue DigitCount,
			GameValue OriginX,
			GameValue OriginY,
			GameValue FillMode);
		static void Tick(Engine& Runtime, GameValue Self);
};

class GaugeFillLogic
{
	public:
		static void BuildGaugeFill(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue DigitCount,
			GameValue OriginX,
			GameValue OriginY,
			GameValue FillMode);
		static GameValue DigitHeight(Engine& Runtime, GameValue Self);
		static GameValue DigitWidth(Engine& Runtime, GameValue Self);
		static void DrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex);
};

class GaugeLeftLogic
{
	public:
		static void BuildGaugeLeft(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue OriginX, GameValue OriginY, GameValue FillMode);
		static GameValue DigitHeight(Engine& Runtime, GameValue Self);
		static GameValue DigitWidth(Engine& Runtime, GameValue Self);
		static void DrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex);
};

class GaugeRightLogic
{
	public:
		static void BuildGaugeRight(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue DigitCount,
			GameValue OriginX,
			GameValue OriginY,
			GameValue FillMode);
		static GameValue DigitHeight(Engine& Runtime, GameValue Self);
		static GameValue DigitWidth(Engine& Runtime, GameValue Self);
		static void DrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex);
};

class MenuIconLogic
{
	public:
		static void BuildMenuIcon(
			Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY, GameValue FrameIndex);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Tick(Engine& Runtime, GameValue Self);
};

class HeroRecordLogic
{
	public:
		static void BuildHeroRecord(Engine& Runtime, GameValue Self);
		static GameValue GetDefeatCount(Engine& Runtime, GameValue Self);
		static GameValue GetRecordAt(Engine& Runtime, GameValue Self, GameValue Index);
		static bool GetUnlockedFlagAt(Engine& Runtime, GameValue Self, GameValue Index);
		static void ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static void SetDefeatCount(Engine& Runtime, GameValue Self, GameValue NewDefeatCount);
		static void SetFlag(Engine& Runtime, GameValue Self, GameValue Index);
		static void SetRecordCounter(Engine& Runtime, GameValue Self, GameValue Index);
		static void SetRecordValue(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue TotalDefeats(Engine& Runtime, GameValue Self);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class HeroRecordPanelLogic
{
	public:
		static void BuildHeroRecordPanel(Engine& Runtime, GameValue Self, GameValue HeroStats);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
};

class AttributeBarLogic
{
	public:
		static void BuildAttributeBar(Engine& Runtime, GameValue Self, GameValue HeroStats);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
		static void SetHero(Engine& Runtime, GameValue Self, GameValue HeroStats);
};

class HeroLevelBarLogic
{
	public:
		static void BuildHeroLevelBar(Engine& Runtime, GameValue Self, GameValue HeroStats);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
		static void SetHero(Engine& Runtime, GameValue Self, GameValue HeroStats);
};

class HeroStatsTextLogic
{
	public:
		static void BuildHeroStatsText(
			Engine& Runtime, GameValue Self, GameValue HeroStats, GameValue ContentWidth, GameValue ContentHeight);
};

class UpgradeStatsLogic
{
	public:
		static void BuildUpgradeStats(Engine& Runtime, GameValue Self, GameValue HeroStats);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
		static void SetHero(Engine& Runtime, GameValue Self, GameValue HeroStats);
};

class StatLineLogic
{
	public:
		static void BuildStatLine(Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
};

class SkillLevelLabelLogic
{
	public:
		static void BuildSkillLevelLabel(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
};

class SkillGaugeLogic
{
	public:
		static void BuildSkillGauge(Engine& Runtime, GameValue Self, GameValue HeroStats);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
		static void SetHero(Engine& Runtime, GameValue Self, GameValue HeroStats);
};

class SkillCostLabelLogic
{
	public:
		static void BuildSkillDescription(
			Engine& Runtime, GameValue Self, GameValue HeroSkill, GameValue ContentWidth, GameValue ContentHeight);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
};

class SkillLabelLogic
{
	public:
		static void BuildSkillLabel(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetSkill(Engine& Runtime, GameValue Self);
		static void SetSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
};

class ItemSummaryLogic
{
	public:
		static void BuildItemSummary(Engine& Runtime,
			GameValue Self,
			GameValue Equipment,
			GameValue CellX,
			GameValue CellY,
			GameValue BoxWidth,
			GameValue BoxHeight);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetItem(Engine& Runtime, GameValue Self, GameValue Equipment);
};

class ItemAttributeLogic
{
	public:
		static GameValue AccuracyBonus(Engine& Runtime, GameValue Self);
		static void AssignAttributeAmount(
			Engine& Runtime, GameValue Self, GameValue AttributeKind, GameValue Magnitude);
		static void ClearAffix(Engine& Runtime, GameValue Self);
		static void CopyAttribute(Engine& Runtime, GameValue Self, GameValue ItemAttribute);
		static void CopyFrom(Engine& Runtime, GameValue Self, GameValue ItemAttribute);
		static GameValue CreateItemAttribute(Engine& Runtime, GameValue Index);
		static GameValue CriticalChanceBonus(Engine& Runtime, GameValue Self);
		static GameValue CriticalDamageBonus(Engine& Runtime, GameValue Self);
		static GameValue DefenseBonus(Engine& Runtime, GameValue Self);
		static GameValue DemonDamageBonus(Engine& Runtime, GameValue Self);
		static GameValue DemonReduction(Engine& Runtime, GameValue Self);
		static void DrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue AnchorMode);
		static void DrawFormattedAttribute(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static GameValue DropRateBonus(Engine& Runtime, GameValue Self);
		static GameValue EvasionBonus(Engine& Runtime, GameValue Self);
		static GameValue FireBonus(Engine& Runtime, GameValue Self);
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue FormatDescription(Engine& Runtime, GameValue Self, GameValue Enabled);
		static GameValue GetAmount(Engine& Runtime, GameValue Self);
		static GameValue GetKind(Engine& Runtime, GameValue Self);
		static GameValue HealthBonus(Engine& Runtime, GameValue Self);
		static GameValue IceBonus(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static bool IsEmptyAttribute(Engine& Runtime, GameValue Self);
		static bool IsKind(Engine& Runtime, GameValue Self, GameValue AttributeKind);
		static GameValue LifeSteal(Engine& Runtime, GameValue Self);
		static GameValue LightningBonus(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static GameValue NameColor(Engine& Runtime, GameValue Self);
		static GameValue OutlineColor(Engine& Runtime, GameValue Self);
		static GameValue ResourceRecoveryBonus(Engine& Runtime, GameValue Self);
		static void SetKind(Engine& Runtime, GameValue Self, GameValue NewKind);
		static GameValue SkillLevelBonus(Engine& Runtime, GameValue Self);
		static GameValue StunChance(Engine& Runtime, GameValue Self);
		static GameValue UndeadDamageBonus(Engine& Runtime, GameValue Self);
		static GameValue UndeadReduction(Engine& Runtime, GameValue Self);
		static GameValue WeaponDamageBonus(Engine& Runtime, GameValue Self);
};

class AttributeTableLogic
{
	public:
		static void AssignSetBonus(Engine& Runtime, GameValue Attribute, GameValue Set);
		static void BuildAttributeTable(Engine& Runtime, GameValue Self);
		static GameValue GetAttribute(Engine& Runtime, GameValue Self);
		static GameValue GetAttributeCount(Engine& Runtime, GameValue Self);
		static void SelectAttribute(Engine& Runtime, GameValue Self, GameValue SetBonusIndex);
};

class FramedItemCellLogic
{
	public:
		static void BuildFramedItemCell(
			Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
};

class ItemPreviewCellLogic
{
	public:
		static void BuildItemPreviewCell(Engine& Runtime,
			GameValue Self,
			GameValue Equipment,
			GameValue CellX,
			GameValue CellY,
			GameValue CellWidth,
			GameValue CellHeight);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
};

class ItemIconLogic
{
	public:
		static void BuildItemIcon(
			Engine& Runtime, GameValue Self, GameValue Equipment, GameValue IconX, GameValue IconY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetEquipment(Engine& Runtime, GameValue Self, GameValue Equipment);
};

class EquipmentSlotLogic
{
	public:
		static void BuildEquipmentSlot(Engine& Runtime, GameValue Self, GameValue Equipment);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetEquipment(Engine& Runtime, GameValue Self);
		static void SetEquipment(Engine& Runtime, GameValue Self, GameValue Equipment);
};

class StatSymbolsLogic
{
	public:
		static void BuildStatSymbols(Engine& Runtime, GameValue Self);
		static void DrawStatSymbol(Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue SymbolCode);
		static void Initialize(Engine& Runtime);
};

class ProgressDataLogic
{
	public:
		static void AdvanceChapter(Engine& Runtime, GameValue Self);
		static void BuildProgressData(Engine& Runtime, GameValue Self);
		static GameValue Chapter(Engine& Runtime, GameValue Self);
		static GameValue DifficultyProgress(Engine& Runtime, GameValue Self);
		static void ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static void RecordCompletion(Engine& Runtime, GameValue Self, GameValue Index, GameValue StageIndex);
		static void SetChapter(Engine& Runtime, GameValue Self, GameValue ChapterIndex);
		static GameValue StageProgress(Engine& Runtime, GameValue Self, GameValue Index);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class HeroSkillLogic
{
	public:
		static void AssignSkillDefinition(Engine& Runtime, GameValue Self, GameValue SkillIndex, GameValue);
		static GameValue Description(Engine& Runtime, GameValue Skill);
		static GameValue DrawDescription(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue OriginX, GameValue OriginY);
		static void DrawSkillIcon(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static void DrawSkillLevel(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static void DrawSkillRequirements(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static GameValue EffectiveLevel(Engine& Runtime, GameValue Self);
		static GameValue GetLevel(Engine& Runtime, GameValue Self);
		static GameValue GetSkillIndex(Engine& Runtime, GameValue Self);
		static bool HasCostFlag(Engine& Runtime, GameValue Self);
		static bool HasShortcutFlag(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static GameValue LookupGrowth(Engine& Runtime, GameValue Self, GameValue EffectColumn, GameValue SkillLevel);
		static GameValue Name(Engine& Runtime, GameValue Self);
		static GameValue Prerequisite(Engine& Runtime, GameValue Self);
		static GameValue PrerequisiteLevel(Engine& Runtime, GameValue Self);
		static void ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static GameValue RequiredLevel(Engine& Runtime, GameValue Self);
		static GameValue ScaledSkillValue(Engine& Runtime, GameValue Skill);
		static void SetLevel(Engine& Runtime, GameValue Self);
		static void Upgrade(Engine& Runtime, GameValue Self);
		static GameValue ValueAtLevel(Engine& Runtime, GameValue Self, GameValue ParameterIndex);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class WarehouseDataLogic
{
	public:
		static void BuildWarehouseData(Engine& Runtime, GameValue Self);
		static void ReadRecord(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static GameValue ToString(Engine& Runtime, GameValue Self);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class RockEffectLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void SpawnRockEffect(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue OffsetX,
			GameValue StartTick,
			GameValue Lifetime);
		static void Tick(Engine& Runtime, GameValue Self);
};

class EnemyProjectileLogic
{
	public:
		static void ResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest);
		static void SpawnEnemyProjectile(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text);
};

class BossVolleyLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnBossVolley(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ChainedOrbLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage);
		static void ResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest);
		static void SpawnChainedOrb(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation,
			GameValue Facing,
			GameValue Direction);
};

class BossOrbLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnBossOrb(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ShadowProjectileLogic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnShadowProjectile(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing);
};

class BossDeathLogic
{
	public:
		static void SpawnBossDeath(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation);
		static void SpawnBossRemains(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY);
};

class BossBoltLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnBossBolt(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing);
		static void Tick(Engine& Runtime, GameValue Self);
};

class FlameSpriteLogic
{
	public:
		static bool IsDrawEnabled(Engine& Runtime, GameValue Self);
		static bool IsVisible(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void SpawnFlameSprite(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue InitialAction);
};

class EnemyArrowLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnEnemyArrow(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Facing,
			GameValue HorizontalSpeed,
			GameValue BaseDamage);
		static void Tick(Engine& Runtime, GameValue Self);
};

class OrbProjectileLogic
{
	public:
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SetMoveSpeed(Engine& Runtime, GameValue Self, GameValue MoveSpeed);
		static void SpawnOrbProjectile(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation,
			GameValue Facing,
			GameValue Direction);
		static void Tick(Engine& Runtime, GameValue Self);
};

class EnemySpawnLogic
{
	public:
		static void SpawnEnemySpawn(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY);
};

class SummonSpriteLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
		static void SpawnSummonSprite(Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue SpawnY);
};

class BossSpriteLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void SpawnBossSprite(Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue SpawnY);
};

class BossStrikeLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnBossStrike(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing);
		static void StartAction(Engine& Runtime, GameValue Self, GameValue Action);
};

class BossSparkLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnBossSpark(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Facing,
			GameValue OriginX);
		static void Tick(Engine& Runtime, GameValue Self);
};

class BossShotLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnBossShot(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue ShotStep);
};

class BossFlameTrailLogic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnBossFlameTrail(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue TrailIndex);
};

class BlastProjectileLogic
{
	public:
		static void SpawnBlastProjectile(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY);
};

class MonsterSpawnLogic
{
	public:
		static void SpawnMonsterSpawn(Engine& Runtime, GameValue Self, GameValue Combatant);
		static void SpawnRelativeToMonster(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue OffsetX, GameValue OffsetY);
};

struct ProjectileStep
{
	GameValue CenterX;
	GameValue CenterY;
	GameValue HalfWidth;
	GameValue HalfLane;
	bool AtEdge;
};

class AreaAttackLogic
{
	public:
		static ProjectileStep Advance(Engine& Runtime, GameValue Self, GameValue X, GameValue Y);
		static ProjectileStep AdvanceStraight(Engine& Runtime, GameValue Self, GameValue Speed);
		static void BindAreaEffect(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text);
		static void CollectTargets(Engine& Runtime, GameValue Self);
		static void RemoveTarget(Engine& Runtime, GameValue Self, GameValue Combatant);
		static void ResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest);
		static void SpawnAreaAttack(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text, GameValue Vector);
};

class HeroGlowLogic
{
	public:
		static void SpawnHeroGlow(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation,
			GameValue InitialAction);
		static void Tick(Engine& Runtime, GameValue Self);
};

class BladeAttackLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage);
		static void SpawnBladeAttack(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ArrowAttackLogic
{
	public:
		static GameValue CreateSweep(Engine& Runtime, GameValue Arrow, GameValue Start, GameValue Last);
		static bool HasSkillBonus(Engine& Runtime);
		static void LaunchHunterArrow(Engine& Runtime,
			GameValue Arrow,
			GameValue Archer,
			GameValue X,
			GameValue Lane,
			GameValue Height,
			GameValue Facing,
			GameValue Speed);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage);
		static void SetHitOptions(Engine& Runtime,
			GameValue Self,
			GameValue EnableFirstHit,
			GameValue EnableSecondHit,
			GameValue EnableThirdHit);
		static bool ShouldStopAfterHit(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Arrow);
};

class FireAttackLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnFireAttack(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation,
			GameValue Facing);
};

class SmokeEffectLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SpawnGroundSmoke(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue RadialSpeed,
			GameValue Angle);
		static void SpawnImpactSmoke(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY);
		static void SpawnSmokeEffect(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation,
			GameValue RadialSpeed,
			GameValue Angle);
		static void Tick(Engine& Runtime, GameValue Self);
};

class BladeWaveLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnBladeWave(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing);
		static void Tick(Engine& Runtime, GameValue Self);
};

class FireBurstLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void SpawnFireBurst(Engine& Runtime, GameValue Self, GameValue Combatant);
};

class FireWaveLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnFireWave(Engine& Runtime, GameValue Self, GameValue Combatant);
		static void Tick(Engine& Runtime, GameValue Self);
};

class FireTrailLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void SpawnFireTrail(Engine& Runtime, GameValue Self, GameValue Combatant);
};

class ImpactTrailLogic
{
	public:
		static void SpawnImpactTrail(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue TrailFrame, GameValue Facing);
		static void Tick(Engine& Runtime, GameValue Self);
};

class AttackEffectLogic
{
	public:
		static void ClearActive(Engine& Runtime, GameValue Self);
		static void InitializeAttackEffectState(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime);
		static void ResolveHits(Engine& Runtime, GameValue Self, GameValue IncomingHitTest);
		static bool ShouldStopAfterHit(Engine& Runtime, GameValue Self);
		static bool TryHit(Engine& Runtime, GameValue Self, GameValue Hit, GameValue Target);
};

class MeteorSpellLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnMeteorSpell(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue StartX,
			GameValue StartY,
			GameValue Direction);
		static void Tick(Engine& Runtime, GameValue Self);
};

class SmokeCloudLogic
{
	public:
		static void SpawnImmediateCloud(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation,
			GameValue OriginX,
			GameValue OriginY);
		static void SpawnSmokeCloud(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Elevation,
			GameValue RadialSpeed,
			GameValue Angle,
			GameValue RiseSpeed);
		static void Tick(Engine& Runtime, GameValue Self);
};

class IceShardLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnIceShard(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing);
};

class FireBlastLogic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnFireBlast(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Vector, GameValue SpawnX, GameValue SpawnY);
};

class FireSpellLogic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnFireSpell(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Direction);
};

class IceBurstLogic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnIceBurst(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue SpawnX, GameValue SpawnY, GameValue Facing);
};

class BossFlameLogic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnBossFlame(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue RemainingStrikes);
};

class IceProjectileLogic
{
	public:
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static bool OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue ElapsedTime);
		static void SpawnIceProjectile(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue Direction);
		static void Tick(Engine& Runtime, GameValue Self);
};

class HitEffectLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void SpawnHitEffect(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue ImpactX, GameValue ImpactY);
};

class SlashEffectLogic
{
	public:
		static bool IsDrawEnabled(Engine& Runtime, GameValue Self);
		static void SpawnBasicSlash(
			Engine& Runtime, GameValue Self, GameValue Combatant, GameValue ActionIndex, GameValue Facing);
		static void SpawnDirectionalSlash(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue OffsetY,
			GameValue ActionIndex,
			GameValue Facing);
		static void SpawnSlashEffect(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue OffsetX,
			GameValue OffsetY,
			GameValue ActionIndex,
			GameValue Facing);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ScreenEffectLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SpawnScreenEffect(Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY);
};

class LootLayerLogic
{
	public:
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void InitializeLootLayerState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue GroundItem);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnTick(Engine& Runtime, GameValue Drop);
		static void PlaceEquipmentDrop(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Equipment,
			GameValue GroundX,
			GameValue GroundY);
		static void SetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
};

class GroundLabelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void InitializeGroundLabelState(
			Engine& Runtime, GameValue Self, GameValue LabelIndex, GameValue OriginX, GameValue OriginY);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ExitGateLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetGateState(Engine& Runtime, GameValue Self);
		static void InitializeExitGateState(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Orientation,
			GameValue AnchorX,
			GameValue AnchorY,
			GameValue OffsetX,
			GameValue OffsetY,
			GameValue Enabled);
		static bool IsReady(Engine& Runtime, GameValue Self);
		static void Open(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
};

class CoinSpriteLogic
{
	public:
		static void InitializeCoinSpriteState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue CombatPoint);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Coin);
};

class CombatPointLogic
{
	public:
		static bool ContainsPoint(Engine& Runtime, GameValue Self, GameValue Point);
		static GameValue GetPointType(Engine& Runtime, GameValue Self);
		static GameValue GetPosition(Engine& Runtime, GameValue Self);
		static void InitializeCombatPointState(
			Engine& Runtime, GameValue Self, GameValue PointType, GameValue Origin, GameValue Destination);
};

class BattleDialogueLogic
{
	public:
		static void AdvanceDialogue(Engine& Runtime, GameValue Self);
		static void ApplyQuestReward(Engine& Runtime, GameValue Self, GameValue Quest);
		static void LoadDialogue(Engine& Runtime, GameValue Self, GameValue DialogueStep);
		static void OnActivate(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void PrepareBattleDialogue(Engine& Runtime, GameValue Self, GameValue Combat, GameValue DialogueStep);
};

class LevelIndicatorLogic
{
	public:
		static void BuildLevelIndicator(
			Engine& Runtime, GameValue Self, GameValue IncomingBattleHud, GameValue HeroLevel);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetLevel(Engine& Runtime, GameValue Self, GameValue HeroLevel);
};

class DungeonMapLogic
{
	public:
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void PrepareDungeonMap(Engine& Runtime, GameValue Self, GameValue DungeonTiles);
};

class RetreatPanelLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue Choice);
		static void PrepareRetreatPanel(Engine& Runtime, GameValue Self, GameValue IncomingCombat);
		static void SetPhase(Engine& Runtime, GameValue Self);
};

class MapBannerLogic
{
	public:
		static void BuildMapBanner(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetMapName(Engine& Runtime, GameValue Self, GameValue NewMapName);
};

class LootMessageLogic
{
	public:
		static void AddNotification(Engine& Runtime, GameValue Self);
		static void BuildLootMessage(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue LabelX,
			GameValue DisplayTicks,
			GameValue Enabled);
		static bool CheckEquipmentB(Engine& Runtime, GameValue Self);
		static GameValue CreateBounds(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue MessageHeight(Engine& Runtime, GameValue Self);
		static GameValue MessageWidth(Engine& Runtime, GameValue Self);
};

class StageResultsLogic
{
	public:
		static void AddCursorFlash(Engine& Runtime, GameValue Self, GameValue Index);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void PrepareStageResults(Engine& Runtime, GameValue Self, GameValue Dungeon);
		static void SetPhase(Engine& Runtime, GameValue Self);
		static void ShowResults(Engine& Runtime, GameValue Self);
};

class BattleHotbarLogic
{
	public:
		static void BuildBattleHotbar(
			Engine& Runtime, GameValue Self, GameValue IncomingCombat, GameValue IncomingEnemyActor);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext);
		static GameValue GetEnemy(Engine& Runtime, GameValue Self);
		static GameValue GetHotbarImage(Engine& Runtime, GameValue BattleHotbar);
		static GameValue GetIconRows(Engine& Runtime);
		static GameValue GetSlotValues(Engine& Runtime);
		static void Initialize(Engine& Runtime);
		static bool IsDrawEnabled(Engine& Runtime, GameValue Self);
		static GameValue ScreenY(Engine& Runtime, GameValue Self);
		static void ShowEnemy(Engine& Runtime, GameValue Self, GameValue EnemyActor);
};

class ExperienceBarLogic
{
	public:
		static void BuildExperienceBar(Engine& Runtime, GameValue Self, GameValue BattleHud);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
};

class HealthBarLogic
{
	public:
		static void BuildHealthBar(Engine& Runtime, GameValue Self, GameValue BattleHotbar);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Refresh(Engine& Runtime, GameValue Self);
};

class HeroMarkerLogic
{
	public:
		static void BuildHeroMarker(Engine& Runtime, GameValue Self, GameValue BattleHud);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ComboDisplayLogic
{
	public:
		static void BuildComboDisplay(Engine& Runtime, GameValue Self, GameValue Combat);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Increment(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void SetCombo(Engine& Runtime, GameValue Self, GameValue ComboCount);
};

class BattleHudLogic
{
	public:
		static void BuildBattleHud(Engine& Runtime, GameValue Self, GameValue IncomingCombat, GameValue HeroActor);
		static GameValue GetHero(Engine& Runtime, GameValue Self);
		static GameValue GetHudImage(Engine& Runtime, GameValue BattleHud);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void SetLevel(Engine& Runtime, GameValue Self, GameValue HeroLevel);
};

class PotionButtonLogic
{
	public:
		static void BuildPotionButton(Engine& Runtime, GameValue Self, GameValue Combat, GameValue HeroActor);
		static void CycleShortcut(Engine& Runtime, GameValue Self);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
		static void SelectShortcut(Engine& Runtime, GameValue Self, GameValue ShortcutIndex);
};

class TargetMarkerLogic
{
	public:
		static void BuildTargetMarker(Engine& Runtime, GameValue Self, GameValue BattleHud);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Tick(Engine& Runtime, GameValue Self);
};

class LevelUpEffectLogic
{
	public:
		static void SpawnLevelUpEffect(Engine& Runtime, GameValue Self, GameValue Combatant);
		static void Tick(Engine& Runtime, GameValue Self);
};

class EnemyPattern23Logic
{
	public:
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue ElapsedTime);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern23(Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant);
		static void StartAttack(Engine& Runtime, GameValue Self);
};

class EnemyPattern20Logic
{
	public:
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern20(Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant);
		static void StartAttack(Engine& Runtime, GameValue Self);
};

class EnemyPattern18Logic
{
	public:
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern18(Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant);
		static void StartAttack(Engine& Runtime, GameValue Self);
};

class EnemyPattern15Logic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern15(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue DefinitionIndex,
			GameValue AnimationVariant,
			GameValue,
			GameValue RankIndex);
};

class EnemyPattern6Logic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern6(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue DefinitionIndex,
			GameValue AnimationVariant,
			GameValue,
			GameValue RankIndex);
};

class EnemyPattern3Logic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern3(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue DefinitionIndex,
			GameValue AnimationVariant,
			GameValue,
			GameValue RankIndex);
		static void StartAttack(Engine& Runtime, GameValue Self);
};

class EnemyPattern12Logic
{
	public:
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern12(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue DefinitionIndex,
			GameValue AnimationVariant,
			GameValue,
			GameValue RankIndex);
};

class EnemyPattern21Logic
{
	public:
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern21(Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant);
		static void StartAttack(Engine& Runtime, GameValue Self);
};

class EnemyPattern19Logic
{
	public:
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern19(Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant);
		static void StartAttack(Engine& Runtime, GameValue Self);
};

class EnemyPattern0Logic
{
	public:
		static void Initialize(Engine& Runtime);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern0(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue DefinitionIndex,
			GameValue AnimationVariant,
			GameValue,
			GameValue RankIndex);
};

class EnemyPattern22Logic
{
	public:
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern22(Engine& Runtime, GameValue Self, GameValue Combat, GameValue AnimationVariant);
		static void StartAttack(Engine& Runtime, GameValue Self);
};

class EnemyPattern9Logic
{
	public:
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SpawnEnemyPattern9(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue DefinitionIndex,
			GameValue AnimationVariant,
			GameValue,
			GameValue RankIndex);
};

class FloorCombatLogic
{
	public:
		static void ChangeRoom(Engine& Runtime, GameValue Self, GameValue ExitDirection);
		static void LoadBattlefield(Engine& Runtime, GameValue Self);
		static void PlaceEnemies(Engine& Runtime, GameValue Self);
		static void PrepareFloorCombat(Engine& Runtime, GameValue Self, GameValue StageIndex);
		static void SetupBattleHud(Engine& Runtime, GameValue Self);
		static void SpawnHero(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
};

class DefeatCountdownLogic
{
	public:
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void PrepareDefeatCountdown(Engine& Runtime, GameValue Self, GameValue IncomingCombat);
		static void Tick(Engine& Runtime, GameValue Self);
};

class HitTestLogic
{
	public:
		static GameValue Attacker(Engine& Runtime, GameValue Self);
		static void DefineHitVolume(Engine& Runtime,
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
			GameValue StunTicks);
		static bool IntersectsTarget(Engine& Runtime, GameValue Self, GameValue Combatant);
		static bool RollCritical(Engine& Runtime, GameValue Self);
};

class ManaHeroLogic
{
	public:
		static void AssignSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static GameValue CalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit);
		static bool CanBeKnockedBack(Engine& Runtime, GameValue Self);
		static bool CanBeLaunched(Engine& Runtime, GameValue Self);
		static bool CanReactToHit(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void InitializeWitch(Engine& Runtime, GameValue Self, GameValue Combat);
		static void LevelUp(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static GameValue ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit);
		static GameValue RecoveryPerTick(Engine& Runtime, GameValue Stats);
		static void RefreshSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static void Tick(Engine& Runtime, GameValue Self);
		static void UseSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
};

class EnergyHeroLogic
{
	public:
		static void AssignSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static bool CanBeKnockedBack(Engine& Runtime, GameValue Self);
		static bool CanBeLaunched(Engine& Runtime, GameValue Self);
		static bool CanReactToHit(Engine& Runtime, GameValue Self);
		static bool CanTurn(Engine& Runtime, GameValue Self);
		static GameValue CriticalChance(Engine& Runtime, GameValue Self);
		static GameValue CriticalMultiplier(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue HorizontalBonus(Engine& Runtime, GameValue Self);
		static void InitializeHunter(Engine& Runtime, GameValue Self, GameValue Combat);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void RefreshSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static void StartAttack(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
		static void UseSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
};

class RageHeroLogic
{
	public:
		static void AssignSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static bool CanBeKnockedBack(Engine& Runtime, GameValue Self);
		static bool CanBeLaunched(Engine& Runtime, GameValue Self);
		static bool CanReactToHit(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue HorizontalBonus(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static void InitializeKnight(Engine& Runtime, GameValue Self, GameValue Combat);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Damage);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
		static GameValue ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit);
		static void RefreshSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static void StartAttack(Engine& Runtime, GameValue Self);
		static void UseSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
};

class FloatingLabelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void ShowColoredFloatingText(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue OriginX,
			GameValue OriginY,
			GameValue TextOffset,
			GameValue TextColor,
			GameValue OutlineColor);
		static void ShowDefaultFloatingText(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue OriginX,
			GameValue OriginY,
			GameValue TextOffset);
		static void Tick(Engine& Runtime, GameValue Self);
};

class BattleBackgroundLogic
{
	public:
		static GameValue BackdropType(Engine& Runtime, GameValue Self);
		static GameValue BackdropX(Engine& Runtime, GameValue Self);
		static GameValue BackdropY(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeBattleBackgroundState(
			Engine& Runtime, GameValue Self, GameValue IncomingCombat, GameValue BackgroundIndex, GameValue Index);
};

class LootCollectionLogic
{
	public:
		static void AddCoin(Engine& Runtime, GameValue Self, GameValue CombatPoint);
		static void AddDroppedItem(Engine& Runtime, GameValue Self, GameValue GroundItem);
		static void AddItem(Engine& Runtime, GameValue Self, GameValue Equipment);
		static GameValue CoinAt(Engine& Runtime, GameValue Self, GameValue CoinIndex);
		static GameValue CoinCount(Engine& Runtime, GameValue Self);
		static GameValue DroppedItemAt(Engine& Runtime, GameValue Self, GameValue DropIndex);
		static GameValue DroppedItemCount(Engine& Runtime, GameValue Self);
		static void InitializeLootCollectionState(Engine& Runtime, GameValue Self);
		static void RemoveCoin(Engine& Runtime, GameValue Self, GameValue CombatPoint);
};

class DungeonTilesLogic
{
	public:
		static void BuildRoomTiles(
			Engine& Runtime, GameValue Self, GameValue CombatController, GameValue StageIndex, GameValue RoomIndex);
		static GameValue CountRooms(Engine& Runtime, GameValue Self);
		static GameValue CountVisitedRooms(Engine& Runtime, GameValue Self);
		static GameValue CurrentTile(Engine& Runtime, GameValue Self);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetCurrentCell(Engine& Runtime, GameValue Self);
		static bool HasExit(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeDungeonTilesState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Index);
		static bool IsFirstRoom(Engine& Runtime, GameValue Self);
		static bool IsRoomVisited(Engine& Runtime, GameValue Self);
		static void LoadRoom(Engine& Runtime, GameValue Self);
		static void MoveRoom(Engine& Runtime, GameValue Self, GameValue ExitDirection);
		static void SetMap(Engine& Runtime, GameValue Self, GameValue TileMap);
};

class BattleSpriteLogic
{
	public:
		static bool CanAct(Engine& Runtime, GameValue Self);
		static bool CanTurn(Engine& Runtime, GameValue Self);
		static void ChangeTransform(Engine& Runtime, GameValue Self, GameValue TransformMode, GameValue Enabled);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void FaceDirection(Engine& Runtime, GameValue Self, GameValue Facing);
		static GameValue FacingAngle(Engine& Runtime, GameValue Self);
		static GameValue GetBattle(Engine& Runtime, GameValue Self);
		static GameValue GetElevation(Engine& Runtime, GameValue Self);
		static GameValue GetHitFlashTicks(Engine& Runtime, GameValue Self);
		static GameValue GetMoveSpeed(Engine& Runtime, GameValue Self);
		static void InitializeBattleSpriteState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text);
		static bool IsDrawEnabled(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void SetElevation(Engine& Runtime, GameValue Self, GameValue NewElevation);
		static void SetHitFlashTicks(Engine& Runtime, GameValue Self, GameValue NewHitFlashTicks);
		static void SetMoveSpeed(Engine& Runtime, GameValue Self, GameValue MoveSpeed);
		static void SetRemainingTicks(Engine& Runtime, GameValue Self, GameValue NewRemainingTicks);
		static void Tick(Engine& Runtime, GameValue Self);
		static void UpdateActor(Engine& Runtime, GameValue Self);
		static void UpdateMotion(Engine& Runtime, GameValue Self);
};

class GroundItemLogic
{
	public:
		static bool ContainsPoint(Engine& Runtime, GameValue Self, GameValue Point);
		static GameValue GetDisplayedEquipment(Engine& Runtime, GameValue GroundItem);
		static GameValue GetEquipment(Engine& Runtime, GameValue Self);
		static GameValue GetPosition(Engine& Runtime, GameValue Self);
		static void InitializeGroundItemState(
			Engine& Runtime, GameValue Self, GameValue Equipment, GameValue Origin, GameValue Destination);
};

class ActorEffectLogic
{
	public:
		static void AttachDefaultEffect(Engine& Runtime, GameValue Self, GameValue Combatant, GameValue Text);
		static void AttachDirectionalEffect(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue Text,
			GameValue ActionIndex,
			GameValue Facing);
		static GameValue GetSource(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void SpawnActorEffect(Engine& Runtime,
			GameValue Self,
			GameValue Combatant,
			GameValue Text,
			GameValue OriginX,
			GameValue OriginY,
			GameValue Elevation,
			GameValue ActionIndex,
			GameValue Facing);
};

class CombatantLogic
{
	public:
		static GameValue Accuracy(Engine& Runtime, GameValue Self);
		static void AddSmokeEffect(Engine& Runtime, GameValue Self);
		static void ApplyFreeze(Engine& Runtime, GameValue Self, GameValue);
		static void ApplyKnockback(
			Engine& Runtime, GameValue Self, GameValue PushSpeed, GameValue PushAngle, GameValue Deceleration);
		static void ApplyLaunch(Engine& Runtime, GameValue Self, GameValue VerticalSpeed, GameValue Gravity);
		static void ApplyStun(Engine& Runtime, GameValue Self, GameValue StunTicks);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static GameValue BaseResistance(Engine& Runtime, GameValue Self);
		static GameValue CalculateDamage(Engine& Runtime, GameValue Target, GameValue Hit);
		static GameValue CalculateReduction(Engine& Runtime, GameValue DefenseRating);
		static bool CanAct(Engine& Runtime, GameValue Self);
		static bool CanBeFrozen(Engine& Runtime, GameValue Self);
		static bool CanBeHit(Engine& Runtime, GameValue Self);
		static bool CanBeKnockedBack(Engine& Runtime, GameValue Self);
		static bool CanBeLaunched(Engine& Runtime, GameValue Self);
		static bool CanBeStunned(Engine& Runtime, GameValue Self);
		static bool CanMove(Engine& Runtime, GameValue Self);
		static bool CanReactToHit(Engine& Runtime, GameValue Self);
		static bool CanStartAttack(Engine& Runtime, GameValue Self);
		static bool CanTurn(Engine& Runtime, GameValue Self);
		static GameValue CreateBounds(Engine& Runtime, GameValue Self);
		static GameValue CriticalChance(Engine& Runtime, GameValue Self);
		static GameValue CriticalMultiplier(Engine& Runtime, GameValue Self);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue Evasion(Engine& Runtime, GameValue Self);
		static GameValue EvasionAgainstLevel(Engine& Runtime, GameValue Self, GameValue AttackerLevel);
		static GameValue Experience(Engine& Runtime, GameValue Self);
		static GameValue FireDamage(Engine& Runtime, GameValue Self);
		static GameValue FireResistance(Engine& Runtime, GameValue Self);
		static GameValue GetFreezeTicks(Engine& Runtime, GameValue Self);
		static GameValue GetLevel(Engine& Runtime, GameValue Self);
		static void Heal(Engine& Runtime, GameValue Self, GameValue Amount);
		static GameValue Health(Engine& Runtime, GameValue Self);
		static GameValue HitHeight(Engine& Runtime, GameValue Self);
		static GameValue HitLeft(Engine& Runtime, GameValue Self);
		static GameValue HitOffsetX(Engine& Runtime, GameValue Self);
		static GameValue HitOffsetY(Engine& Runtime, GameValue Self);
		static GameValue HitTop(Engine& Runtime, GameValue Self);
		static GameValue IceDamage(Engine& Runtime, GameValue Self);
		static GameValue IceResistance(Engine& Runtime, GameValue Self);
		static void InitializeCombatantState(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text);
		static GameValue LightningDamage(Engine& Runtime, GameValue Self);
		static GameValue LightningResistance(Engine& Runtime, GameValue Self);
		static GameValue MaxHealth(Engine& Runtime, GameValue Self);
		static GameValue MovementLimitX(Engine& Runtime, GameValue Self);
		static GameValue MovementLimitY(Engine& Runtime, GameValue Self);
		static GameValue MovementMinimumX(Engine& Runtime, GameValue Self);
		static GameValue MovementMinimumY(Engine& Runtime, GameValue Self);
		static GameValue NameOffsetX(Engine& Runtime, GameValue Self);
		static GameValue NameOffsetY(Engine& Runtime, GameValue Self);
		static void OnActionComplete(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static bool OnDamage(Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime);
		static void OnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
		static void ProcessHit(Engine& Runtime, GameValue Self, GameValue IncomingHitTest);
		static GameValue ReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit);
		static void ResetMotion(Engine& Runtime, GameValue Self);
		static void ResolveHit(Engine& Runtime, GameValue Self, GameValue HitTest, GameValue Combatant);
		static void RestoreHealth(Engine& Runtime, GameValue Self);
		static GameValue ScaleByPercent(Engine& Runtime, GameValue Self, GameValue Percent);
		static void SetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
		static void SetDialogueState(Engine& Runtime, GameValue Self, GameValue NewDialogueState);
		static void SetFrame(Engine& Runtime, GameValue Self, GameValue FrameIndex, GameValue TargetFrame);
		static void SetHealth(Engine& Runtime, GameValue Self, GameValue CurrentHealth);
		static void SetLevel(Engine& Runtime, GameValue Self, GameValue NewLevel);
		static void ShowHitIcon(Engine& Runtime, GameValue Self);
		static void SpawnHitEffect(Engine& Runtime, GameValue Self);
		static void StartAttack(Engine& Runtime, GameValue Self);
		static void StopMotion(Engine& Runtime, GameValue Self);
		static void TakeDamage(Engine& Runtime, GameValue Self, GameValue Damage);
};

class PanelPainterLogic
{
	public:
		static void Advance(Engine& Runtime, GameValue Self);
		static void BuildPanelPainter(Engine& Runtime,
			GameValue Self,
			GameValue BackgroundBitmap,
			GameValue ImageList,
			GameValue OverlayBitmap,
			GameValue AnimationTicks,
			GameValue FirstFrame);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static GameValue GetFrameIndex(Engine& Runtime, GameValue PanelPainter);
};

class TitleArrowLogic
{
	public:
		static void Activate(Engine& Runtime, GameValue Self);
		static void BuildTitleArrow(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
};

class TitleBannerLogic
{
	public:
		static void BuildTitleBanner(Engine& Runtime, GameValue Self, GameValue ByteList);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void SetActionFrames(Engine& Runtime, GameValue Self, GameValue ByteList);
};

class HeroAuraLogic
{
	public:
		static void InitializeHeroAuraState(
			Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY, GameValue AuraAction);
		static void OnActionFinished(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ScreenFadeLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TileInset);
		static void FinishFade(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void PrepareScreenFade(Engine& Runtime, GameValue Self, GameValue FadeTicks);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ChapterSceneLogic
{
	public:
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnEnter(Engine& Runtime, GameValue Self);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void PrepareChapterScene(Engine& Runtime, GameValue Self);
		static void ShowChapter(Engine& Runtime, GameValue Self, GameValue SlideTicks);
};

class WorldSceneLogic
{
	public:
		static void OnEnter(Engine& Runtime, GameValue Self);
		static void OnFadeComplete(Engine& Runtime, GameValue Self);
		static void OnLeave(Engine& Runtime, GameValue Self);
		static void PrepareWorldScene(Engine& Runtime, GameValue Self);
};

class UpgradePreviewLogic
{
	public:
		static void BuildUpgradePreview(
			Engine& Runtime, GameValue Self, GameValue Equipment, GameValue CellX, GameValue CellY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void ShowItem(Engine& Runtime, GameValue Self, GameValue Equipment);
};

class UpgradeShopLogic
{
	public:
		static void BuildUpgradeShop(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue ParentWidget);
		static void OnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel);
		static void SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex);
};

class WarehouseLogic
{
	public:
		static void BuildWarehouse(Engine& Runtime, GameValue Self);
		static bool HandleInput(Engine& Runtime, GameValue Panel, GameValue EventType, GameValue ButtonMask);
		static void Initialize(Engine& Runtime);
		static void OnAttach(Engine& Runtime, GameValue Panel, GameValue ParentWidget);
		static void PositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex);
};

class WidgetLogic
{
	public:
		static GameValue AbsoluteX(Engine& Runtime, GameValue Self);
		static GameValue AbsoluteY(Engine& Runtime, GameValue Self);
		static GameValue BottomEdge(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext);
		static GameValue GetBounds(Engine& Runtime, GameValue Self, GameValue IncomingBounds);
		static GameValue GetPosition(Engine& Runtime, GameValue Self, GameValue IncomingPoint);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static bool HandlesInput(Engine& Runtime, GameValue Self);
		static GameValue Height(Engine& Runtime, GameValue Self);
		static void InitializeWidgetBounds(Engine& Runtime,
			GameValue Self,
			GameValue OriginX,
			GameValue OriginY,
			GameValue InitialWidth,
			GameValue InitialHeight);
		static void InitializeWidgetState(Engine& Runtime, GameValue Self);
		static bool IsDrawEnabled(Engine& Runtime, GameValue Self);
		static bool IsEnabled(Engine& Runtime, GameValue Self);
		static bool IsVisible(Engine& Runtime, GameValue Self);
		static GameValue LocalX(Engine& Runtime, GameValue Self);
		static GameValue LocalY(Engine& Runtime, GameValue Self);
		static void MoveBy(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
		static void MoveTo(Engine& Runtime, GameValue Self, GameValue TargetX, GameValue TargetY);
		static void OnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void OnDetach(Engine& Runtime, GameValue Self, GameValue IncomingWidgetGroup);
		static void OnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
		static GameValue ParentGroup(Engine& Runtime, GameValue Self);
		static GameValue ParentScene(Engine& Runtime, GameValue Self);
		static void ResizeBy(Engine& Runtime, GameValue Self, GameValue DeltaWidth, GameValue DeltaHeight);
		static void ResizeTo(Engine& Runtime, GameValue Self, GameValue TargetWidth, GameValue TargetHeight);
		static GameValue RightEdge(Engine& Runtime, GameValue Self);
		static GameValue ScreenX(Engine& Runtime, GameValue Self);
		static GameValue ScreenY(Engine& Runtime, GameValue Self);
		static void SetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
		static void SetBoundsFromRectangle(Engine& Runtime, GameValue Self, GameValue Bounds);
		static void SetDrawEnabled(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetVisible(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void Tick(Engine& Runtime, GameValue Self);
		static GameValue Width(Engine& Runtime, GameValue Self);
};

class WidgetGroupLogic
{
	public:
		static GameValue AddChild(Engine& Runtime, GameValue Self, GameValue Widget);
		static void ChildAdded(Engine& Runtime, GameValue Self, GameValue IncomingWidget);
		static GameValue ChildAt(Engine& Runtime, GameValue Self, GameValue ChildIndex);
		static GameValue ChildCount(Engine& Runtime, GameValue Self);
		static void ChildRemoved(Engine& Runtime, GameValue Self, GameValue IncomingWidget);
		static void ClearChildren(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawChildren(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext);
		static bool HandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static void InitializeGroupBounds(Engine& Runtime,
			GameValue Self,
			GameValue OriginX,
			GameValue OriginY,
			GameValue InitialWidth,
			GameValue InitialHeight);
		static void InitializeWidgetGroupState(Engine& Runtime, GameValue Self);
		static void OnTick(Engine& Runtime, GameValue Self);
		static bool RemoveChild(Engine& Runtime, GameValue Self, GameValue Widget);
		static void RequestDepthSort(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Group);
		static GameValue TopChild(Engine& Runtime, GameValue Self);
};
