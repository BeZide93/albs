#include "Actor/Enemy/EnemyZoraBase.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyZoraType.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/Emitter.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

f32 EnemyZoraBase::getDamageRate(HitInfo* hit)
{
    HitKind kind = hit->mKind;
    if (kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) return 100.0f;
    return 1.0f;
}

void EnemyZoraBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{

}

EnemyReactionKind EnemyZoraBase::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u32)(reaction - 6) < 3) {
    } else if (reaction != cRT_None) {
        if (mLife > 0) {
            if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) setKnockBackAnim(7, -1, 0x7FFF);
        } else {
            s8 kind = damage->mKind;
            s32 v3 = kind;
            s32 v4 = 3;
            if (v3 != v4) {
                v3 = kind;
                v4 = 1;
            }
            if (v3 == v4) {
                setDieKnockBack(8, -1, -1, 0.23f, 0.03f, 0x19, false, 0x7FFF);
            } else {
                setDieKnockBack(9, -1, -1, 0.23f, 0.03f, 0x19, false, 0x7FFF);
            }
        }
    }
    mStatus |= 128;
    return reaction;
}

void EnemyZoraBase::calc()
{
    sead::Vector3f shadowScale;
    f32 x;
    f32 y;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 8 && state != 9 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        if (isOnGround()) mVelocity.y = 0.0f;
        move();
        updateCollision();
        updateModel(NULL, 0);
        Shadow* shadow = mShadow;
        f32 x30 = shadow->mScale.x;
        y = shadow->mScale.y;
        shadowScale.z = shadow->mScale.z;
        shadowScale.x = x30;
        shadowScale.y = y;
        f32 shadowSize = mShadowSize;
        shadowScale.x = shadowSize;
        shadowScale.z = shadowSize;
        mShadow->setScale(&shadowScale);
    }
}

void EnemyZoraBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyZoraBase::executeWait()
{
    u32 duration = mWaitTimer.mDuration;
    u32 time = mWaitTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mWaitTimer.mTime = time;
    }
    if (time < duration) return;
    mIsFirstWait = false;
    mStateMachine.change(cState_Appear);
}

static Rail* findRail(s32 index)
{
    sead::PtrArrayImpl* rails = sMapMgr->getRails();
    return (u32)index < (u32)rails->mPtrNum ? (Rail*)rails->mPtrs[index] : NULL;
}

EnemyZoraBase::EnemyZoraBase(ActorParam* param)
    : EnemyZoraType(param, &sEnemyZoraParam)
{
    mPointIndex = 0;
    mPointNum = 0;
    mTargetAngle = 0;
    mMouthJoint = 0;
    mShadowSize = 0.0f;
    mFirstWaitFrames = 1;
    mIsFirstWait = true;
    mEase = NULL;
    mHasTargetPoint = false;
    mTargetsPlayer = false;
    mTargetPoint = sead::Vector3f::zero;
    mStateMachine.mOwner = NULL;

    EaseOutAngle* ease = (EaseOutAngle*)operator new(sizeof(EaseOutAngle));
    if (ease != NULL) {
        ease->mStep = 0.029999997f;
        ease->mFrom = 0.0f;
        ease->mTo = 1.0f;
        ease->mProgress = 0.0f;
        ease->mValue = 0.0f;
        ease->mStartAngle = 0;
        ease->mEndAngle = 0;
    }
    mEase = ease;

    createAnim(11);
    for (s32 i = 0; i < 11; ++i) {
        addAnim(i, sEnemyZoraAnimNames[i]);
    }
    startAnim();
    playAnim(1, 0, 0);
    setAnimSpeed(0.0f);

    // It comes up at the points of a rail, a little above them.
    mRail = findRail(param->mRails[0]);
    mPointNum = 0;
    RailPoint** end = mRail->mPoints.ptrs() + mRail->mPoints.mPtrNum;
    for (RailPoint** point = mRail->mPoints.ptrs(); point != end; ++point) {
        sead::Vector3f& position = mPoints[safeIndex(mPointNum, 32)];
        position.x = (*point)->mPosition.x;
        position.y = (*point)->mPosition.y + 0.2f;
        position.z = (*point)->mPosition.z;
        ++mPointNum;
    }

    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    updateModel(NULL, 0);

    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 10;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_PreWait, "cState_PreWait", &EnemyZoraBase::enterPreWait, &EnemyZoraBase::executePreWait, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyZoraBase::enterWait, &EnemyZoraBase::executeWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyZoraBase::enterAppear, &EnemyZoraBase::executeAppear, NULL);
    mStateMachine.registerState(cState_Rotate, "cState_Rotate", &EnemyZoraBase::enterRotate, &EnemyZoraBase::executeRotate, NULL);
    mStateMachine.registerState(cState_ReRotate, "cState_ReRotate", &EnemyZoraBase::enterReRotate, &EnemyZoraBase::executeReRotate, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyZoraBase::enterAttack, &EnemyZoraBase::executeAttack, NULL);
    mStateMachine.registerState(cState_AttackWait, "cState_AttackWait", &EnemyZoraBase::enterAttackWait, &EnemyZoraBase::executeAttackWait, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &EnemyZoraBase::enterDisappear, &EnemyZoraBase::executeDisappear, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyZoraBase::enterReaction, &EnemyZoraBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyZoraBase::enterDie, &EnemyZoraBase::executeDie, NULL);
    mStateMachine.change(cState_PreWait);

    mEnemyFlags |= 0x8000;
    mMouthJoint = mModel->findJoint(sEnemyZoraMouthJointName);
    mPosition = mPoints[0];
    mPosition.y += -2.0f;
    mFirstWaitFrames = getRandom()->getU32(170) + 10;
    mEnemyFlags &= ~0x84;
    setMoveKind(3);
    mEnemyFlags |= 0x40000000;

    if (param->mRails[2] < 0 || param->mRails[3] < 0) {
        mHasTargetPoint = false;
    } else {
        mHasTargetPoint = true;
        Rail* rail = findRail(param->mRails[2]);
        RailPoint** targetEnd = rail->mPoints.ptrs() + rail->mPoints.mPtrNum;
        for (RailPoint** point = rail->mPoints.ptrs(); point != targetEnd; ++point) {
            mTargetPoint = (*point)->mPosition;
        }
    }

    mStunAnim = 10;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    (mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL)->mBoundRadius = 2.5f;
}
