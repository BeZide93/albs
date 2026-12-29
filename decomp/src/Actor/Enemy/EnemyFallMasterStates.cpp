#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyFallMaster.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemyFallMaster::executeAirWait()
{
    sead::Vector3f shadowPosition;
    mFollowPosition = mPosition;
    if (mFallShadow) {
        f32 x = mFollowPosition.x;
        f32 y = mFollowPosition.y;
        shadowPosition.z = mFollowPosition.z;
        shadowPosition.x = x;
        shadowPosition.y = y;
        mFallShadow->setPosition(&shadowPosition);
    }
    if (isAnimEnd()) mStateMachine.change(cState_Disappear);
}

void EnemyFallMaster::enterDie()
{
    mGravity = 0.0f;
    forceDie(-1);
}

void EnemyFallMaster::enterFall()
{

}

void EnemyFallMaster::enterHide()
{
    s16 waitFrames;
    Timer* timer;
    s32 v4;
    mCodeMask = 0xD9F;
    mEnemyFlags &= ~0xB7;
    mFallShadow->setVisible(false);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mGravity = 0.0f;
    if (mLife <= 0) {
        setLife(getLifeMax());
        waitFrames = mArgs[2];
        if (waitFrames == 0) {
            mStateTimer.mDuration = 0x438;
            mStateTimer.mRate = 0.0009259259f;
            mStateTimer.mTime = 0;
            return;
        }
        timer = &mStateTimer;
        v4 = 0;
        mStateTimer.mDuration = waitFrames;
        if (waitFrames != 0) goto L3C;
    } else {
        waitFrames = mArgs[1];
        if (waitFrames == 0) {
            mStateTimer.mDuration = 0x1E0;
            mStateTimer.mRate = 0.0020833334f;
            mStateTimer.mTime = 0;
            return;
        }
        timer = &mStateTimer;
        v4 = 0;
        mStateTimer.mDuration = waitFrames;
        if (waitFrames != 0) goto L3C;
    }
    timer->mRate = 0.0f;
    goto L23;
L3C:;
    timer->mRate = 1.0f / (f32)(u32)waitFrames;
L23:;
    timer->mTime = v4;
}

void EnemyFallMaster::enterWait()
{
    mEnemyFlags |= 0x85;
    mGravity = 0.0f;
    mStateTimer.mDuration = 0x78;
    mStateTimer.mRate = 0.008333334f;
    mStateTimer.mTime = 0;
    mIceReaction = 0;
    setFreezeFrames(-1, -1);
    changeAnim(4, -1, 0);
}

void EnemyFallMaster::executeReaction()
{
    sead::Vector3f shadowPosition;
    f32 x;
    f32 y;
    s32 nextState;
    mFollowPosition = mPosition;
    if (mFallShadow) {
        x = mFollowPosition.x;
        y = mFollowPosition.y;
        shadowPosition.z = mFollowPosition.z;
        shadowPosition.x = x;
        shadowPosition.y = y;
        mFallShadow->setPosition(&shadowPosition);
    }
    if ((u8)mReaction->mStateMachine.mState == cState_Hide) {
        mModelScale.x = 1.0f;
        mModelScale.y = 1.0f;
        mModelScale.z = 1.0f;
        if (mLife <= 0) {
            nextState = 0xA;
        } else if (!mLeavesAfterReaction) {
            nextState = (u8)mStateMachine.mPrevState;
            if (nextState != 3) nextState = 2;
        } else {
            mLeavesAfterReaction = false;
            nextState = 7;
        }
        mStateMachine.change(nextState);
    }
}

void EnemyFallMaster::executeAttackEnd()
{
    sead::Matrix34f grabMatrix;
    sead::Vector3f grabPosition;
    PlayerMgr* playerMgr = sPlayerMgr;
    if (playerMgr) {
        s32 playerAngle = *playerMgr->mPlayerAngle;
        grabPosition.setAdd(mPosition, mPlayerOffset);
        makeMatrixY(&grabMatrix, playerAngle, &grabPosition);
        playerMgr->setGrabMatrix(&grabMatrix);
    }
}

void EnemyFallMaster::executeDisappear()
{
    sead::Vector3f shadowPosition;
    f32 newVelocityY = mVelocity.y + 0.04f;
    if (newVelocityY > 0.7f) newVelocityY = 0.7f;
    mVelocity.y = newVelocityY;
    f32 startY = mStartPosition.y;
    f32 y2 = mPosition.y;
    mFollowPosition.y = y2;
    f32 raisedHeight = y2 - startY;
    mPosition.x = mFollowPosition.x;
    mPosition.z = mFollowPosition.z;
    Shadow* fallShadow = mFallShadow;
    if (raisedHeight > 16.0f) raisedHeight = 16.0f;
    f32 raisedRate = raisedHeight * 0.0625f;
    if (fallShadow) {
        shadowPosition = mFollowPosition;
        mFallShadow->setPosition(&shadowPosition);
    }
    f32 newAlpha = 1.0f;
    if (!(raisedRate <= 0.75f)) newAlpha = raisedRate >= newAlpha ? 0.0f : -1.0f * (raisedRate - 0.75f) / 0.25f + newAlpha;
    mModel->mAlpha = newAlpha;
    if (raisedRate >= 1.0f) mStateMachine.change(cState_Hide);
}

