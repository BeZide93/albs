#include "Actor/Enemy/EnemyBaseAnimSpeed.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Types.hpp"

f32 EnemyBase::getAnimSpeed()
{
    Animator* anim = mAnim;
    return !anim ? 0.0f : anim->mTracks->mSpeed;
}

bool EnemyBase::isAnimBlending()
{
    Animator* anim = mAnim;
    if (anim) anim = anim->mPrevWeight > 0.0f ? (Animator*)1 : NULL;
    return (s32)anim;
}
