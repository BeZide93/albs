#include "Math/Matrix44RowSwap.hpp"

#include "Gfx/Matrix44f.hpp"
#include "Types.hpp"

void swapFirstRows(sead::Matrix44f* matrix)
{
    f32 m = matrix->m[0][1];
    f32 m2 = matrix->m[0][2];
    f32 m3 = matrix->m[0][3];
    f32 m4 = matrix->m[1][0];
    f32 m5 = matrix->m[1][1];
    f32 m6 = matrix->m[1][2];
    f32 m7 = matrix->m[1][3];
    matrix->m[1][0] = matrix->m[0][0];
    matrix->m[1][1] = m;
    matrix->m[1][2] = m2;
    matrix->m[1][3] = m3;
    matrix->m[0][0] = m4;
    matrix->m[0][1] = m5;
    matrix->m[0][2] = m6;
    matrix->m[0][3] = m7;
}
