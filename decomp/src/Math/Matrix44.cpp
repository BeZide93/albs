#include "Gfx/Matrix44f.hpp"
#include "Types.hpp"

void sead::Matrix44f::transpose()
{
    f32 m6 = m[0][2];
    f32 m7 = m[0][3];
    f32 m8 = m[1][0];
    f32 m9 = m[1][2];
    f32 m10 = m[1][3];
    f32 m11 = m[2][0];
    f32 m12 = m[2][1];
    f32 m2 = m[2][3];
    f32 m3 = m[3][0];
    f32 m4 = m[3][1];
    f32 m5 = m[3][2];
    m[1][0] = m[0][1];
    m[2][0] = m6;
    m[3][0] = m7;
    m[0][1] = m8;
    m[2][1] = m9;
    m[3][1] = m10;
    m[0][2] = m11;
    m[1][2] = m12;
    m[3][2] = m2;
    m[0][3] = m3;
    m[1][3] = m4;
    m[2][3] = m5;
}

void sead::Matrix44f::setTranspose(sead::Matrix44f* matrix)
{
    f32 m2 = matrix->m[0][1];
    f32 m5 = matrix->m[0][2];
    f32 m6 = matrix->m[0][3];
    f32 m7 = matrix->m[1][0];
    f32 m8 = matrix->m[1][1];
    f32 m9 = matrix->m[1][2];
    f32 m10 = matrix->m[1][3];
    f32 m11 = matrix->m[2][0];
    f32 m12 = matrix->m[2][1];
    f32 m3 = matrix->m[2][2];
    f32 m4 = matrix->m[2][3];
    f32 m13 = matrix->m[3][0];
    f32 m14 = matrix->m[3][1];
    f32 m15 = matrix->m[3][2];
    f32 m16 = matrix->m[3][3];
    m[0][0] = matrix->m[0][0];
    m[1][0] = m2;
    m[2][0] = m5;
    m[3][0] = m6;
    m[0][1] = m7;
    m[1][1] = m8;
    m[2][1] = m9;
    m[3][1] = m10;
    m[0][2] = m11;
    m[1][2] = m12;
    m[2][2] = m3;
    m[3][2] = m4;
    m[0][3] = m13;
    m[1][3] = m14;
    m[2][3] = m15;
    m[3][3] = m16;
}

void sead::Matrix44f::makeZero()
{
    m[0][0] = 0.0f;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = 0.0f;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.0f;
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 0.0f;
}
