#include "Actor/Enemy/EnemyEyegoreStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyEyegore.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemyEyegore::executeEyeOpen()
{
    if (isAnimEnd()) {
        if ((u16)mArgs[2] == 1) {
            s32 v2 = toUInt((f32)(u32)getRandom()->getU32(0x3C) + 180.0f);
            mWalkTimer.mDuration = v2;
            if (v2 == 0) {
                mWalkTimer.mRate = 0.0f;
            } else {
                mWalkTimer.mRate = 1.0f / (f32)(u32)v2;
            }
            mWalkTimer.mTime = 0;
        } else {
            mWalkTimer.mDuration = 0xB4;
            mWalkTimer.mRate = 0.0055555557f;
            mWalkTimer.mTime = 0;
        }
        mStateMachine.change(cState_Walk);
    }
}

void EnemyEyegore::enterDie()
{
    die(-1);
}

// A weapon hits the closed statue: its chest swings and the player is thrown back.
bool EnemyEyegore::onGuardContact(ContactInfo* contact)
{
    if (mGuardCooldown <= 0) {
        mSwings.start();
        HitKind hitKind = contact->mOtherAttr->mHitKind;
        if (hitKind == cHitKind_Sword) {
            sPlayerMgr->startSwordRecoil(&mPosition, false, 0.3f);
        } else {
            if (hitKind != cHitKind_Hammer) {
                if (hitKind != cHitKind_Net) return true;
                sPlayerMgr->startNetRecoil(&mPosition, 0.3f);
                mGuardCooldown = 0xA;
                return true;
            }
            sPlayerMgr->startHammerRecoil(&mPosition, 0.3f);
        }
        mGuardCooldown = 0xA;
    }
    return true;
}

void EnemyEyegore::executeEyeClose()
{
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyEyegore::enterTurn()
{
    f32 x;
    mGuardBody->mIsEnabled = true;
    mEnemyFlags &= ~4;
    disablePush();
    setShapeAttribute(mGuardShape, 5, 4, 1);
    setShapeAttribute(mBodyShape, 5, 4, 1);
    setShapeAttribute(mBody2Shape, 5, 4, 1);
    changeHitAttr(mGuardHitAttr);
    changeAnim(1, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyEyegore::enterWait()
{
    f32 x;
    mHitCounter.mDuration = 3;
    mHitCounter.mRate = 0.33333334f;
    mHitCounter.mTime = 0;
    mGuardBody->mIsEnabled = true;
    mEnemyFlags &= ~4;
    disablePush();
    setShapeAttribute(mGuardShape, 5, 4, 1);
    setShapeAttribute(mBodyShape, 5, 4, 1);
    setShapeAttribute(mBody2Shape, 5, 4, 1);
    changeHitAttr(mGuardHitAttr);
    changeAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    if (mHasWalked != 1 || (u16)mArgs[2] != 1) {
        mWaitTimer.mDuration = 0x3C;
        mWaitTimer.mRate = 0.016666668f;
        mWaitTimer.mTime = 0;
        return;
    }
    s32 v9 = toUInt((f32)(u32)getRandom()->getU32(0x3C) + 60.0f);
    mWaitTimer.mDuration = v9;
    if (v9 == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)v9;
    }
    mWaitTimer.mTime = 0;
}

void EnemyEyegore::enterWalk()
{
    mGuardBody->mIsEnabled = false;
    mEnemyFlags |= 4;
    enablePush();
    setShapeAttribute(mGuardShape, 0, 0, 1);
    setShapeAttribute(mBodyShape, 0, 0, 1);
    setShapeAttribute(mBody2Shape, 0, 0, 1);
    changeHitAttr(mDefaultHitAttr);
    if (getAnim() == 4) {
        changeAnim(1, 8, 0);
    } else {
        changeAnim(1, -1, 0);
    }
    mHasWalked = true;
}

void EnemyEyegore::executeReaction()
{
    s32 nextState;
    if (mHitCounter.mTime >= mHitCounter.mDuration) {
        setShapeAttribute(mGuardShape, 5, 4, 1);
        setShapeAttribute(mBodyShape, 5, 4, 1);
        setShapeAttribute(mBody2Shape, 5, 4, 1);
        changeHitAttr(mGuardHitAttr);
    }
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) {
        if (mLife <= 0) {
            nextState = 6;
        } else {
            if (mHitCounter.mTime >= mHitCounter.mDuration) {
                mStateMachine.change(cState_Turn);
                return;
            }
            nextState = 2;
        }
        mStateMachine.change(nextState);
    }
}
