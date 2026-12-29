#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Types.hpp"

void EnemyBase::bindAnim(s32 anim, ActorModel* model)
{
    Animator* anim2 = mAnim;
    if (!anim2) return;
    anim2->bind(anim, model);
}

void EnemyBase::setAnimEndFrame(f32 frame)
{
    Animator* anim = mAnim;
    if (anim) anim->mTracks->mEndFrame = frame;
}
