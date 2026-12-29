#include "Actor/Enemy/EnemyRopaJump.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyRopa.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyRopa::enterDie()
{
    die(-1);
}

void EnemyRopa::enterJump()
{
    sead::Vector3f target;
    sead::Vector3f toTarget;
    s32 angleToTarget;
    f32 z;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 playerX = playerPosition->x;
    f32 offsetX = playerX - mStartPosition.x;
    f32 offsetZ = playerPosition->z - mStartPosition.z;
    f32 chaseRadius = mChaseRadius;
    if (!(chaseRadius * chaseRadius > offsetX * offsetX + offsetZ * offsetZ)) {
        target.setAdd(mStartPosition, mPosition);
        target.setMul(target, 0.5f);
        f32 radius = getRandom()->getF32() * 1.0f + 2.0f;
        u32 randomAngle = getRandom()->getU32();
        f32* sinCos = &sSinCosTable[(randomAngle >> 0x18) * 4];
        target.x = target.x + (*sinCos + sinCos[1] * ((f32)(u32)(randomAngle & 0xFFFFFF) * 5.9604645e-8f)) * radius;
        target.z = target.z + (sinCos[2] + sinCos[3] * ((f32)(u32)(randomAngle & 0xFFFFFF) * 5.9604645e-8f)) * radius;
        mChaseRadius = mBaseChaseRadius;
    } else {
        target.x = playerX;
        target.y = playerPosition->y;
        target.z = playerPosition->z;
        mChaseRadius = mBaseChaseRadius + 2.0f;
    }
    toTarget.setSub(target, mPosition);
    toTarget.y = 0.0f;
    toTarget.normalize();
    z = toTarget.z;
    f32 directionX = toTarget.x;
    if (z == 0.0f && directionX == 0.0f) {
        angleToTarget = 0;
    } else if (!(z >= 0.0f)) {
        if (!(directionX >= 0.0f)) {
            if (!(z <= directionX)) {
                angleToTarget = (s32)(s32)0xC0000000 - atanTable(z / directionX);
            } else {
                angleToTarget = atanTable(directionX / z) + (s32)(s32)0x80000000;
            }
        } else if (!(-z >= directionX)) {
            angleToTarget = atanTable(-z / directionX) + 0x40000000;
        } else {
            angleToTarget = (s32)(s32)0x80000000 - atanTable(directionX / -z);
        }
    } else if (!(directionX >= 0.0f)) {
        if (!(z >= -directionX)) {
            angleToTarget = atanTable(z / -directionX) + (s32)(s32)0xC0000000;
        } else {
            angleToTarget = -atanTable(-directionX / z);
        }
    } else if (!(z >= directionX)) {
        angleToTarget = 0x40000000 - atanTable(z / directionX);
    } else {
        angleToTarget = atanTable(directionX / z);
    }
    mMoveAngle = angleToTarget;
    mSpeed = 0.0f;
    mJumpTimer.mDuration = 0x23;
    mJumpTimer.mRate = 0.028571429f;
    mJumpTimer.mTime = 0;
    playAnim(1, 4, 0);
    mJointCallback.mStartTilt = mJointCallback.mTilt;
    s32 sEnemyRopaJumpTilt2 = sEnemyRopaJumpTilt;
    mJointCallback.mTimer.mDuration = 0x14;
    mJointCallback.mTargetTilt = sEnemyRopaJumpTilt2;
    mJointCallback.mTimer.mRate = 0.05f;
    mJointCallback.mTimer.mTime = 0;
    mJointCallback.mTiltCurve = 0;
    mTiltStep = 0;
    playSE(sead::SafeString("SE_Ropa_JUMP"), NULL);
}
