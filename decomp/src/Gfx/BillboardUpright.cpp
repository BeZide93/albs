#include "Gfx/BillboardUpright.hpp"

#include "Library/MathFrustumRotation.hpp"
#include "Math/NormalizeVector.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The bone's up direction in the world, seen on the screen; the picture stays parallel to the screen.
void makeWorldBillboard(sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world)
{
    f32 sine;
    f32 cosine;
    f32 upX = world->m[0][1];
    f32 upY = world->m[1][1];
    f32 upZ = world->m[2][1];
    f32 viewUpX = view->m[0][0] * upX + view->m[0][1] * upY + view->m[0][2] * upZ;
    f32 x2 = view->m[1][0] * upX + view->m[1][1] * upY + view->m[1][2] * upZ;
    f32 lengthSquared = viewUpX * viewUpX + x2 * x2;
    if (lengthSquared == 0.0f) {
        sine = 0.0f;
        cosine = 1.0f;
    } else {
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
        sine = viewUpX * inverseLength;
        cosine = x2 * inverseLength;
    }
    out->m[0][0] = cosine;
    out->m[1][1] = cosine;
    out->m[0][1] = sine;
    out->m[2][2] = 1.0f;
    out->m[0][2] = 0.0f;
    out->m[1][2] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[1][0] = -sine;
}

// Turns only around the bone's Y axis.
void makeYAxialBillboard(sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world)
{
    s32 b3c[11];
    f32 upX = world->m[0][1];
    f32 upY = world->m[1][1];
    f32 upZ = world->m[2][1];
    f32 viewUpX = view->m[0][0] * upX + view->m[0][1] * upY + view->m[0][2] * upZ;
    f32 viewUpY = view->m[1][0] * upX + view->m[1][1] * upY + view->m[1][2] * upZ;
    f32 m4 = view->m[2][0];
    f32 m5 = view->m[2][1];
    f32 m6 = view->m[2][2];
    field<f32>(b3c, 0xC) = viewUpX;
    field<f32>(b3c, 0x10) = viewUpY;
    field<f32>(b3c, 0x14) = m4 * upX + m5 * upY + m6 * upZ;
    field<f32>(b3c, 0x18) = viewUpY;
    field<f32>(b3c, 0x1C) = -viewUpX;
    field<f32>(b3c, 0x20) = 0.0f;
    if (!normalizeVector((sead::Vector3f*)((s32)b3c + 0xC), (sead::Vector3f*)((s32)b3c + 0xC))) {
        field<f32>(b3c, 0xC) = 0.0f;
        field<f32>(b3c, 0x10) = 1.0f;
        field<f32>(b3c, 0x14) = 0.0f;
        field<f32>(b3c, 0x18) = 1.0f;
        field<f32>(b3c, 0x1C) = 0.0f;
        field<f32>(b3c, 0x20) = 0.0f;
    }
    f32 x7 = field<f32>(b3c, 0x18);
    f32 x8 = field<f32>(b3c, 0x1C);
    f32 lengthSquared = x7 * x7 + x8 * x8;
    if (lengthSquared == 0.0f) {
        field<f32>(b3c, 0x18) = 1.0f;
        field<f32>(b3c, 0x1C) = 0.0f;
        field<f32>(b3c, 0x20) = 0.0f;
        f32 x10 = field<f32>(b3c, 0x14);
        field<f32>(b3c, 0x0) = 0.0f;
        field<f32>(b3c, 0x4) = -x10;
        field<f32>(b3c, 0x8) = 0.0f;
    } else {
        field<f32>(b3c, 0x20) = 0.0f;
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
        field<f32>(b3c, 0x18) = x7 * inverseLength;
        field<f32>(b3c, 0x1C) = x8 * inverseLength;
        nn::math::VEC3Cross((sead::Vector3f*)b3c, (sead::Vector3f*)((s32)b3c + 0x18), (sead::Vector3f*)((s32)b3c + 0xC));
    }
    f32 x16 = field<f32>(b3c, 0x0);
    f32 x17 = field<f32>(b3c, 0x4);
    f32 x18 = field<f32>(b3c, 0x8);
    f32 x19 = field<f32>(b3c, 0xC);
    f32 x20 = field<f32>(b3c, 0x10);
    f32 x21 = field<f32>(b3c, 0x14);
    f32 x22 = field<f32>(b3c, 0x1C);
    f32 x23 = field<f32>(b3c, 0x20);
    out->m[0][0] = field<f32>(b3c, 0x18);
    out->m[0][1] = x19;
    out->m[0][2] = x16;
    out->m[1][0] = x22;
    out->m[1][1] = x20;
    out->m[1][2] = x17;
    out->m[2][0] = x23;
    out->m[2][1] = x21;
    out->m[2][2] = x18;
}

bool normalizeVector(sead::Vector3f* out, sead::Vector3f* v)
{
    s32 isNormalized;
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 lengthSquared = x * x + y * y + z * z;
    if (lengthSquared == 0.0f) {
        isNormalized = 0;
    } else {
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
        out->x = x * inverseLength;
        out->y = y * inverseLength;
        out->z = z * inverseLength;
        isNormalized = 1;
    }
    return isNormalized;
}
