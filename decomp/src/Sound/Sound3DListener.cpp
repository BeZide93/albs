#include "Sound/Sound3DListener.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

void nw::snd::Sound3DListener::setMatrix(sead::Matrix34f* matrix)
{
    f32 m;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    f32 x2 = -(matrix->m[2][0] * matrix->m[2][3] + (matrix->m[0][0] * matrix->m[0][3] + matrix->m[1][0] * matrix->m[1][3]));
    mPosition.x = x2;
    mPosition.y = -(matrix->m[2][1] * matrix->m[2][3] + (matrix->m[0][1] * matrix->m[0][3] + matrix->m[1][1] * matrix->m[1][3]));
    mPosition.z = -(matrix->m[2][2] * matrix->m[2][3] + (matrix->m[0][2] * matrix->m[0][3] + matrix->m[1][2] * matrix->m[1][3]));
    if (mIsReset) {
        f32 m12 = matrix->m[0][1];
        f32 m13 = matrix->m[0][2];
        f32 m14 = matrix->m[0][3];
        f32 m15 = matrix->m[1][0];
        f32 m16 = matrix->m[1][1];
        f32 m17 = matrix->m[1][2];
        f32 m18 = matrix->m[1][3];
        mMatrix.m[0][0] = matrix->m[0][0];
        mMatrix.m[0][1] = m12;
        mMatrix.m[0][2] = m13;
        mMatrix.m[0][3] = m14;
        mMatrix.m[1][0] = m15;
        mMatrix.m[1][1] = m16;
        mMatrix.m[1][2] = m17;
        mMatrix.m[1][3] = m18;
        f32 m19 = matrix->m[2][1];
        f32 m20 = matrix->m[2][2];
        f32 m21 = matrix->m[2][3];
        mMatrix.m[2][0] = matrix->m[2][0];
        mMatrix.m[2][1] = m19;
        mMatrix.m[2][2] = m20;
        mMatrix.m[2][3] = m21;
        mIsReset = false;
        return;
    }
    f32 m3 = matrix->m[0][1];
    f32 m4 = matrix->m[0][2];
    f32 m5 = matrix->m[0][3];
    f32 m6 = matrix->m[1][0];
    f32 m7 = matrix->m[1][1];
    m = matrix->m[1][2];
    f32 m2 = matrix->m[1][3];
    mMatrix.m[0][0] = matrix->m[0][0];
    mMatrix.m[0][1] = m3;
    mMatrix.m[0][2] = m4;
    mMatrix.m[0][3] = m5;
    mMatrix.m[1][0] = m6;
    mMatrix.m[1][1] = m7;
    mMatrix.m[1][2] = m;
    mMatrix.m[1][3] = m2;
    f32 m8 = matrix->m[2][0];
    f32 m9 = matrix->m[2][1];
    f32 m10 = matrix->m[2][2];
    f32 m11 = matrix->m[2][3];
    mVelocity.x = x2 - x;
    mMatrix.m[2][0] = m8;
    mMatrix.m[2][1] = m9;
    mMatrix.m[2][2] = m10;
    mMatrix.m[2][3] = m11;
    mVelocity.y = mPosition.y - y;
    mVelocity.z = mPosition.z - z;
}
