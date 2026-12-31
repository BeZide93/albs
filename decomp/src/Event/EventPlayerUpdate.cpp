#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EventPlayer::update(bool active, f32 frame)
{
    xlink::UserInstanceELink* effects = mEffects;
    if (effects && mFollowsEffectFrame) effects->setActionFrame(toInt(frame), active);
    xlink::UserInstanceSLink* sounds = mSounds;
    if (!sounds || !mFollowsSoundFrame) return;
    sounds->setActionFrame(toInt(frame), active);
}

void EventPlayer::setMaterial(s32 material)
{
    xlink::UserInstanceELink* effects = mEffects;
    if (effects) {
        effects->mConditions[0] = material;
        xlink::UserInstanceSLink* sounds = mSounds;
        if (sounds) sounds->mCondition0 = material;
    }
}
