#include "Actor/Object/ThrowGuideUpdate.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ThrowGuide.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool ThrowGuide::update()
{
    f32 step;
    s32 result;
    f32 y;
    f32 z;
    s32 isDone = 0;
    f32 rate = 0.0f;
    f32 one = 1.0f;
    if (mMode == 1) {
        if (mState != 2) {
            result = 1;
            mState = 0;
            return result;
        }
        u32 time = mTimer.mTime;
        u32 duration = mTimer.mDuration;
        if (time < duration) {
            mTimer.mTime = (s32)time + 1;
        } else {
            mState = 0;
        }
        sead::Vector3f* velocity = mVelocity;
        if (time >= duration) isDone = 1;
        if (velocity) {
            u32 time2 = mTimer.mTime;
            if ((s32)duration == 0 || (s32)time2 == 0) {
                one = rate;
            } else if (duration > time2) {
                one = (f32)(u32)time2 * mTimer.mRate;
            }
            f32 startSpeed = mStartSpeed;
            f32 velocityX = velocity->x;
            f32 newSpeed = startSpeed + (mEndSpeed - startSpeed) * one;
            if (-0.001f <= velocityX && velocityX <= 0.001f) {
                y = velocity->y;
                if (y >= -0.001f && y <= 0.001f) {
                    z = velocity->z;
                    if (z >= -0.001f && z <= 0.001f) goto LA4;
                }
            }
            f32 y2 = velocity->y;
            velocity->y = rate;
            sead::Vector3f* velocity2 = mVelocity;
            f32 x5 = velocity2->x;
            f32 z2 = velocity2->z;
            f32 x6 = __builtin_sqrtf(x5 * x5 + rate * rate + z2 * z2);
            if (x6 > rate) {
                f32 scale = newSpeed / x6;
                f32 newY = velocity2->y * scale;
                f32 newZ = velocity2->z * scale;
                velocity2->x = x5 * scale;
                velocity2->y = newY;
                velocity2->z = newZ;
            }
            mVelocity->y = y2;
        }
    } else {
        sead::Vector3f* position = mPosition;
        f32 sideOffset = mSide.x * position->x + mSide.y * position->y + mSide.z * position->z - mSideDistance;
        mPositionOnLine.setMulAdd(-sideOffset, mSide, *position);
        u32 time3 = mTimer.mTime;
        u32 duration2 = mTimer.mDuration;
        u32 v3 = duration2;
        s32 v4 = 0;
        if ((s32)v3 != v4) {
            v3 = time3;
            v4 = 0;
        }
        if ((s32)v3 != v4) rate = duration2 <= time3 ? one : (f32)(u32)time3 * mTimer.mRate;
        if (time3 < duration2) mTimer.mTime = (s32)time3 + 1;
        if ((s32)(duration2 - time3) <= 0) {
            step = one;
            isDone = 1;
            mState = 0;
        } else {
            step = one / (f32)(s32)(duration2 - time3);
        }
        sead::Vector3f* position2 = mPosition;
        position2->setMulAdd(-(sideOffset * step), mSide, *position2);
        sead::Vector3f* velocity3 = mVelocity;
        if (velocity3) {
            s32 angle = mAngle;
            f32 startSpeed2 = mStartSpeed;
            f32 speed2 = startSpeed2 + (mEndSpeed - startSpeed2) * rate;
            f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
            velocity3->x = (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * speed2;
            s32 angle2 = mAngle;
            f32* sinCos2 = &sSinCosTable[((u32)angle2 >> 0x18) * 4];
            mVelocity->z = (sinCos2[2] + sinCos2[3] * ((f32)(u32)(angle2 & 0xFFFFFF) * 5.9604645e-8f)) * speed2;
        }
    }
LA4:;
    result = isDone;
    return result;
}
