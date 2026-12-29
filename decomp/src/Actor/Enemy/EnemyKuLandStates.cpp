#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKuLand.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyKuLand::executeChase()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f target;
    s32 headAngle;
    sead::Vector3f toTarget;
    sead::Vector3f moved;
    sead::Vector3f vector;
    sead::Vector3f toPlayer;
    f32 x;
    s32 newHeadAngle;
    s32 v;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    F3 q1;
    vector.setAdd(*Actor::getPlayerPosition(), mTargetOffset);
    f32 toTargetX = mPosition.x - vector.x;
    f32 toTargetZ = mPosition.z - vector.z;
    if (toTargetX * toTargetX + toTargetZ * toTargetZ >= 1.0f) {
        if (mTargetTimer.mTime < mTargetTimer.mDuration) goto L2A;
        mTargetTimer.mDuration = 0xF;
        mTargetTimer.mRate = 0.06666667f;
        mTargetTimer.mTime = 0;
    }
    q1 = chooseTargetOffset();
    offsetX = q1.v[0];
    offsetY = q1.v[1];
    offsetZ = q1.v[2];
    mTargetOffset.x = offsetX;
    mTargetOffset.y = offsetY;
    mTargetOffset.z = offsetZ;
L2A:;
    u32 time = mChaseTimer.mTime;
    if (time < mChaseTimer.mDuration) mChaseTimer.mTime = (s32)time + 1;
    u32 time2 = mTargetTimer.mTime;
    if (time2 < mTargetTimer.mDuration) mTargetTimer.mTime = (s32)time2 + 1;
    vector2.setAdd(*Actor::getPlayerPosition(), mTargetOffset);
    target = vector2;
    vector3.setSub(target, mPosition);
    toTarget = vector3;
    approach(&mAngle, angleOf(toTarget), 0.1f);
    f32 speed = mSpeed * 1.0015f;
    mSpeed = speed;
    if (speed > 0.044f) speed = 0.044f;
    mSpeed = speed;
    makeVector(&mVelocity, mAngle, speed);
    moved = mVelocity;
    mPosition.setAdd(mPosition, moved);
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    vector4 = toPlayer;
    s32 playerAngle = angleOf(vector4);
    headAngle = playerAngle - mAngle;
    if ((u32)absAngle(&headAngle) >= 0x3C71C6E0) {
        newHeadAngle = 0;
    } else {
        s32 angle = headAngle;
        if (angle < -0x3C71C6E0) {
            headAngle = -0x3C71C6E0;
        } else if (0x3C71C6E0 < angle) {
            headAngle = 0x3C71C6E0;
        }
        newHeadAngle = headAngle;
    }
    mTargetHeadAngle = newHeadAngle;
}

void EnemyKuLand::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyKuLand::enterWait()
{
    f32 x;
    mTargetHeadAngle = 0;
    mEnemyFlags &= ~0x84;
    s32 duration = (s32)getRandom()->getU32(0x1E) + 0x3C;
    mWaitTimer.mDuration = duration;
    if (duration == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mWaitTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = getGroundVelocityY();
    changeAnim(2, 0, 0);
    setAnimFrame(0.0f);
    setAnimSpeed(0.0f);
}

void EnemyKuLand::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 5 : 3);
}

void EnemyKuLand::enterChase()
{
    s32 v;
    F3 q1;
    mSpeed = 0.04f;
    mChaseTimer.mDuration = 0xC8;
    mChaseTimer.mRate = 0.005f;
    mChaseTimer.mTime = 0;
    mTargetTimer.mDuration = 0xF;
    mTargetTimer.mRate = 0.06666667f;
    mTargetTimer.mTime = 0;
    mVelocity.y = getGravity();
    q1 = chooseTargetOffset();
    f32 offsetX = q1.v[0];
    f32 offsetY = q1.v[1];
    f32 offsetZ = q1.v[2];
    mTargetOffset.x = offsetX;
    mTargetOffset.y = offsetY;
    mTargetOffset.z = offsetZ;
    playAnim(1, -1, 0);
}

void EnemyKuLand::executeToFieldEd()
{
    if (isAnimEnd()) mStateMachine.change(cState_Chase);
}

void EnemyKuLand::executeToFieldSt()
{
    if (!isAnimEnd()) {
        mPosition.setAdd(mPosition, mVelocity);
        return;
    }
    mStateMachine.change(cState_ToFieldEd);
}
