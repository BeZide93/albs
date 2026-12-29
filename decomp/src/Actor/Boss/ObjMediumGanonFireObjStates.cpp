#include "Actor/Boss/ObjMediumGanonFireObjStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/ObjMediumGanonFireObj.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjMediumGanonFireObj::executeAppear()
{
    sead::Vector3f direction;
    s32 isDone;
    f32 rate;
    s32 step = mStep;
    if (step == 0) {
        u32 time = mTimer.mTime;
        u32 duration = mTimer.mDuration;
        if (time < duration) {
            isDone = 0;
            mTimer.mTime = (s32)time + 1;
        } else {
            isDone = 1;
        }
        if ((s32)duration != 0) {
            u32 time2 = mTimer.mTime;
            if ((s32)time2 != 0) {
                rate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mTimer.mRate;
                goto L36;
            }
        }
        rate = 0.0f;
    L36:;
        f32 scale = *mProfile->mBaseScale * rate;
        mScale.x = scale;
        mScale.y = scale;
        mScale.z = scale;
        f32 speed = (1.0f - rate) * 0.15f;
        mSpeed = speed;
        makeVector(&mVelocity, mAngle, speed);
        mVelocity.y = 0.0f;
        if (isDone != 0) {
            mStep++;
            mTimer.mDuration = 0;
            mTimer.mRate = 0.0f;
            mTimer.mTime = 0;
        }
    } else if (step == 1) {
        u32 time3 = mTimer.mTime;
        if (time3 >= mTimer.mDuration) {
            mStateMachine.change(cState_Attack);
            return;
        }
        mTimer.mTime = (s32)time3 + 1;
        direction.setSub(*Actor::getPlayerPosition(), mPosition);
        direction.y = 0.0f;
        direction.normalize();
        mAngle = angleOf(direction);
    }
}

void ObjMediumGanonFireObj::executeAttack()
{
    sead::Vector3f velocityDirection;
    sead::Vector3f direction;
    f32 rate;
    s32 step = mStep;
    f32 scale = 1.0f;
    f32 riseRate = 0.0f;
    if (step == 0) {
        u32 time = mTimer.mTime;
        if (time >= mTimer.mDuration) {
            mTimer.mDuration = 0x5A;
            mTimer.mRate = 0.011111111f;
            mTimer.mTime = 0;
            mStep = 1;
            return;
        }
        mTimer.mTime = (s32)time + 1;
        u32 duration = mTimer.mDuration;
        if ((s32)duration != 0) {
            u32 time2 = mTimer.mTime;
            if ((s32)time2 != 0) {
                rate = duration <= time2 ? scale : (f32)(u32)time2 * mTimer.mRate;
                goto L62;
            }
        }
        rate = riseRate;
    L62:;
        direction.setSub(*Actor::getPlayerPosition(), mPosition);
        direction.y = riseRate;
        direction.normalize();
        s32 targetAngle = angleOf(direction);
        chaseRate(&mAngle, targetAngle, 0, toInt((f32)sFireObjTurnSpeed * (scale - rate)), (scale - rate) * 0.25f);
        makeVector(&mVelocity, mAngle, scale);
        mVelocity.y = riseRate;
        makeVector(&mVelocity, mAngle, mSpeed);
        mVelocity.y = riseRate;
        return;
    }
    if (step == 1) {
        u32 time3 = mTimer.mTime;
        if (time3 >= mTimer.mDuration) {
            mIsDead = true;
        } else {
            mTimer.mTime = (s32)time3 + 1;
            u32 duration2 = mTimer.mDuration;
            if ((s32)duration2 != 0) {
                u32 time4 = mTimer.mTime;
                if ((s32)time4 != 0) riseRate = duration2 <= time4 ? scale : (f32)(u32)time4 * mTimer.mRate;
            }
            f32 velocityX = mVelocity.x;
            f32 velocityZ = mVelocity.z;
            f32 velocityY = mVelocity.y + riseRate * 0.025f;
            mVelocity.y = velocityY;
            velocityDirection.x = velocityX;
            velocityDirection.y = velocityY;
            velocityDirection.z = velocityZ;
            velocityDirection.normalize();
        }
        f32 height = mPosition.y - mStartPosition.y;
        if (height > 0.5f) {
            f32 baseScale = *mProfile->mBaseScale;
            if (!(height <= 0.5f)) scale = height >= 10.0f ? 1.25f : 0.25f * (height - 0.5f) / 9.5f + scale;
            mScale.x = scale * baseScale;
            mScale.y = scale * baseScale;
            mScale.z = scale * baseScale;
        }
    }
}

void ObjMediumGanonFireObj::exitAppear(s32 next)
{

}

void ObjMediumGanonFireObj::exitAttack(s32 next)
{

}

void ObjMediumGanonFireObj::enterAppear()
{
    f32 x;
    mTimer.mDuration = 0x19;
    mTimer.mRate = 0.04f;
    mTimer.mTime = 0;
    mScale.x = 0.01f;
    mScale.y = 0.01f;
    mScale.z = 0.01f;
    mSpeed = 0.15f;
    makeVector(&mVelocity, mAngle, 0.15f);
    mVelocity.y = 0.0f;
    mStep = 0;
}

void ObjMediumGanonFireObj::enterAttack()
{
    mTimer.mDuration = 0x5A;
    mTimer.mRate = 0.011111111f;
    mTimer.mTime = 0;
    mSpeed = 0.1f;
    makeVector(&mVelocity, mAngle, 0.1f);
    mVelocity.y = 0.0f;
    mStep = 0;
}
