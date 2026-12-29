#include "Actor/Object/ThrowGuideStart.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ThrowGuide.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void ThrowGuide::start(sead::Vector3f* origin, s32 angle, u32 frames, f32 startRate, f32 endRate)
{
    sead::Vector3f side;
    f32 x;
    f32 y;
    f32 z;
    mOrigin = *origin;
    mAngle = angle;
    f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
    f32 sinBase = *sinCos;
    f32 sinSlope = sinCos[1];
    side.x = sinCos[2] + sinCos[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f);
    side.y = 0.0f;
    side.z = -(sinBase + sinSlope * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f));
    side.normalize();
    mSide.x = side.x;
    y = side.y;
    mSide.y = y;
    z = side.z;
    mSide.z = z;
    f32 distance = mSide.x * origin->x + y * origin->y + z * origin->z;
    mSideDistance = distance;
    sead::Vector3f* position = mPosition;
    mPositionOnLine.setMulAdd(-(mSide.x * position->x + mSide.y * position->y + mSide.z * position->z - distance), mSide, *position);
    sead::Vector3f* velocity = mVelocity;
    if (velocity) {
        f32 velocityX = velocity->x;
        f32 velocityZ = velocity->z;
        f32 speed = __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ);
        velocity->setMul(*velocity, startRate);
        mStartSpeed = speed * startRate;
        mEndSpeed = speed * endRate;
    }
    mTimer.mDuration = frames;
    if ((s32)frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    mMode = 0;
    mState = 1;
}

ThrowGuide::ThrowGuide(sead::Vector3f* position, sead::Vector3f* velocity)
{
    mPosition = position;
    mVelocity = velocity;
    mOrigin.x = 0.0f;
    mOrigin.y = 0.0f;
    mOrigin.z = 0.0f;
    mSide = *&sead::Vector3f::ex;
    mSideDistance = 0.0f;
    mPositionOnLine.x = 0.0f;
    mPositionOnLine.y = 0.0f;
    mPositionOnLine.z = 0.0f;
    mAngle = 0;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mStartSpeed = 0.0f;
    mEndSpeed = 0.0f;
    mState = 0;
    mMode = 0;
}
