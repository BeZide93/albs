#include "Actor/Enemy/EnemyRupeeLikeStateBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyLikeLikeBase.hpp"
#include "Actor/Enemy/EnemyShooterStateBaseParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKyameron.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "System/StateMachineEnemySoldier.hpp"
#include "Types.hpp"

void EnemyRupeeLikeStateBase::calc()
{
    sead::Matrix34f bodyMatrix;
    sead::Matrix34f playerMatrix;
    u16 chaseWaitTimer = mChaseWaitTimer;
    if (chaseWaitTimer != 0) mChaseWaitTimer = chaseWaitTimer - 1;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 8 && state != 9 && !isAttackBlocked() && checkReaction(0, NULL)) {
            exitState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine, 8);
            ((StateMachineBase*)&mStateMachine)->setState(8);
            enterState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine);
        }
        stopFall(&mVelocity.y);
        mStateMachine.execute();
        applyGravity(&mVelocity.y, true, getGravity());
        move();
        updateCollision();
        updateModel(NULL, 0);
        if (mIsHoldingPlayer) {
            PlayerMgr* playerMgr = sPlayerMgr;
            if (playerMgr) {
                s32 centerJoint = mCenterJoint;
                nn::math::MTX34Copy(&bodyMatrix, &mModel->mSkeletonState->mMatrices[centerJoint]);
                makeEatenPlayerMatrix(&playerMatrix, &bodyMatrix);
                playerMgr->grabByLikeLike(&playerMatrix, mIsStruggling, mEatDamage);
            }
        }
    }
}

void EnemyRupeeLikeStateBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyRupeeLikeStateBase::executeEat()
{
    u16 timer;
    chaseRate(&mAngle, 0, 0x16C16C1, 0x38E38E3, 0.5f);
    if (getAnim() == 1 && isAnimEnd()) playAnim(2, -1, 0);
    chaseRate(&mPosition, *Actor::getPlayerPosition(), 0.5f, 0.1f, 1.0f);
    u16 rupeeTimer = mRupeeTimer;
    if (rupeeTimer != 0) {
        mRupeeTimer = rupeeTimer - 1;
    } else {
        mRupeeTimer = 0xA;
        if (mIsRupeeLike == 1) {
            PlayerMgr* playerMgr = sPlayerMgr;
            if (playerMgr && playerMgr->getRupeeNum() > 0) playerMgr->addRupees(-1);
        }
    }
    countStruggles();
    bool isRupeeLike = mIsRupeeLike;
    u16 struggleNum = mStruggleNum;
    if (!isRupeeLike) {
        if (struggleNum > 0x28) goto L66;
    } else if (struggleNum > 0x32) {
        goto L66;
    }
    timer = mTimer;
    if (timer != 0) {
        mTimer = timer - 1;
    } else {
        if (!isRupeeLike) {
            PlayerMgr* playerMgr2 = sPlayerMgr;
            if (playerMgr2) {
                s32 itemLevel = playerMgr2->getItemLevel(1);
                if (itemLevel == 0 || (u32)itemLevel >= 3) goto L66;
                if ((u32)playerMgr2->getItemLevel(1) < 3) playerMgr2->loseShield();
            }
        }
        u8 stateAfterEat = mStateAfterEat;
        exitState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine, stateAfterEat);
        ((StateMachineBase*)&mStateMachine)->setState((s8)stateAfterEat);
        enterState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine);
    }
    return;
L66:;
    exitState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine, 6);
    ((StateMachineBase*)&mStateMachine)->setState(6);
    enterState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine);
}

void EnemyRupeeLikeStateBase::executeRun()
{
    f32 stepRate = updateWalk(0.33f) * 3.030303f;
    f32 animSpeed = stepRate * stepRate * 2.5f;
    if (animSpeed < 1.0f) {
        animSpeed = 1.0f;
    } else if (animSpeed > 2.5f) {
        animSpeed = 2.5f;
    }
    setAnimSpeed(animSpeed);
    u16 turnTimer = mTurnTimer;
    if (turnTimer != 0) {
        mTurnTimer = turnTimer - 1;
    } else if (isAnimFrame(0.0f)) {
        u8 stateAfterRun = mStateAfterRun;
        exitState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine, stateAfterRun);
        ((StateMachineBase*)&mStateMachine)->setState((s8)stateAfterRun);
        enterState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine);
    }
}

void EnemyRupeeLikeStateBase::executeSpit()
{
    sead::Vector3f toStart;
    f32 x;
    toStart.setSub(mEatStartPosition, mPosition);
    s32 angle = getAngle(toStart.x, toStart.z);
    mTargetAngle = angle;
    chaseRate(&mAngle, angle, 0x16C16C1, 0x4444444, 0.5f);
    if (isAnimEnd()) {
        mVelocity.y = getGroundVelocityY();
        exitState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine, 7);
        ((StateMachineBase*)&mStateMachine)->setState(7);
        enterState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine);
    }
}

void EnemyRupeeLikeStateBase::executeWalk()
{
    updateWalk(0.04f);
    u16 turnTimer = mTurnTimer;
    if (turnTimer != 0) {
        mTurnTimer = turnTimer - 1;
    } else {
        u32 newAngle = sPadMgr->mRandom.getU32(0x671C71C7);
        if ((s32)(newAngle & 1) != 0) newAngle = -newAngle;
        mTargetAngle = newAngle;
        mTurnTimer = 0x64;
    }
    if (!isNearHome(&mPosition, mHomeRange)) {
        exitState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine, 1);
        ((StateMachineBase*)&mStateMachine)->setState(1);
        enterState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine);
        return;
    }
    if (mChaseWaitTimer == 0 && isNearHome(Actor::getPlayerPosition(), mHomeRange)) {
        exitState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine, 2);
        ((StateMachineBase*)&mStateMachine)->setState(2);
        enterState((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine);
    }
}

EnemyRupeeLikeStateBase::EnemyRupeeLikeStateBase(ActorParam* param, bool isRupeeLike, EnemyParam* enemyParam)
    : EnemyLikeLikeBase(param, isRupeeLike, enemyParam)
{
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mStateAfterEat = 6;
    mStateAfterRun = 0;
    mIsHoldingPlayer = false;
}
