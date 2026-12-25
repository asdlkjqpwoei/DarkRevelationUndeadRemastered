#pragma once
#include "Logic.h"

class Behavior
{
	public:
		static void AnimatedSpriteDraw(Engine& Runtime, GameValue Self, GameValue Context);
		static void AnimatedSpriteDrawAt(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TransformMode);
		static void AnimatedSpriteOnActionFinished(Engine& Runtime, GameValue Self);
		static void AnimatedSpriteOnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void AnimatedSpriteSetTransform(Engine& Runtime, GameValue Self, GameValue Transform);
		static void AnimatedSpriteStartAction(Engine& Runtime, GameValue Self, GameValue Action);
		static void AnimatedSpriteTick(Engine& Runtime, GameValue Sprite);
		static bool AttackEffectOnHit(
			Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime);
		static bool AttackEffectShouldStopAfterHit(Engine& Runtime, GameValue Self);
		static bool BattleSpriteCanTurn(Engine& Runtime, GameValue Self);
		static bool BattleSpriteIsDrawEnabled(Engine& Runtime, GameValue Self);
		static void BattleSpriteSetMoveSpeed(Engine& Runtime, GameValue Self, GameValue MoveSpeed);
		static void BattleSpriteUpdateActor(Engine& Runtime, GameValue Self);
		static void BattleSpriteUpdateMotion(Engine& Runtime, GameValue Self);
		static void ChoiceListActivate(Engine& Runtime, GameValue Self, GameValue SelectedLabel);
		static void ChoiceListSelectionChanged(
			Engine& Runtime, GameValue Self, GameValue PreviousSelection, GameValue CurrentSelection);
		static void CombatAddDefeatCountdown(Engine& Runtime, GameValue Self);
		static void CombatAddFloatingLabel(Engine& Runtime, GameValue Self, GameValue Equipment);
		static void CombatAddScreenFade(Engine& Runtime, GameValue Self, GameValue FadeTicks);
		static GameValue CombatantAccuracy(Engine& Runtime, GameValue Self);
		static GameValue CombatantAttackPower(Engine& Runtime, GameValue Self);
		static GameValue CombatantBaseResistance(Engine& Runtime, GameValue Self);
		static GameValue CombatantCalculateDamage(Engine& Runtime, GameValue Target, GameValue Hit);
		static bool CombatantCanAct(Engine& Runtime, GameValue Self);
		static bool CombatantCanBeFrozen(Engine& Runtime, GameValue Self);
		static bool CombatantCanBeHit(Engine& Runtime, GameValue Self);
		static bool CombatantCanBeKnockedBack(Engine& Runtime, GameValue Self);
		static bool CombatantCanBeLaunched(Engine& Runtime, GameValue Self);
		static bool CombatantCanBeStunned(Engine& Runtime, GameValue Self);
		static bool CombatantCanMove(Engine& Runtime, GameValue Self);
		static bool CombatantCanReactToHit(Engine& Runtime, GameValue Self);
		static GameValue CombatantCriticalChance(Engine& Runtime, GameValue Self);
		static GameValue CombatantCriticalMultiplier(Engine& Runtime, GameValue Self);
		static GameValue CombatantEvasion(Engine& Runtime, GameValue Self);
		static GameValue CombatantEvasionAgainstLevel(Engine& Runtime, GameValue Self, GameValue AttackerLevel);
		static GameValue CombatantFireDamage(Engine& Runtime, GameValue Self);
		static GameValue CombatantFireResistance(Engine& Runtime, GameValue Self);
		static GameValue CombatantGetLevel(Engine& Runtime, GameValue Self);
		static GameValue CombatantHealth(Engine& Runtime, GameValue Self);
		static GameValue CombatantHitHeight(Engine& Runtime, GameValue Self);
		static GameValue CombatantHitOffsetX(Engine& Runtime, GameValue Self);
		static GameValue CombatantHitOffsetY(Engine& Runtime, GameValue Self);
		static GameValue CombatantIceDamage(Engine& Runtime, GameValue Self);
		static GameValue CombatantIceResistance(Engine& Runtime, GameValue Self);
		static GameValue CombatantLightningDamage(Engine& Runtime, GameValue Self);
		static GameValue CombatantLightningResistance(Engine& Runtime, GameValue Self);
		static GameValue CombatantMaxHealth(Engine& Runtime, GameValue Self);
		static GameValue CombatantMovementLimitX(Engine& Runtime, GameValue Self);
		static GameValue CombatantMovementLimitY(Engine& Runtime, GameValue Self);
		static GameValue CombatantMovementMinimumX(Engine& Runtime, GameValue Self);
		static GameValue CombatantMovementMinimumY(Engine& Runtime, GameValue Self);
		static GameValue CombatantNameOffsetX(Engine& Runtime, GameValue Self);
		static GameValue CombatantNameOffsetY(Engine& Runtime, GameValue Self);
		static void CombatantOnActionComplete(Engine& Runtime, GameValue Self);
		static bool CombatantOnDamage(
			Engine& Runtime, GameValue Self, GameValue IncomingCombatant, GameValue ElapsedTime);
		static GameValue CombatantReceiveHit(Engine& Runtime, GameValue Self, GameValue Attacker, GameValue Hit);
		static void CombatantStartAttack(Engine& Runtime, GameValue Self);
		static void CombatantTakeDamage(Engine& Runtime, GameValue Self, GameValue Damage);
		static void CombatAttack(Engine& Runtime, GameValue Self);
		static bool CombatCanReturnToTown(Engine& Runtime, GameValue Self);
		static void CombatCheckChapterDialogue(Engine& Runtime, GameValue Self);
		static void CombatCollectCoinDrop(Engine& Runtime, GameValue Self, GameValue CoinDrop);
		static void CombatCreateExits(Engine& Runtime, GameValue Self);
		static void CombatDropCoins(Engine& Runtime, GameValue Self, GameValue DropOrigin, GameValue CoinCount);
		static void CombatLoadBattlefield(Engine& Runtime, GameValue Self);
		static void CombatOnEnemyDefeated(Engine& Runtime, GameValue Self, GameValue IncomingEnemyActor);
		static void CombatPlaceDroppedItem(
			Engine& Runtime, GameValue Self, GameValue IncomingPoint, GameValue IncomingEquipment);
		static void CombatPlaceEnemies(Engine& Runtime, GameValue Self);
		static void CombatPrepareEncounter(Engine& Runtime, GameValue Self);
		static void CombatResetPhase(Engine& Runtime, GameValue Self);
		static void CombatSetupBattleHud(Engine& Runtime, GameValue Self);
		static void CombatSpawnHero(Engine& Runtime, GameValue Self);
		static void DrawingContextDrawRegion(Engine& Runtime,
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
		static void EnemyProjectileResolveHits(Engine& Runtime, GameValue Self, GameValue HitTest);
		static GameValue GaugeSegmentDigitHeight(Engine& Runtime, GameValue Self);
		static GameValue GaugeSegmentDigitWidth(Engine& Runtime, GameValue Self);
		static void GaugeSegmentDrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DigitIndex);
		static void HeroActorAddLevelUpEffect(Engine& Runtime, GameValue Self);
		static void HeroActorAssignSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill);
		static GameValue HeroActorAttackPower(Engine& Runtime, GameValue Self);
		static GameValue HeroActorCalculateDamage(Engine& Runtime, GameValue Self, GameValue Hit);
		static GameValue HeroActorCriticalChance(Engine& Runtime, GameValue Self);
		static GameValue HeroActorFireResistance(Engine& Runtime, GameValue Self);
		static GameValue HeroActorHorizontalBonus(Engine& Runtime, GameValue Self);
		static GameValue HeroActorIceResistance(Engine& Runtime, GameValue Self);
		static GameValue HeroActorLightningResistance(Engine& Runtime, GameValue Self);
		static void HeroActorRefreshSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill);
		static void HeroActorUseSkill(Engine& Runtime, GameValue Self, GameValue IncomingHeroSkill);
		static void ItemCellSetItem(Engine& Runtime, GameValue Self, GameValue Equipment);
		static void LabelDraw(Engine& Runtime, GameValue Self, GameValue Context);
		static void PanelOnActivate(Engine& Runtime, GameValue Self);
		static void PanelOnChoice(Engine& Runtime, GameValue Self, GameValue SourceMenu, GameValue SelectedLabel);
		static void PanelOnSelection(Engine& Runtime, GameValue Self, GameValue IncomingChoiceList, GameValue Index);
		static void PanelStartClosing(Engine& Runtime, GameValue Self);
		static void PictureDraw(Engine& Runtime, GameValue Self, GameValue Context);
		static void QuestDialogueApplyQuestReward(Engine& Runtime, GameValue Self, GameValue Quest);
		static void QuestDialogueLoadDialogue(Engine& Runtime, GameValue Self, GameValue Index);
		static void QuestDialogueOnDialogueFinished(Engine& Runtime, GameValue Self);
		static bool SceneHandleInput(Engine& Runtime, GameValue Scene, GameValue EventType, GameValue ButtonMask);
		static void SceneOnEnter(Engine& Runtime, GameValue Self);
		static void SceneOnFadeComplete(Engine& Runtime, GameValue Self);
		static void SceneOnLeave(Engine& Runtime, GameValue Self);
		static void SceneOnResume(Engine& Runtime, GameValue Self);
		static void SceneOnSuspend(Engine& Runtime, GameValue Self);
		static void ScreenFadeDrawContent(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue TileInset);
		static void ScreenFadeFinishFade(Engine& Runtime, GameValue Self);
		static void ShopPanelPositionStockCursor(Engine& Runtime, GameValue Self, GameValue StockIndex);
		static void ShopPanelSelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex);
		static void SkillLabelSetSkill(Engine& Runtime, GameValue Self, GameValue HeroSkill);
		static void TileViewportSetTileMap(Engine& Runtime, GameValue Self, GameValue TileMap);
		static GameValue WidgetBottomEdge(Engine& Runtime, GameValue Self);
		static void WidgetDraw(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext);
		static GameValue WidgetGroupAddChild(Engine& Runtime, GameValue Self, GameValue Widget);
		static void WidgetGroupChildAdded(Engine& Runtime, GameValue Self, GameValue IncomingWidget);
		static void WidgetGroupChildRemoved(Engine& Runtime, GameValue Self, GameValue IncomingWidget);
		static void WidgetGroupDrawChildren(Engine& Runtime, GameValue Self, GameValue Context);
		static void WidgetGroupDrawContent(Engine& Runtime, GameValue Self, GameValue IncomingDrawingContext);
		static void WidgetGroupOnTick(Engine& Runtime, GameValue Self);
		static bool WidgetHandleInput(Engine& Runtime, GameValue Self, GameValue EventType, GameValue ButtonMask);
		static bool WidgetIsDrawEnabled(Engine& Runtime, GameValue Self);
		static bool WidgetIsEnabled(Engine& Runtime, GameValue Self);
		static bool WidgetIsVisible(Engine& Runtime, GameValue Self);
		static void WidgetOnAttach(Engine& Runtime, GameValue Self, GameValue WidgetGroup);
		static void WidgetOnDetach(Engine& Runtime, GameValue Self, GameValue IncomingWidgetGroup);
		static void WidgetOnMove(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
		static GameValue WidgetParentScene(Engine& Runtime, GameValue Self);
		static GameValue WidgetRightEdge(Engine& Runtime, GameValue Self);
		static GameValue WidgetScreenX(Engine& Runtime, GameValue Self);
		static GameValue WidgetScreenY(Engine& Runtime, GameValue Self);
		static void WidgetSetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
		static void WidgetSetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void WidgetTick(Engine& Runtime, GameValue Self);
};