void EnemyFallMaster::exitAttack(s32 next)
{
    mGravity = 0.0f;
}

void EnemyFallMaster::enterAppear()
{
    sead::Vector3f followOffset;
    f32 x;
    f32 y;
    f32 z;
    mCodeMask = 0xD9F;
    mEnemyFlags = (mEnemyFlags & ~4 | 128) & ~0x31 | 2;
    mFollowRate = 0.05f;
    mFollowMaxStep = 0.0f;
    mGravity = 0.05f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    PlayerMgr* playerMgr = sPlayerMgr;
    if (!playerMgr) {
        x = mStartPosition.x;
        y = mStartPosition.y;
        z = mStartPosition.z;
        followOffset.x = 0.0f;
        followOffset.y = 0.0f;
        followOffset.z = 0.0f;
    } else {
        sead::Vector3f* playerPosition = playerMgr->mPlayerPosition;
        x = playerPosition->x;
        y = playerPosition->y;
        z = playerPosition->z;
        if (!playerMgr->isPlayerScaled()) {
            makeVector(&followOffset, *playerMgr->mPlayerAngle, -3.0f);
        } else {
            PlayerWallInfo* wallInfo = playerMgr->mWallInfo;
            f32 x6 = wallInfo->mNormal.x;
            f32 y2 = wallInfo->mNormal.y;
            followOffset.z = wallInfo->mNormal.z;
            followOffset.x = x6;
            followOffset.y = y2;
            followOffset.setMul(followOffset, 2.0f);
        }
    }
    mBaseHeight = mPosition.y;
    mAngle = (s32)(s32)0x80000000;
    mTargetAngle = (s32)(s32)0x80000000;
    mFollowPosition.x = x;
    mFollowPosition.y = y;
    mFollowPosition.z = z;
    mFollowPosition.y += 16.0f;
    mFollowPosition.setAdd(mFollowPosition, followOffset);
    mPosition = mFollowPosition;
    mFallShadow->setVisible(true);
    mFallShadow->setPosition(&mFollowPosition);
    mStateTimer.mDuration = 0x5A;
    mStateTimer.mRate = 0.011111111f;
    mStateTimer.mTime = 0;
    mChaseTimer.mDuration = 0xF0;
    mChaseTimer.mRate = 0.004166667f;
    mChaseTimer.mTime = 0;
    mStep = 0;
    mFadeInTimer.mDuration = 0x14;
    mFadeInTimer.mRate = 0.05f;
    mFadeInTimer.mTime = 0;
    playAnim(0, -1, 0);
    mIceReaction = 1;
    setFreezeFrames(0xF, 0x1E);
}

void EnemyFallMaster::enterAttack()
{
    f32 x;
    PlayerMgr* playerMgr = sPlayerMgr;
    if (playerMgr) {
        sead::Vector3f* playerPosition = playerMgr->mPlayerPosition;
        mPlayerOffset.x = playerPosition->x;
        mPlayerOffset.y = playerPosition->y;
        mPlayerOffset.z = playerPosition->z;
        mPlayerOffset.setSub(mPlayerOffset, mPosition);
    }
    mStateTimer.mDuration = 16;
    mStateTimer.mRate = 0.0625f;
    mStateTimer.mTime = 0;
    mEnemyFlags = mEnemyFlags & ~0x84 | 0x33;
    mFallShadow->setVisible(true);
    mModel->mAlpha = 1.0f;
    mFollowRate = 0.0f;
    mGravity = 0.0f;
    mStep = 0;
    mBaseHeight = mPosition.y;
    playAnim(2, 0, 0);
}

void EnemyFallMaster::executeLookAround()
{
    sead::Vector3f shadowPosition;
    mFollowPosition = mPosition;
    if (!mFallShadow) return;
    shadowPosition = mFollowPosition;
    mFallShadow->setPosition(&shadowPosition);
}

void EnemyFallMaster::enterAirWait()
{
    mEnemyFlags |= 0x85;
    mGravity = 0.0f;
    mStateTimer.start(120);
    mIceReaction = 0;
    setFreezeFrames(-1, -1);
    changeAnim(3, -1, 0);
}

void EnemyFallMaster::enterReaction()
{
    mEnemyFlags |= 0x30;
    mGravity = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyFallMaster::enterAttackEnd()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyFallMaster::enterDisappear()
{
    f32 x;
    mEnemyFlags = mEnemyFlags & ~0xB4 | 3;
    mFallShadow->setVisible(true);
    mModel->mAlpha = 1.0f;
    mFollowRate = 0.0f;
    mGravity = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mBaseHeight = mPosition.y;
    if (getAnim() == 3) return;
    playAnim(5, -1, 0);
}

void EnemyFallMaster::enterLookAround()
{
    mEnemyFlags |= 0x81;
    mStateTimer.mDuration = 0x78;
    mStateTimer.mRate = 0.008333334f;
    mStateTimer.mTime = 0;
    mGravity = 0.0f;
}
