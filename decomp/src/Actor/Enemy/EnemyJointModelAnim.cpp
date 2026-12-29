#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemySubModel.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Types.hpp"

void EnemySubModel::changeAnim(s32 anim, s32 blendFrames)
{
    Animator* animator = mAnimator;
    if (!animator || animator->mTracks->mAnim == anim) return;
    playAnim(anim, blendFrames);
}
