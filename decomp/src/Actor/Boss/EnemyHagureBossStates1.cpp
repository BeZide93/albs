#include "Actor/Boss/EnemyHagureBossStates1.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

// Pushes it back from the edges of the room; returns whether it was near one.
bool EnemyHagureBoss::keepInArea()
{
    f32 x = mPosition.x;
    s32 isNearEdge = 0;
    f32 minX = sEnemyHagureBossAreaMin.x + 4.0f;
    if (x < minX) {
        isNearEdge = 1;
        x = x + (minX - x) * 0.1f;
        mPosition.x = x;
    }
    f32 maxX = sEnemyHagureBossAreaMax.x - 4.0f;
    if (x > maxX) {
        isNearEdge = 1;
        mPosition.x = x + (maxX - x) * 0.1f;
    }
    f32 z = mPosition.z;
    f32 minZ = sEnemyHagureBossAreaMin.z + 4.0f;
    if (z < minZ) {
        isNearEdge = 1;
        z = z + (minZ - z) * 0.1f;
        mPosition.z = z;
    }
    f32 newZ = z;
    f32 maxZ = sEnemyHagureBossAreaMax.z - 4.0f;
    if (!(newZ > maxZ)) {
        if (isNearEdge == 0) return isNearEdge;
    } else {
        isNearEdge = 1;
        newZ = newZ + (maxZ - newZ) * 0.1f;
        mPosition.z = newZ;
    }
    f32 y = mPosition.y;
    mPrevPosition.x = mPosition.x;
    mPrevPosition.y = y;
    mPrevPosition.z = newZ;
    return isNearEdge;
}

void EnemyHagureBoss::executeBlaze()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    f32 x;
    u32 time;
    toPlayer = *&sead::Vector3f::zero;
    updateAlpha(true);
    toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
    angleOf(toPlayer2);
    s32 playerAngle = angleOf(toPlayer2);
    chaseRate(&mAngle, playerAngle, 0, sEnemyHagureBossTurnSpeed, 0.1f);
    u8 step = mStep;
    if (step == 0) {
        bool isRaised = isAnimEnd();
        if (!isRaised) goto L67;
        mStep++;
        playAnim(0xB, -1, 0);
    } else if (step != 1) {
        if (step != 2) goto L6A;
        f32 speed2 = mSpeed;
        mSpeed = speed2 + -speed2 * 0.25f;
        bool isLowered = isAnimEnd();
        if (!isLowered) goto L67;
        mStateMachine.change(cState_Move);
        goto L67;
    }
    time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 toPlayerX = playerPosition->x - mPosition.x;
        f32 toPlayerZ = playerPosition->z - mPosition.z;
        f32 speed = mSpeed;
        mSpeed = speed + (toPlayerX * toPlayerX + toPlayerZ * toPlayerZ > 64.0f ? 0.04f - speed : -speed) * 0.25f;
    } else {
        mStep++;
        playAnim(0xC, -1, 0);
    }
L67:;
    if (mStep == 0) goto L6D;
L6A:;
    moveForward(mAngle);
L6D:;
    s32 anim = getAnim();
    if (anim == 0xB) {
        u32 fireTime = mFireTimer.mTime;
        if (fireTime < mFireTimer.mDuration) {
            mFireTimer.mTime = (s32)fireTime + 1;
        } else {
            mFireTimer.mDuration = 2;
            mFireTimer.mRate = 0.5f;
            mFireTimer.mTime = 0;
            mBreathesFire = true;
        }
    }
}

void EnemyHagureBoss::executeWarpS()
{
    sead::Vector3f toPlayer;
    f32 x;
    f32 speed;
    f32 toPlayerX;
    f32 x16;
    sead::Vector3f* playerPosition;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    chaseRate(&mAngle, angleOf(toPlayer), 0xB60B60, 0x71C71C7, 1.0f);
    u8 step = mStep;
    if (step == 0) {
        if (mPhase < 3) {
            f32 alpha = mAlpha;
            f32 newAlpha = alpha + (mTargetAlpha - alpha) * 0.1f;
            mAlpha = newAlpha;
            f32 targetAlpha = mTargetAlpha;
            if (newAlpha > targetAlpha + 0.1f) return;
            mAlpha = targetAlpha;
        }
        mStep = 1;
    } else if (step != 1) {
        goto L4F;
    }
    speed = mSpeed;
    mSpeed = speed + (0.1f - speed) * 0.5f;
    moveForward(mAngle);
    playerPosition = Actor::getPlayerPosition();
    toPlayerX = playerPosition->x - mPosition.x;
    x16 = playerPosition->z - mPosition.z;
    if (toPlayerX * toPlayerX + x16 * x16 < 25.0f) {
        mStep++;
        changeAnim(0x14, -1, 0);
    }
L4F:;
    if (mStep == 2) {
        f32 speed2 = mSpeed;
        mSpeed = speed2 + -speed2 * 0.05f;
        moveForward(mAngle);
        if (isAnimEnd() && updateAlpha(false)) {
            mSpeed = 0.0f;
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
            mStateMachine.change(cState_Move);
        }
    }
}
