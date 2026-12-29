#include "Actor/Object/ObjMedusaRecover.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjMedusa.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ObjMedusa::executeRecover()
{
    f32 rate;
    u32 duration = mRecoverTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mRecoverTimer.mTime;
        if ((s32)time != 0) {
            rate = duration <= time ? 1.0f : (f32)(u32)time * mRecoverTimer.mRate;
            goto L14;
        }
    }
    rate = 0.0f;
L14:;
    if (rate >= 0.15f) {
        if (rate <= 0.7f) {
            mShakeRate = 1.0f;
        } else {
            s32 framesToEnd = toInt((1.0f - rate) * (f32)(u32)duration);
            if (framesToEnd <= 1) framesToEnd = 1;
            f32 shakeRate = mShakeRate;
            mShakeRate = shakeRate + (0.0f - shakeRate) * (1.0f / (f32)framesToEnd);
        }
    } else {
        s32 framesToFull = toInt((0.15f - rate) * (f32)(u32)duration);
        if (framesToFull <= 1) framesToFull = 1;
        f32 shakeRate2 = mShakeRate;
        mShakeRate = shakeRate2 + (1.0f - shakeRate2) * (1.0f / (f32)framesToFull);
    }
    s32 shakeAngle = mShakeAngle;
    f32* sinEntry = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
    f32 shake = (*sinEntry + sinEntry[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.048f * mShakeRate;
    mShakeOffset.z = shake;
    mShakeOffset.x = shake;
    mShakeAngle = shakeAngle + sObjMedusaShakeSpeed;
    u32 time2 = mRecoverTimer.mTime;
    if (time2 < mRecoverTimer.mDuration) {
        mRecoverTimer.mTime = (s32)time2 + 1;
    } else {
        resetModelFrozen(mModel);
        mShakeOffset.x = 0.0f;
        mShakeOffset.y = 0.0f;
        mShakeOffset.z = 0.0f;
        mStateMachine.change(cState_Wait);
    }
    updateModel();
}
