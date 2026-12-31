#include "Library/MathFrustumRotation.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Library/Math/SinCosSample.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void nn::math::MTX44Frustum(sead::Matrix44f* out, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far)
{
    out->m[3][2] = -1.0f;
    f32 doubleNear = near * 2.0f;
    out->m[0][1] = 0.0f;
    out->m[0][3] = 0.0f;
    f32 inverseWidth = 1.0f / (right - left);
    out->m[1][0] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][3] = 0.0f;
    f32 inverseHeight = 1.0f / (top - bottom);
    f32 inverseDepth = 1.0f / (far - near);
    out->m[0][0] = doubleNear * inverseWidth;
    out->m[0][2] = (right + left) * inverseWidth;
    out->m[1][1] = doubleNear * inverseHeight;
    out->m[1][2] = (top + bottom) * inverseHeight;
    out->m[2][2] = far * inverseDepth;
    out->m[2][3] = far * near * inverseDepth;
}

void nn::math::RotationXYZToMatrix(sead::Matrix34f* out, bool clearsTranslation, f32 angleX, f32 angleY, f32 angleZ)
{
    f32 x = __builtin_fabsf(angleX);
    s32 v = angleX < 0.0f ? 1 : 0;
    f32 x2 = __builtin_fabsf(angleY);
    s32 v2 = angleY < 0.0f ? 1 : 0;
    f32 x3 = __builtin_fabsf(angleZ);
    s32 v3 = angleZ < 0.0f ? 1 : 0;
    while (x >= 65536.0f) {
        x -= 65536.0f;
    }
    while (x2 >= 65536.0f) {
        x2 -= 65536.0f;
    }
    while (x3 >= 65536.0f) {
        x3 -= 65536.0f;
    }
    nn::math::SinCosSample* sinCosSample = &sMathSinCosTable[(u8)(u16)toUInt(x)];
    nn::math::SinCosSample* sinCosSample2 = &sMathSinCosTable[(u8)(u16)toUInt(x2)];
    f32 x4 = x - (f32)(u32)(u16)toUInt(x);
    nn::math::SinCosSample* sinCosSample3 = &sMathSinCosTable[(u8)(u16)toUInt(x3)];
    f32 x5 = x2 - (f32)(u32)(u16)toUInt(x2);
    f32 x6 = x3 - (f32)(u32)(u16)toUInt(x3);
    f32 x7 = sinCosSample->mSin + x4 * sinCosSample->mSinStep;
    f32 x8 = sinCosSample3->mSin + x6 * sinCosSample3->mSinStep;
    f32 x9 = sinCosSample->mCos + x4 * sinCosSample->mCosStep;
    f32 x10 = sinCosSample2->mSin + x5 * sinCosSample2->mSinStep;
    f32 x11 = sinCosSample3->mCos + x6 * sinCosSample3->mCosStep;
    f32 x12 = sinCosSample2->mCos + x5 * sinCosSample2->mCosStep;
    if (v != 0) x7 = -x7;
    if (v2 != 0) x10 = -x10;
    if (v3 != 0) x8 = -x8;
    out->m[2][0] = -x10;
    out->m[0][0] = x11 * x12;
    out->m[1][0] = x8 * x12;
    out->m[0][1] = x7 * x11 * x10 - x9 * x8;
    out->m[1][2] = x9 * x8 * x10 - x7 * x11;
    out->m[0][2] = x7 * x8 + x9 * x11 * x10;
    out->m[1][1] = x9 * x11 + x7 * x8 * x10;
    out->m[2][1] = x7 * x12;
    out->m[2][2] = x9 * x12;
    if (clearsTranslation) {
        out->m[0][3] = 0.0f;
        out->m[1][3] = 0.0f;
        out->m[2][3] = 0.0f;
    }
}

sead::Matrix34f* nn::math::MTX34Identity()
{
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    return &sIdentityMtx34;
}

f32 nn::math::SinIdx(s32 angle)
{
    nn::math::SinCosSample* sinCosSample = &sMathSinCosTable[((u32)angle >> 8)];
    return sinCosSample->mSin + sinCosSample->mSinStep * ((f32)(u32)(u8)angle * 0.00390625f);
}

// Counts the bits that are set.
s32 nn::math::CountPopulation(s32 bits)
{
    s32 pairs = bits - (0x55555555 & (u32)bits >> 1);
    s32 nibbles = (0x33333333 & (u32)pairs >> 2) + (pairs & 0x33333333);
    s32 bytes = nibbles + ((u32)nibbles >> 4) & 0xF0F0F0F;
    s32 halves = bytes + ((u32)bytes >> 8);
    return halves + ((u32)halves >> 16) & 0x3F;
}

f32 nn::math::CosFIdx(f32 angle)
{
    f32 positiveAngle = __builtin_fabsf(angle);
    while (positiveAngle >= 65536.0f) {
        positiveAngle -= 65536.0f;
    }
    nn::math::SinCosSample* sinCosSample = &sMathSinCosTable[(u8)(u16)toUInt(positiveAngle)];
    return sinCosSample->mCos + (positiveAngle - (f32)(u32)(u16)toUInt(positiveAngle)) * sinCosSample->mCosStep;
}

void nn::math::VEC3Cross(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b)
{
    f32 x = b->x;
    f32 y = b->y;
    f32 x2 = a->x;
    f32 z = b->z;
    f32 y2 = a->y;
    f32 z2 = a->z;
    out->x = y2 * z - z2 * y;
    out->y = z2 * x - x2 * z;
    out->z = x2 * y - y2 * x;
}
