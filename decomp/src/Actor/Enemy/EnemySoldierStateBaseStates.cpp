#include "Actor/Enemy/EnemySoldierStateBaseStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/EnemyShooterStateBaseParts.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemySoldierStateBase.hpp"
#include "Actor/Enemy/EnemySoldierType.hpp"
#include "Actor/Enemy/SoldierBaseState.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKyameron.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "System/StateMachineEnemySoldier.hpp"
#include "System/StaticArrays5.hpp"
#include "Types.hpp"

void EnemySoldierStateBase::executeAppear()
{
    if (mWaitFrames != 0) return;
    if ((mFlags & 2) != 0) {
        mStateMachine.change(cSoldierBaseState_AppearAfter);
        return;
    }
    void (EnemySoldier::*onFound)() = (void (EnemySoldier::*&)())mOnFound;
    if (onFound != NULL) {
        EnemySoldier* soldier = sead::DynamicCast<EnemySoldier, EnemySoldierType>(this);
        if (soldier != NULL) {
            (soldier->*onFound)();
            return;
        }
    }
    mStateMachine.change(cSoldierBaseState_Find);
}

void EnemySoldierStateBase::executeSearch()
{
    lookAround();
    if ((u32)mLookPhase >= 5) {
        exitState(&mStateMachine, 1);
        ((StateMachineBase*)&mStateMachine)->setState(1);
        enterState(&mStateMachine);
    }
}

void EnemySoldierStateBase::enterDie()
{
    die((u16)mArgs[2] != 1 ? -1 : 0x12);
}

void EnemySoldierStateBase::exitFind(SoldierBaseState next)
{
    changeHitAttr(mDefaultHitAttr);
}

