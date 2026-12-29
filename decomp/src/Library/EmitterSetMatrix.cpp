#include "Actor/Npc/NpcHinox.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void nw::eft::EmitterSet::setMatrix(sead::Matrix34f* matrix)
{
    f32 m = matrix->m[0][1];
    f32 m2 = matrix->m[0][2];
    f32 m3 = matrix->m[0][3];
    f32 m4 = matrix->m[1][0];
    f32 m5 = matrix->m[1][1];
    f32 m6 = matrix->m[1][2];
    f32 m7 = matrix->m[1][3];
    mMatrixSRT.m[0][0] = matrix->m[0][0];
    mMatrixSRT.m[0][1] = m;
    mMatrixSRT.m[0][2] = m2;
    mMatrixSRT.m[0][3] = m3;
    mMatrixSRT.m[1][0] = m4;
    mMatrixSRT.m[1][1] = m5;
    mMatrixSRT.m[1][2] = m6;
    mMatrixSRT.m[1][3] = m7;
    f32 m8 = matrix->m[2][1];
    f32 m9 = matrix->m[2][2];
    f32 m10 = matrix->m[2][3];
    mMatrixSRT.m[2][0] = matrix->m[2][0];
    mMatrixSRT.m[2][1] = m8;
    mMatrixSRT.m[2][2] = m9;
    mMatrixSRT.m[2][3] = m10;
    f32 m11 = matrix->m[0][0];
    f32 m12 = matrix->m[1][0];
    f32 m13 = matrix->m[0][1];
    f32 m14 = matrix->m[1][1];
    f32 m15 = matrix->m[0][2];
    f32 m16 = matrix->m[1][2];
    f32 m17 = matrix->m[2][0];
    f32 m18 = matrix->m[2][1];
    f32 m19 = matrix->m[2][2];
    f32 scaleX = __builtin_sqrtf(m11 * m11 + m12 * m12 + m17 * m17);
    mMatrixScale.x = scaleX;
    f32 scaleY = __builtin_sqrtf(m13 * m13 + m14 * m14 + m18 * m18);
    mMatrixScale.y = scaleY;
    f32 scaleZ = __builtin_sqrtf(m15 * m15 + m16 * m16 + m19 * m19);
    mMatrixScale.z = scaleZ;
    if (!(scaleX > 0.0f)) {
        mMatrixRT.m[2][0] = 0.0f;
        mMatrixRT.m[1][0] = 0.0f;
        mMatrixRT.m[0][0] = 0.0f;
    } else {
        f32 inverseScaleX = 1.0f / scaleX;
        mMatrixRT.m[0][0] = matrix->m[0][0] * inverseScaleX;
        mMatrixRT.m[1][0] = matrix->m[1][0] * inverseScaleX;
        mMatrixRT.m[2][0] = matrix->m[2][0] * inverseScaleX;
    }
    if (!(scaleY > 0.0f)) {
        mMatrixRT.m[2][1] = 0.0f;
        mMatrixRT.m[1][1] = 0.0f;
        mMatrixRT.m[0][1] = 0.0f;
    } else {
        f32 inverseScaleY = 1.0f / scaleY;
        mMatrixRT.m[0][1] = matrix->m[0][1] * inverseScaleY;
        mMatrixRT.m[1][1] = matrix->m[1][1] * inverseScaleY;
        mMatrixRT.m[2][1] = matrix->m[2][1] * inverseScaleY;
    }
    if (!(scaleZ > 0.0f)) {
        mMatrixRT.m[2][2] = 0.0f;
        mMatrixRT.m[1][2] = 0.0f;
        mMatrixRT.m[0][2] = 0.0f;
    } else {
        f32 inverseScaleZ = 1.0f / scaleZ;
        mMatrixRT.m[0][2] = matrix->m[0][2] * inverseScaleZ;
        mMatrixRT.m[1][2] = matrix->m[1][2] * inverseScaleZ;
        mMatrixRT.m[2][2] = matrix->m[2][2] * inverseScaleZ;
    }
    mMatrixRT.m[0][3] = matrix->m[0][3];
    mMatrixRT.m[1][3] = matrix->m[1][3];
    mMatrixRT.m[2][3] = matrix->m[2][3];
    mParticleScale.x = mOwnParticleScale.x * scaleX;
    mParticleScale.y = mOwnParticleScale.y * scaleY;
}
