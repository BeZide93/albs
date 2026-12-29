#include "Gfx/DirectProjection.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix44RowSwap.hpp"
#include "Math/SinCos.hpp"
#include "Types.hpp"

void sead::DirectProjection::setDirectProjectionMatrix(sead::Matrix44f* matrix, s32 posture)
{
    copyMatrix(&mDirectMatrix, matrix);
    switch (posture) {
    case 1:
        swapFirstRows(&mDirectMatrix);
        break;
    case 2:
        swapFirstRows(&mDirectMatrix);
        mDirectMatrix.m[1][0] = -mDirectMatrix.m[1][0];
        mDirectMatrix.m[1][1] = -mDirectMatrix.m[1][1];
        mDirectMatrix.m[1][2] = -mDirectMatrix.m[1][2];
        mDirectMatrix.m[1][3] = -mDirectMatrix.m[1][3];
        goto L5B;
    case 3:
        mDirectMatrix.m[0][0] = -mDirectMatrix.m[0][0];
        mDirectMatrix.m[0][1] = -mDirectMatrix.m[0][1];
        mDirectMatrix.m[0][2] = -mDirectMatrix.m[0][2];
        mDirectMatrix.m[0][3] = -mDirectMatrix.m[0][3];
        mDirectMatrix.m[1][0] = -mDirectMatrix.m[1][0];
        mDirectMatrix.m[1][1] = -mDirectMatrix.m[1][1];
        mDirectMatrix.m[1][2] = -mDirectMatrix.m[1][2];
        mDirectMatrix.m[1][3] = -mDirectMatrix.m[1][3];
        goto L5B;
    case 4:
        break;
    case 5:
        mDirectMatrix.m[1][0] = -mDirectMatrix.m[1][0];
        mDirectMatrix.m[1][1] = -mDirectMatrix.m[1][1];
        mDirectMatrix.m[1][2] = -mDirectMatrix.m[1][2];
        mDirectMatrix.m[1][3] = -mDirectMatrix.m[1][3];
        goto L5B;
    case 0: default:
        goto L5B;
    }
    mDirectMatrix.m[0][0] = -mDirectMatrix.m[0][0];
    mDirectMatrix.m[0][1] = -mDirectMatrix.m[0][1];
    mDirectMatrix.m[0][2] = -mDirectMatrix.m[0][2];
    mDirectMatrix.m[0][3] = -mDirectMatrix.m[0][3];
L5B:;
    mIsDirty = true;
}
