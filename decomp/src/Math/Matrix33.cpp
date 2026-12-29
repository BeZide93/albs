#include "Math/Matrix33.hpp"

#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

void makeRotationZXY(sead::Matrix33f* out, s32 angleX, s32 angleY, s32 angleZ)
{
    f32 sinCosTable[9];
    sinCos(&sinCosTable[6], (f32*)sinCosTable, angleX);
    sinCos(&sinCosTable[7], &sinCosTable[1], angleY);
    sinCos(&sinCosTable[8], &sinCosTable[2], angleZ);
    f32 cosY = sinCosTable[1];
    f32 cosZ = sinCosTable[2];
    f32 sinY = sinCosTable[7];
    f32 sinZ = sinCosTable[8];
    f32 cosX = sinCosTable[0];
    f32 sinX = sinCosTable[6];
    out->m[1][0] = cosX * sinZ;
    out->m[1][1] = cosX * cosZ;
    out->m[0][2] = cosX * sinY;
    out->m[1][2] = -sinX;
    out->m[2][2] = cosX * cosY;
    out->m[0][0] = cosY * cosZ + sinX * (sinY * sinZ);
    out->m[2][0] = sinX * (cosY * sinZ) - sinY * cosZ;
    out->m[0][1] = sinX * (sinY * cosZ) - cosY * sinZ;
    out->m[2][1] = sinY * sinZ + sinX * (cosY * cosZ);
}

void makeMatrix(sead::Matrix33f* out, sead::Quatf* quat)
{
    f32 x = quat->x;
    f32 y = quat->y;
    f32 z = quat->z;
    f32 w = quat->w;
    f32 oneMinusXX2 = 1.0f - 2.0f * (x * x);
    f32 x3 = x * y * 2.0f;
    f32 xz2 = x * z * 2.0f;
    f32 yz2 = y * z * 2.0f;
    out->m[0][0] = 1.0f - 2.0f * (y * y) - 2.0f * (z * z);
    out->m[0][1] = x3 - 2.0f * (w * z);
    out->m[0][2] = xz2 + 2.0f * (w * y);
    out->m[1][0] = x3 + 2.0f * (w * z);
    out->m[1][1] = oneMinusXX2 - 2.0f * (z * z);
    out->m[1][2] = yz2 - 2.0f * (w * x);
    out->m[2][2] = oneMinusXX2 - 2.0f * (y * y);
    out->m[2][0] = xz2 - 2.0f * (w * y);
    out->m[2][1] = yz2 + 2.0f * (w * x);
}

void makeQuat(sead::Quatf* out, sead::Matrix33f* matrix)
{
    f32 newW;
    f32 newX;
    f32 newY;
    f32 newZ;
    f32 m = matrix->m[0][0];
    f32 m2 = matrix->m[1][1];
    f32 m3 = matrix->m[2][2];
    f32 m4 = matrix->m[2][1];
    f32 m5 = matrix->m[1][2];
    f32 m6 = matrix->m[0][2];
    f32 m7 = matrix->m[2][0];
    f32 m8 = matrix->m[1][0];
    f32 m9 = matrix->m[0][1];
    f32 trace = m + m2 + m3;
    if (!(trace > 0.0f)) {
        if (!(m2 > m)) {
            if (!(m3 > m)) {
                f32 x2 = __builtin_sqrtf(m - (m2 + m3) + 1.0f);
                newX = x2 * 0.5f;
                if (x2 != 0.0f) x2 = 0.5f / x2;
                newW = (m4 - m5) * x2;
                newY = (m9 + m8) * x2;
                newZ = (m6 + m7) * x2;
                goto L56;
            }
        } else if (!(m3 > m2)) {
            f32 x8 = __builtin_sqrtf(m2 - (m3 + m) + 1.0f);
            newY = x8 * 0.5f;
            if (x8 != 0.0f) x8 = 0.5f / x8;
            newZ = (m5 + m4) * x8;
            newW = (m6 - m7) * x8;
            newX = (m8 + m9) * x8;
            goto L56;
        }
        f32 x7 = __builtin_sqrtf(m3 - (m + m2) + 1.0f);
        newZ = x7 * 0.5f;
        if (x7 != 0.0f) x7 = 0.5f / x7;
        newW = (m8 - m9) * x7;
        newX = (m7 + m6) * x7;
        newY = (m4 + m5) * x7;
    } else {
        f32 x9 = __builtin_sqrtf(trace + 1.0f);
        f32 x10 = 0.5f / x9;
        newW = x9 * 0.5f;
        newX = (m4 - m5) * x10;
        newY = (m6 - m7) * x10;
        newZ = (m8 - m9) * x10;
    }
L56:;
    out->w = newW;
    out->x = newX;
    out->y = newY;
    out->z = newZ;
}

void makeRotationXYZ(sead::Matrix33f* out, s32 angleX, s32 angleY, s32 angleZ)
{
    f32 sinCosTable[9];
    sinCos(&sinCosTable[6], (f32*)sinCosTable, angleX);
    sinCos(&sinCosTable[7], &sinCosTable[1], angleY);
    sinCos(&sinCosTable[8], &sinCosTable[2], angleZ);
    f32 sinCosTable2 = sinCosTable[0];
    f32 sinZ = sinCosTable[8];
    f32 sinX = sinCosTable[6];
    f32 cosZ = sinCosTable[2];
    f32 sinY = sinCosTable[7];
    f32 cosY = sinCosTable[1];
    out->m[2][0] = -sinY;
    out->m[0][0] = cosY * cosZ;
    out->m[1][0] = cosY * sinZ;
    out->m[2][1] = sinX * cosY;
    out->m[2][2] = sinCosTable2 * cosY;
    out->m[0][1] = sinX * sinY * cosZ - sinCosTable2 * sinZ;
    out->m[1][1] = sinCosTable2 * cosZ + sinX * sinY * sinZ;
    out->m[0][2] = sinX * sinZ + sinCosTable2 * cosZ * sinY;
    out->m[1][2] = sinY * (sinCosTable2 * sinZ) - sinX * cosZ;
}
