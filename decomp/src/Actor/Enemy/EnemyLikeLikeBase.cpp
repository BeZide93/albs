#include "Actor/Enemy/EnemyLikeLikeBase.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyLikeLikeType.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void EnemyLikeLikeBase::setDieAnim(s8 anim, s8 landAnim)
{
    setDieKnockBack(anim, landAnim, -1, 0.2f, 0.02f, 0x1E, false, 0x7FFF);
}

EnemyLikeLikeBase::EnemyLikeLikeBase(ActorParam* param, bool isRupeeLike, EnemyParam* enemyParam)
    : EnemyLikeLikeType(param, enemyParam)
{
    f32 x;
    mEatStartPosition.x = 0.0f;
    mEatStartPosition.y = 0.0f;
    mEatStartPosition.z = 0.0f;
    mHomeRange = 0.0f;
    mAttackSpeed = 0.0f;
    mCenterJoint = 0;
    unk8D4 = 0;
    mTargetAngle = 0;
    mWalkPhase = 0;
    mTurnTimer = 0;
    mTimer = 0;
    mChaseWaitTimer = 0;
    mStruggleNum = 0;
    mRupeeTimer = 0xA;
    mEatDamage = 0;
    mIsStruggling = false;
    mIsRupeeLike = isRupeeLike;
    s32 range = mArgs[3];
    if ((u32)(range - 1) >= 0xF) range = 5;
    mHomeRange = (f32)range;
    ActorStageWork* stageWork = sActorMgr->mStageWork;
    if (stageWork->mEatingLikeLikeId != 0) stageWork->mEatingLikeLikeId = 0;
    mCenterJoint = mModel->findJoint("center");
    setLaunchAnim(7, -1);
    setFallAnim(7);
    mStunAnim = 6;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setKnockBackAnim(5, -1, 0x7FFF);
}
