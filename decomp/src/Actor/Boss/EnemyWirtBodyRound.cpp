#include "Actor/Boss/EnemyWirtBodyRound.hpp"

#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

bool EnemyWirtBody::onHit(ContactInfo* contact)
{
    return EnemyBase::onHit(contact);
}

void EnemyWirtBody::executeRound()
{
    sead::Vector3f fromStart;
    s32 angleDiff;
    sead::Vector3f toTarget;
    f32 x;
    s32 nextState;
    turnToPlayer();
    angleDiff = mRoundAngle - mTargetRoundAngle;
    if ((u32)absAngle(&angleDiff) < 0x20000000) {
        u32 time = mTimer.mTime;
        u32 duration = mTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mTimer.mTime = time;
        }
        if (time >= duration) {
            chase(&mRoundSpeed, 0, sRoundDeceleration);
            chase(&mRoundAngle, mTargetRoundAngle, mRoundSpeed);
            goto L48;
        }
        if (!mIncreasesRoundAngle) {
            u32 v3 = getRandom()->getU32(2);
            mTargetRoundAngle = (-v3 << 0x1D) + mTargetRoundAngle + (s32)(s32)0xC0000000;
        } else {
            u32 v4 = getRandom()->getU32(2);
            mTargetRoundAngle = (s32)((v4 << 0x1D) + mTargetRoundAngle) + 0x40000000;
        }
    }
    chase(&mRoundSpeed, sRoundSpeedMax, sRoundAcceleration);
    chase(&mRoundAngle, mTargetRoundAngle, mRoundSpeed);
L48:;
    fromStart.setSub(mPosition, mStartPosition);
    f32 x9 = fromStart.x;
    f32 z = fromStart.z;
    f32 distance = __builtin_sqrtf(x9 * x9 + z * z);
    f32 radius = 3.0f;
    f32 diff = radius - distance;
    if (diff > 0.05f) {
        radius = distance + 0.05f;
    } else if (diff < -0.05f) {
        radius = distance - 0.05f;
    }
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = radius;
    rotateY(&mTargetPosition, mRoundAngle);
    mTargetPosition.setAdd(mTargetPosition, mStartPosition);
    toTarget.setSub(mTargetPosition, mPosition);
    mVelocity = toTarget;
    if (mShieldNum <= 0) {
        nextState = 7;
    } else {
        if (mRoundSpeed != 0) return;
        nextState = 8;
    }
    mStateMachine.change(nextState);
}
