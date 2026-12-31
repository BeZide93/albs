#include "Gfx/WorldRenderer.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 WorldRenderer::getTiltAngle(sead::Vector3f* front, f32 backRate, f32 frontRate)
{
    s32 i;
    if (mTiltAngle == 0) {
        i = 0;
    } else {
        f32 tiltRate2 = getTiltRate(front, backRate, frontRate);
        f32 x = (f32)mTiltAngle * tiltRate2;
        i = toInt(x);
        if ((f32)i != x && !(0.0f <= x)) i--;
    }
    return i;
}

// Something that faces away from the camera leans by frontRate less.
f32 WorldRenderer::getTiltRate(sead::Vector3f* front, f32 backRate, f32 frontRate)
{
    f32 rate;
    if (mTiltAngle == 0) {
        rate = 1.0f;
    } else {
        f32 x2 = mTiltFront.x * front->x + mTiltFront.y * front->y + mTiltFront.z * front->z;
        if (x2 < 0.0f) x2 = 0.0f;
        rate = (backRate * frontRate - backRate) * (x2 - 0.0f) / 1.0f + backRate;
    }
    return rate;
}
