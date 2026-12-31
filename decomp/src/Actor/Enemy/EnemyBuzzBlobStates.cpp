#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBuzzBlob.hpp"
#include "Actor/Enemy/EnemyBuzzBlobParts.hpp"
#include "Effect/Emitter.hpp"
#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemyBuzzBlob::executeChase()
{
    f32 x;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    moveToward(playerPosition, sEnemyBuzzBlobTurnMax, mSpeed);
    f32 speed = mSpeed;
    mSpeed = speed + (0.015f - speed) * 0.25f;
    if (isPlayerInHeight(0.0f) && getPlayerDistanceSq() <= 25.0f && isPlayerInHeight(0.0f)) {
        f32 x13 = mStartPosition.x - mPosition.x;
        f32 x14 = mStartPosition.z - mPosition.z;
        if (x13 * x13 + x14 * x14 <= 25.0f) return;
    }
    mStateMachine.change(cState_Home);
}

void EnemyBuzzBlob::executeAppear()
{
    mKeepsCameraFocus = true;
    if (!isAnimEnd()) {
        if (isAnimFrame(5.0f)) {
            mEnemyFlags |= 2;
            playSE(sead::SafeString("SE_EN_APPEAR_GROUND"), NULL);
        }
    } else {
        mStateMachine.change(cState_Walk);
        mVelocity.y = 0.0f;
    }
}

void EnemyBuzzBlob::enterDie()
{
    die(-1);
}

void EnemyBuzzBlob::executeBiriBiri()
{
    s32 v;
    if (mStep == 0) {
        v = isAnimEnd();
        if (v != 0) {
            mStep = 1;
            playAnim(5, 5, 0);
        }
    } else {
        u32 time = mTimer.mTime;
        if (mTimer.mDuration <= time) {
            setAnimBlend(0xA);
            mStateMachine.change(cState_Wait);
            setAnimBlend(8);
            return;
        }
        v = (s32)time + 1;
        mTimer.mTime = v;
    }
}

void EnemyBuzzBlob::enterHide()
{
    mEnemyFlags &= ~0x87;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyBuzzBlob::enterHome()
{
    mEnemyFlags |= 0x30;
    s32 v = (s32)getRandom()->getU32(0x78) + 0x3C;
    mTimer.mDuration = v;
    if (v == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)v;
    }
    mTimer.mTime = 0;
    changeAnim(2, -1, 0);
}

void EnemyBuzzBlob::enterWait()
{
    f32 x;
    mEnemyFlags |= 0x30;
    s32 v = (s32)getRandom()->getU32(0x64) + 0xC8;
    mTimer.mDuration = v;
    if (v == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)v;
    }
    mTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(1, -1, 0);
}

void EnemyBuzzBlob::enterWalk()
{
    mEnemyFlags |= 0x30;
    mTurnDirection = (getRandom()->getU32() & 2) - 1;
    mTimer.start(getRandom()->getU32(100) + 240);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStep = mTurnDirection != 0 ? 2 : 0;
    mTurnTimer.start(getRandom()->getU32(140) + 100);
    changeAnim(2, -1, 0);
}

void EnemyBuzzBlob::executeReaction()
{
    f32 x;
    EnemyReaction* reaction = mReaction;
    if ((u16)mArgs[2] == 1) {
        s32 state = (u8)reaction->mStateMachine.mState;
        if ((state != 0x1E && (u32)(state - 0xE) > 3) || mHitColorRate > 0.1f || mLife <= 0) mShowsHitColor = true;
    }
    if ((u8)reaction->mStateMachine.mState == cState_Hide) {
        mModelScale.x = 1.0f;
        mModelScale.y = 1.0f;
        mModelScale.z = 1.0f;
        if (mLife > 0) {
            mStateMachine.change(cState_Walk);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyBuzzBlob::enterChase()
{
    mEnemyFlags |= 0x30;
    changeAnim(3, -1, 0);
}
