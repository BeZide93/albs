#include "Actor/Enemy/EnemyGueldManStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGueldMan.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyGueldMan::executeAppear()
{
    sead::Vector3f toPlayer;
    f32 sin;
    s32 cos[2];
    f32 x;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Move);
    }
    s32 framesLeft = mTimer.mDuration - mTimer.mTime;
    if (framesLeft <= 1) framesLeft = 1;
    f32 speed = mSpeed;
    mSpeed = speed + (0.06f - speed) * (1.0f / (f32)framesLeft);
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer.y = 0.0f;
    toPlayer.normalize();
    s32 playerAngle = angleOf(toPlayer);
    chaseRate(&mMoveAngle, playerAngle, 0, sEnemyGueldManAppearTurnMax, 0.25f);
    sinCos(&sin, (f32*)cos, mMoveAngle);
    mVelocity.x = mSpeed * sin;
    mVelocity.z = mSpeed * field<f32>(cos, 0x0);
}

void EnemyGueldMan::enterDie()
{
    die(-1);
}

void EnemyGueldMan::executeRunAway()
{
    f32 direction3;
    f32 b2024;
    f32 direction2;
    f32 b1024;
    sead::Vector3f direction;
    f32 y;
    f32 z;
    s32 startTime;
    f32 x = mPosition.x;
    f32 offsetX = mLastPosition.x - x;
    f32 offsetZ = mLastPosition.z - mPosition.z;
    if (offsetX * offsetX + offsetZ * offsetZ <= 0.1f) {
        u32 time = mTimer.mTime;
        if (time < mTimer.mDuration) {
            mTimer.mTime = (s32)time + 1;
            goto L1E;
        }
        u32 randomAngle = getRandom()->getU32(0x2AAAAAAA);
        s32 newAngle = (s32)(randomAngle + mAngle) + 0x6AAAAAAB;
        mAngle = newAngle;
        mMoveAngle = newAngle;
        startTime = 0;
        mTimer.mDuration = 0x3C;
    } else {
        y = mPosition.y;
        z = mPosition.z;
        mLastPosition.x = x;
        mLastPosition.y = y;
        mLastPosition.z = z;
        startTime = 0;
        mTimer.mDuration = 0x3C;
    }
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = startTime;
L1E:;
    s32 anim = getAnim();
    if (anim == 4) {
        direction.setSub(*Actor::getPlayerPosition(), mPosition);
        direction.y = 0.0f;
        direction.normalize();
        s32 playerAngle = angleOf(direction);
        chaseRate(&mAngle, playerAngle + (s32)(s32)0x80000000, 0, sEnemyGueldManRunTurnMax, 0.2f);
        mMoveAngle = mAngle;
        if (isAnimEnd()) changeAnim(5, -1, 0);
    } else if (anim == 5) {
        f32 speed = mSpeed;
        mSpeed = speed + (0.15f - speed) * 0.5f;
        sinCos(&direction2, &b1024, mMoveAngle);
        mVelocity.x = mSpeed * direction2;
        mVelocity.z = mSpeed * b1024;
    } else if (anim == 6) {
        if (isAnimEnd()) changeAnim(5, -1, 0);
        f32 speed2 = mSpeed;
        mSpeed = speed2 + (0.1f - speed2) * 0.5f;
        sinCos(&direction3, &b2024, mMoveAngle);
        mVelocity.x = mSpeed * direction3;
        mVelocity.z = mSpeed * b2024;
    }
    applyGravity(&mVelocity.y, true, getGravity());
}

void EnemyGueldMan::enterFall()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags = (mEnemyFlags | 4) & ~128;
    changeAnim(3, -1, 0);
    setModelVisible(false);
}

void EnemyGueldMan::enterHide()
{
    mEnemyFlags &= ~0x87;
    mSpeed = 0.0f;
    changeAnim(0, -1, 0);
    mSandDiver.useHiddenContacts();
    mSandDiver.hide();
    s32 duration = (s32)getRandom()->getU32(0x3C) + 0x3C;
    mTimer.mDuration = duration;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    if (mReturnsToLastPosition) {
        mPrevPosition = mLastPosition;
        mPosition = mLastPosition;
    }
}

void EnemyGueldMan::enterIdle()
{
    mEnemyFlags &= ~0x87;
    mSpeed = 0.0f;
    changeAnim(0, -1, 0);
    mSandDiver.useHiddenContacts();
    mSandDiver.hide();
}

void EnemyGueldMan::enterMove()
{
    mEnemyFlags |= 0x84;
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        s32 duration = (s32)getRandom()->getU32(0x78) + 0x78;
        mTimer.mDuration = duration;
        if (duration == 0) {
            mTimer.mRate = 0.0f;
        } else {
            mTimer.mRate = 1.0f / (f32)(u32)duration;
        }
        mTimer.mTime = 0;
    }
    changeAnim(0, -1, 0);
}

void EnemyGueldMan::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Idle) {
        if (mLife > 0) {
            if (mSandDiver.mState < cSandDiverState_Above) {
                mStateMachine.change(cState_Move);
                return;
            }
            mStateMachine.change(cState_RunAway);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}
