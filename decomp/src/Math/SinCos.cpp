#include "Math/SinCos.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// Sine and cosine of an angle, from a table of 256 steps with what is between them; a full turn is 1 << 32.
void sinCos(f32* sin, f32* cos, s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 0x18) * 4];
    f32 rest = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
    f32 x2 = entry[2] + entry[3] * rest;
    *sin = *entry + entry[1] * rest;
    *cos = x2;
}

// The tangent of an angle; a full turn is 1 << 32.
f32 tanOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 0x18) * 4];
    f32 rest = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
    return (*entry + entry[1] * rest) / (entry[2] + entry[3] * rest);
}

void copyMatrix(sead::Matrix33f* out, sead::Matrix33f* in)
{
    f32 m = in->m[0][1];
    f32 m2 = in->m[0][2];
    f32 m3 = in->m[1][0];
    f32 m4 = in->m[1][1];
    f32 m5 = in->m[1][2];
    f32 m6 = in->m[2][0];
    f32 m7 = in->m[2][1];
    f32 m8 = in->m[2][2];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m2;
    out->m[1][0] = m3;
    out->m[1][1] = m4;
    out->m[1][2] = m5;
    out->m[2][0] = m6;
    out->m[2][1] = m7;
    out->m[2][2] = m8;
}

// Leaves the last column, the position, away.
void copyRotation(sead::Matrix33f* out, sead::Matrix34f* in)
{
    f32 m = in->m[0][1];
    f32 m3 = in->m[0][2];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m6 = in->m[1][2];
    f32 m7 = in->m[2][0];
    f32 m8 = in->m[2][1];
    f32 m2 = in->m[2][2];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m3;
    out->m[1][0] = m4;
    out->m[1][1] = m5;
    out->m[1][2] = m6;
    out->m[2][0] = m7;
    out->m[2][1] = m8;
    out->m[2][2] = m2;
}
