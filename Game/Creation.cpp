#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void HeroAuraLogic::InitializeHeroAuraState(
	Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY, GameValue AuraAction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::BindAnimationClip(
		Runtime, Self, AssetLoaderLogic::FindAnimation(Runtime, Runtime.Intern(GameResource::AssetHXXma)));
	WidgetLogic::MoveTo(Runtime, Self, OriginX, OriginY);
	Behavior::AnimatedSpriteStartAction(Runtime, Self, AuraAction);
	Runtime.Field(Self, FieldId::HeroAuraFrameIndex) = GameRandomLogic::NextInRange(Runtime,
		RandomRanges::HeroAuraInitializeStateFrameIndexMinimum,
		RandomRanges::HeroAuraInitializeStateFrameIndexMaximum);
}

void HeroAuraLogic::OnActionFinished(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WidgetLogic::SetVisible(Runtime, Self, 0);
}

void HeroAuraLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedSpriteLogic::Tick(Runtime, Self);
	WidgetLogic::MoveBy(Runtime, Self, 0, IntMath::Subtract(0, Runtime.Field(Self, FieldId::HeroAuraFrameIndex)));
}
