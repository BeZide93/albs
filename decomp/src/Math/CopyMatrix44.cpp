#include "Math/CopyMatrix44.hpp"

#include "Gfx/Matrix44f.hpp"
#include "Types.hpp"

void nn::math::MTX44Copy(sead::Matrix44f* out, sead::Matrix44f* in)
{
    if (in == out) return;
    f32 m = in->m[0][1];
    f32 m8 = in->m[0][2];
    f32 m9 = in->m[0][3];
    f32 m10 = in->m[1][0];
    f32 m11 = in->m[1][1];
    f32 m12 = in->m[1][2];
    f32 m13 = in->m[1][3];
    f32 m14 = in->m[2][0];
    f32 m15 = in->m[2][1];
    f32 m2 = in->m[2][2];
    f32 m3 = in->m[2][3];
    f32 m4 = in->m[3][0];
    f32 m5 = in->m[3][1];
    f32 m6 = in->m[3][2];
    f32 m7 = in->m[3][3];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m8;
    out->m[0][3] = m9;
    out->m[1][0] = m10;
    out->m[1][1] = m11;
    out->m[1][2] = m12;
    out->m[1][3] = m13;
    out->m[2][0] = m14;
    out->m[2][1] = m15;
    out->m[2][2] = m2;
    out->m[2][3] = m3;
    out->m[3][0] = m4;
    out->m[3][1] = m5;
    out->m[3][2] = m6;
    out->m[3][3] = m7;
}
