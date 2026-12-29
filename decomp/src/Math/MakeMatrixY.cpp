#include "Math/MakeMatrixY.hpp"

#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void makeRotationY(sead::Matrix33f* out, s32 angleY)
{
    f32 sin;
    f32 cos;
    sinCos(&sin, &cos, angleY);
    out->m[1][1] = 1.0f;
    out->m[0][1] = 0.0f;
    out->m[2][1] = 0.0f;
    f32 cosBits = cos;
    out->m[1][0] = 0.0f;
    out->m[0][0] = cosBits;
    f32 sin2 = sin;
    out->m[1][2] = 0.0f;
    out->m[2][2] = cosBits;
    out->m[0][2] = sin2;
    out->m[2][0] = -sin2;
}

void makeMatrixY(sead::Matrix34f* matrix, s32 angleY, sead::Vector3f* position)
{
    f32 sin;
    s32 cos[2];
    f32 x;
    sinCos(&sin, (f32*)cos, angleY);
    matrix->m[0][3] = position->x;
    matrix->m[1][3] = position->y;
    matrix->m[2][3] = position->z;
    matrix->m[0][1] = 0.0f;
    matrix->m[1][1] = 1.0f;
    matrix->m[2][1] = 0.0f;
    f32 cosBits = field<f32>(cos, 0x0);
    matrix->m[0][0] = cosBits;
    matrix->m[1][0] = 0.0f;
    f32 sin2 = sin;
    matrix->m[2][0] = -sin2;
    matrix->m[0][2] = sin2;
    matrix->m[1][2] = 0.0f;
    matrix->m[2][2] = cosBits;
}
