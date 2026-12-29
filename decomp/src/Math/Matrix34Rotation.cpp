#include "Math/Matrix34Rotation.hpp"

#include "Actor/Object/ObjBowOfLight.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// Keeps the translation of matrix.
void multiplyRotation(sead::Matrix34f* out, sead::Matrix34f* matrix, sead::Matrix33f* rotation)
{
    f32 m = rotation->m[0][0];
    f32 m2 = matrix->m[0][0];
    f32 m3 = rotation->m[0][1];
    f32 m4 = matrix->m[1][0];
    f32 m5 = matrix->m[2][0];
    f32 m6 = rotation->m[0][2];
    f32 m7 = rotation->m[1][2];
    f32 m8 = matrix->m[1][1];
    f32 m9 = rotation->m[1][0];
    f32 m10 = matrix->m[2][1];
    f32 m11 = rotation->m[1][1];
    f32 m12 = matrix->m[0][1];
    f32 m13 = rotation->m[2][2];
    f32 m14 = matrix->m[1][2];
    f32 m15 = rotation->m[2][0];
    f32 m16 = rotation->m[2][1];
    f32 m17 = matrix->m[2][2];
    f32 m18 = matrix->m[0][2];
    f32 m19 = matrix->m[1][3];
    f32 m20 = matrix->m[2][3];
    out->m[0][3] = matrix->m[0][3];
    out->m[1][2] = m4 * m6 + m8 * m7 + m14 * m13;
    out->m[1][3] = m19;
    out->m[2][0] = m5 * m + m10 * m9 + m17 * m15;
    out->m[2][1] = m5 * m3 + m10 * m11 + m17 * m16;
    out->m[0][0] = m2 * m + m12 * m9 + m18 * m15;
    out->m[0][1] = m2 * m3 + m12 * m11 + m18 * m16;
    out->m[0][2] = m2 * m6 + m12 * m7 + m18 * m13;
    out->m[1][0] = m4 * m + m8 * m9 + m14 * m15;
    out->m[1][1] = m4 * m3 + m8 * m11 + m14 * m16;
    out->m[2][2] = m5 * m6 + m10 * m7 + m17 * m13;
    out->m[2][3] = m20;
}

void makeMatrixXYZ(sead::Matrix34f* out, s32* angles, sead::Vector3f* position)
{
    f32 sinCosTable[10];
    f32 x;
    sinCos(&sinCosTable[6], (f32*)sinCosTable, *angles);
    sinCos(&sinCosTable[7], &sinCosTable[1], angles[1]);
    sinCos(&sinCosTable[8], &sinCosTable[2], angles[2]);
    f32 sinCosTable2 = sinCosTable[0];
    f32 sinZ = sinCosTable[8];
    f32 sinX = sinCosTable[6];
    f32 cosZ = sinCosTable[2];
    f32 sinY = sinCosTable[7];
    f32 cosY = sinCosTable[1];
    out->m[0][0] = cosY * cosZ;
    out->m[1][0] = cosY * sinZ;
    out->m[2][0] = -sinY;
    out->m[0][1] = sinX * sinY * cosZ - sinCosTable2 * sinZ;
    out->m[1][1] = sinCosTable2 * cosZ + sinX * sinY * sinZ;
    out->m[2][1] = sinX * cosY;
    out->m[0][2] = sinX * sinZ + sinCosTable2 * cosZ * sinY;
    out->m[1][2] = sinY * (sinCosTable2 * sinZ) - sinX * cosZ;
    out->m[2][2] = sinCosTable2 * cosY;
    out->m[0][3] = position->x;
    out->m[1][3] = position->y;
    out->m[2][3] = position->z;
}