void EnemySoldierStateBase::exitWalk(SoldierBaseState next)
{
    if (next != cSoldierBaseState_Walk) {
        mIsWalkBlocked = false;
        if (next != cSoldierBaseState_Search) mLastDirection = 4;
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mIsBlocked = false;
}

void EnemySoldierStateBase::enterFind()
{
    s32 turn;
    sead::Vector3f toPlayer;
    f32 x;
    s8 prevState = mStateMachine.mPrevState;
    if (prevState == 6 || prevState == 8) {
        mEnemyFlags &= ~0x100;
    } else {
        setAnim(3, 5, false);
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mWaitFrames = 0x1E;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 angle = getAngle(toPlayer.x, toPlayer.z);
    turn = angle;
    turn = angle - mAngle;
    clampAngle(&turn, (s32)(s32)0xE0000000, 0x20000000);
    mTargetAngle = turn;
    if (mAttackWaitFrames != 0) disableAttack();
}

void EnemySoldierStateBase::enterWait()
{
    setAnim(0, -1, false);
    mWaitFrames = 0x78;
}

// The soldier turns to its next target first and only walks when it looks at it.
void EnemySoldierStateBase::enterWalk()
{
    sead::Vector3f toTarget;
    f32 x;
    setAnim(1, -1, true);
    mStuckFrames = 0;
    if (!mIsWalkBlocked) {
        mWaitFrames = 0x12C;
    } else {
        mWaitFrames = 0;
    }
    if (!chooseTarget(true)) {
        exitState(&mStateMachine, 0);
        ((StateMachineBase*)&mStateMachine)->setState(0);
        enterState(&mStateMachine);
    } else {
        toTarget.setSub(mTarget, mPosition);
        s32 targetAngle = getAngle(toTarget.x, toTarget.z);
        mTargetAngle = targetAngle;
        s32 currentAngle = mAngle;
        if (currentAngle == targetAngle) {
            setVelocity(currentAngle, mSpeed);
        } else {
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
        }
    }
    mIsBlocked = false;
    mTurnsFast = true;
    mIsStuck = false;
}

void EnemySoldierStateBase::executeReaction()
{
    EnemySoldierStateBase* soldier;
    if ((u8)mReaction->mStateMachine.mState == 0) {
        if (mLife > 0) {
            mEnemyFlags |= 128;
            if (mLife > 0) {
                if (mOnReactionEnd[0] == 0) {
                    s32 onReactionEnd = mOnReactionEnd[1];
                    if ((onReactionEnd & 1) == 0 || onReactionEnd == 0) goto L3B;
                }
                soldier = (EnemySoldierStateBase*)checkDerivedRuntimeTypeInfo(EnemySoldier::getRuntimeTypeInfoStatic());
                if (soldier) soldier = this;
                if (soldier) {
                    s32 adjust = mOnReactionEnd[1];
                    s32 object = (s32)((u8*)soldier + (adjust >> 1));
                    ((void (*)(s32))((adjust & 1) == 0 ? mOnReactionEnd[0] : field<s32>(field<s32>(object, 0x0), mOnReactionEnd[0])))(object);
                    return;
                }
            L3B:;
                exitState(&mStateMachine, 1);
                ((StateMachineBase*)&mStateMachine)->setState(1);
                enterState(&mStateMachine);
                return;
            }
        }
        exitState(&mStateMachine, 5);
        ((StateMachineBase*)&mStateMachine)->setState(5);
        enterState(&mStateMachine);
    }
}

// When Appear goes on to AppearAfter, the soldier doesn't watch for the player yet.
void EnemySoldierStateBase::exitAppear(SoldierBaseState next)
{
    s32 flags = mEnemyFlags | 0x130;
    mEnemyFlags = flags;
    if (next != cSoldierBaseState_AppearAfter) {
        mEnemyFlags = flags | 128;
        mWatchesForPlayer = true;
        mIsAppearing = false;
        mIsAlert = true;
    }
}

void EnemySoldierStateBase::enterAppear()
{
    sead::Vector3f behind;
    f32 x;
    if ((u16)mArgs[2] == 1) {
        makeVector(&behind, mAngle, -2.0f);
        behind.setAdd(behind, mPosition);
        mPrevPosition = behind;
        mPosition = behind;
        mWaitFrames = 0x1E;
        ActorShapeParam* shape = mProfile->mShapeTable.getShape(0);
        makeVector(&mVelocity, mAngle, (shape->mSize.x * 0.5f + 2.0f) * 0.033333335f);
    } else {
        mWaitFrames = 0;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    setAnim(2, 0, false);
    updateAnim();
    mEnemyFlags &= ~0x1B0;
    mWatchesForPlayer = false;
    mIsAppearing = true;
}

void EnemySoldierStateBase::enterSearch()
{
    f32 x;
    mLookPhase = 0;
    mIsAlert = false;
    setAnim(0, -1, false);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    stopSE(sead::SafeString("SE_Soldier_DASH"), 0);
    mTurnsFast = true;
}

void EnemySoldierStateBase::executeAppearAfter()
{
    EnemySoldierStateBase* soldier;
    if (!sEventMgr->mCurrent) {
        if (mOnFound[0] == 0) {
            s32 onFound = mOnFound[1];
            if ((onFound & 1) == 0 || onFound == 0) goto L30;
        }
        soldier = (EnemySoldierStateBase*)checkDerivedRuntimeTypeInfo(EnemySoldier::getRuntimeTypeInfoStatic());
        if (soldier) soldier = this;
        if (soldier) {
            s32 adjust = mOnFound[1];
            s32 object = (s32)((u8*)soldier + (adjust >> 1));
            ((void (*)(s32))((adjust & 1) == 0 ? mOnFound[0] : field<s32>(field<s32>(object, 0x0), mOnFound[0])))(object);
            return;
        }
    L30:;
        exitState(&mStateMachine, 3);
        ((StateMachineBase*)&mStateMachine)->setState(3);
        enterState(&mStateMachine);
    }
}

void EnemySoldierStateBase::executeGrassAppear()
{
    EnemySoldierStateBase* soldier;
    bool isEnd = isAnimEnd();
    if (isEnd) {
        if (mOnFound[0] == 0) {
            s32 onFound = mOnFound[1];
            if ((onFound & 1) == 0 || onFound == 0) goto L2E;
        }
        soldier = (EnemySoldierStateBase*)checkDerivedRuntimeTypeInfo(EnemySoldier::getRuntimeTypeInfoStatic());
        if (soldier) soldier = this;
        if (soldier) {
            s32 adjust = mOnFound[1];
            s32 object = (s32)((u8*)soldier + (adjust >> 1));
            ((void (*)(s32))((adjust & 1) == 0 ? mOnFound[0] : field<s32>(field<s32>(object, 0x0), mOnFound[0])))(object);
            return;
        }
    L2E:;
        exitState(&mStateMachine, 3);
        ((StateMachineBase*)&mStateMachine)->setState(3);
        enterState(&mStateMachine);
    }
}

void EnemySoldierStateBase::enterReaction()
{

}

void EnemySoldierStateBase::updateModelAndShadow()
{
    sead::Vector3f shadowPosition;
    f32 x;
    updateModel(NULL, 0);
    s32 shadowJoint = mShadowJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[shadowJoint];
    shadowPosition.x = matrix34f->m[0][3];
    shadowPosition.y = matrix34f->m[1][3];
    shadowPosition.z = matrix34f->m[2][3];
    mShadow->setPosition(&shadowPosition);
}

void EnemySoldierStateBase::exitAppearAfter(SoldierBaseState next)
{
    mFlags &= ~2;
    mEnemyFlags |= 0x130;
    if (next != cSoldierBaseState_AppearAfter) {
        mEnemyFlags |= 0x80;
        mWatchesForPlayer = true;
        mIsAppearing = false;
        mIsAlert = true;
    }
}

void EnemySoldierStateBase::exitGrassAppear(SoldierBaseState next)
{
    mWatchesForPlayer = true;
    mIsAppearing = false;
    mIsAlert = true;
}

void EnemySoldierStateBase::enterAppearAfter()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemySoldierStateBase::enterGrassAppear()
{
    s32 appearAnim = mAppearAnim;
    if (appearAnim < 0) {
        mIsDead = true;
    } else {
        setAnim(appearAnim, -1, false);
        updateAnim();
        mWatchesForPlayer = false;
        mIsAppearing = true;
    }
}
