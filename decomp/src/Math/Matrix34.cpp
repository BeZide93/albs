#include "Math/Matrix34.hpp"

#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void scaleMatrix(sead::Matrix34f* matrix, f32 x, f32 y, f32 z)
{
    f32 x2 = matrix->m[1][0] * x;
    f32 x3 = matrix->m[0][1] * y;
    f32 x4 = matrix->m[1][1] * y;
    f32 x5 = matrix->m[0][2] * z;
    f32 x6 = matrix->m[1][2] * z;
    f32 x7 = matrix->m[2][2] * z;
    f32 x8 = matrix->m[2][0] * x;
    f32 x9 = matrix->m[2][1] * y;
    matrix->m[0][0] *= x;
    matrix->m[1][0] = x2;
    matrix->m[0][1] = x3;
    matrix->m[1][1] = x4;
    matrix->m[0][2] = x5;
    matrix->m[1][2] = x6;
    matrix->m[2][0] = x8;
    matrix->m[2][1] = x9;
    matrix->m[2][2] = x7;
}

void makeRotationZXY(sead::Matrix34f* out, s32 angleX, s32 angleY, s32 angleZ)
{
    f32 sinCosTable[9];
    sinCos(&sinCosTable[6], (f32*)sinCosTable, angleX);
    sinCos(&sinCosTable[7], &sinCosTable[1], angleY);
    sinCos(&sinCosTable[8], &sinCosTable[2], angleZ);
    f32 sinZ = sinCosTable[8];
    f32 sinY = sinCosTable[7];
    f32 cosX = sinCosTable[0];
    f32 sinX = sinCosTable[6];
    f32 cosY = sinCosTable[1];
    f32 cosZ = sinCosTable[2];
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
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

void makeMatrixZXY(sead::Matrix34f* out, s32* angles, sead::Vector3f* position)
{
    f32 sinCosTable[10];
    f32 x;
    sinCos(&sinCosTable[6], (f32*)sinCosTable, *angles);
    sinCos(&sinCosTable[7], &sinCosTable[1], angles[1]);
    sinCos(&sinCosTable[8], &sinCosTable[2], angles[2]);
    f32 cosY = sinCosTable[1];
    f32 cosZ = sinCosTable[2];
    f32 sinY = sinCosTable[7];
    f32 sinZ = sinCosTable[8];
    f32 cosX = sinCosTable[0];
    f32 sinX = sinCosTable[6];
    out->m[0][0] = cosY * cosZ + sinX * (sinY * sinZ);
    out->m[1][0] = cosX * sinZ;
    out->m[2][0] = sinX * (cosY * sinZ) - sinY * cosZ;
    out->m[0][1] = sinX * (sinY * cosZ) - cosY * sinZ;
    out->m[1][1] = cosX * cosZ;
    out->m[2][1] = sinY * sinZ + sinX * (cosY * cosZ);
    out->m[0][2] = cosX * sinY;
    out->m[1][2] = -sinX;
    out->m[2][2] = cosX * cosY;
    out->m[0][3] = position->x;
    out->m[1][3] = position->y;
    out->m[2][3] = position->z;
}

void scaleMatrix(sead::Matrix34f* matrix, f32 scale)
{
    f32 x = matrix->m[0][0] * scale;
    f32 x2 = matrix->m[0][1] * scale;
    f32 x3 = matrix->m[0][2] * scale;
    f32 x4 = matrix->m[0][3] * scale;
    f32 x5 = matrix->m[1][0] * scale;
    f32 x6 = matrix->m[1][1] * scale;
    f32 x7 = matrix->m[1][2] * scale;
    f32 x8 = matrix->m[1][3] * scale;
    f32 x9 = matrix->m[2][0] * scale;
    f32 x10 = matrix->m[2][1] * scale;
    f32 x11 = matrix->m[2][2] * scale;
    matrix->m[2][3] *= scale;
    matrix->m[0][0] = x;
    matrix->m[0][1] = x2;
    matrix->m[0][2] = x3;
    matrix->m[0][3] = x4;
    matrix->m[1][0] = x5;
    matrix->m[1][1] = x6;
    matrix->m[1][2] = x7;
    matrix->m[1][3] = x8;
    matrix->m[2][0] = x9;
    matrix->m[2][1] = x10;
    matrix->m[2][2] = x11;
}

void makeRotation(sead::Matrix34f* out, sead::Quatf* quat)
{
    f32 y = quat->y;
    f32 x = quat->x;
    f32 z = quat->z;
    f32 w = quat->w;
    f32 xy2 = x * y * 2.0f;
    f32 xz2 = x * z * 2.0f;
    f32 oneMinusXX2 = 1.0f - 2.0f * (x * x);
    f32 yz2 = y * z * 2.0f;
    out->m[0][0] = 1.0f - 2.0f * (y * y) - 2.0f * (z * z);
    out->m[0][1] = xy2 - 2.0f * (w * z);
    out->m[0][2] = xz2 + 2.0f * (w * y);
    out->m[0][3] = 0.0f;
    out->m[1][0] = xy2 + 2.0f * (w * z);
    out->m[1][1] = oneMinusXX2 - 2.0f * (z * z);
    out->m[1][2] = yz2 - 2.0f * (w * x);
    out->m[1][3] = 0.0f;
    out->m[2][0] = xz2 - 2.0f * (w * y);
    out->m[2][1] = yz2 + 2.0f * (w * x);
    out->m[2][2] = oneMinusXX2 - 2.0f * (y * y);
    out->m[2][3] = 0.0f;
}

void makeQuat(sead::Quatf* out, sead::Matrix34f* matrix)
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

void makeSrtMatrix(sead::Matrix34f* out, sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* translation)
{
    f32 y;
    f32 z;
    f32 x;
    f32 sinX = sinF(rotation->x);
    f32 sinY = sinF(rotation->y);
    f32 x12 = sinF(rotation->z);
    f32 cosX = cosF(rotation->x);
    f32 cosY = cosF(rotation->y);
    f32 cosZ = cosF(rotation->z);
    f32 scaleX = scale->x;
    y = scale->y;
    z = scale->z;
    out->m[0][0] = cosY * cosZ * scaleX;
    out->m[1][0] = cosY * x12 * scaleX;
    out->m[2][0] = -(scaleX * sinY);
    out->m[1][1] = y * (cosX * cosZ + sinX * sinY * x12);
    out->m[2][1] = sinX * cosY * y;
    out->m[1][2] = (sinY * (cosX * x12) - sinX * cosZ) * z;
    out->m[2][2] = cosX * cosY * z;
    out->m[0][1] = y * (sinX * sinY * cosZ - cosX * x12);
    out->m[0][2] = (sinX * x12 + cosX * cosZ * sinY) * z;
    out->m[0][3] = translation->x;
    out->m[1][3] = translation->y;
    out->m[2][3] = translation->z;
}

sead::Matrix34f* makeRotation(sead::Matrix34f* out, s32 angleX, s32 angleY, s32 angleZ)
{
    f32 sinCosTable[9];
    sinCos(&sinCosTable[6], (f32*)sinCosTable, angleX);
    sinCos(&sinCosTable[7], &sinCosTable[1], angleY);
    sinCos(&sinCosTable[8], &sinCosTable[2], angleZ);
    f32 sinCosTable2 = sinCosTable[0];
    f32 sinCosTable3 = sinCosTable[8];
    f32 sinX = sinCosTable[6];
    f32 cosZ = sinCosTable[2];
    f32 sinY = sinCosTable[7];
    f32 cosY = sinCosTable[1];
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[2][0] = -sinY;
    out->m[0][0] = cosY * cosZ;
    out->m[1][0] = cosY * sinCosTable3;
    out->m[2][1] = sinX * cosY;
    out->m[2][2] = sinCosTable2 * cosY;
    out->m[0][1] = sinX * sinY * cosZ - sinCosTable2 * sinCosTable3;
    out->m[1][1] = sinCosTable2 * cosZ + sinX * sinY * sinCosTable3;
    out->m[0][2] = sinX * sinCosTable3 + sinCosTable2 * cosZ * sinY;
    out->m[1][2] = sinY * (sinCosTable2 * sinCosTable3) - sinX * cosZ;
    return (sead::Matrix34f*)&sinCosTable[8];
}
