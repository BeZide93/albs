#include "Math/InvertMatrix34.hpp"

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Returns false, and leaves out as it is, if the matrix has no inverse.
bool nn::math::MTX34Inverse(sead::Matrix34f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][0];
    f32 m2 = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m9 = in->m[2][2];
    f32 x = m * m5 * m9 - m7 * m5 * m3 + (m2 * m6 * m7 - m4 * m2 * m9) + (m3 * m4 * m8 - m * m8 * m6);
    if (bits(x) == (s32)(s32)0x80000000 || bits(x) == 0) return false;
    f32 x2 = 1.0f / x;
    f32 x3 = (m5 * m9 - m8 * m6) * x2;
    f32 x4 = -((m2 * m9 - m8 * m3) * x2);
    f32 x5 = (m2 * m6 - m5 * m3) * x2;
    f32 x6 = -((m4 * m9 - m7 * m6) * x2);
    f32 x7 = (m * m9 - m7 * m3) * x2;
    f32 x8 = -((m * m6 - m4 * m3) * x2);
    f32 x9 = (m4 * m8 - m7 * m5) * x2;
    f32 m10 = in->m[0][3];
    f32 x10 = -((m * m8 - m7 * m2) * x2);
    f32 x11 = (m * m5 - m4 * m2) * x2;
    f32 m11 = in->m[1][3];
    f32 m12 = in->m[2][3];
    out->m[0][0] = x3;
    out->m[0][1] = x4;
    out->m[0][2] = x5;
    out->m[0][3] = -(x3 * m10) - x4 * m11 - x5 * m12;
    out->m[1][0] = x6;
    out->m[1][1] = x7;
    out->m[1][2] = x8;
    out->m[1][3] = -(x6 * m10) - x7 * m11 - x8 * m12;
    out->m[2][0] = x9;
    out->m[2][1] = x10;
    out->m[2][2] = x11;
    out->m[2][3] = -(x9 * m10) - x10 * m11 - x11 * m12;
    return true;
}
