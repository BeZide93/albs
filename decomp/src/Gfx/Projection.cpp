#include "Gfx/Projection.hpp"

#include "Gfx/Matrix44f.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix44RowSwap.hpp"
#include "Math/SinCos.hpp"
#include "Types.hpp"

void sead::Projection::doUpdateDeviceMatrix(sead::Matrix44f* deviceMatrix, sead::Matrix44f* matrix, s32 posture)
{
    copyMatrix(deviceMatrix, matrix);
    switch (posture) {
    case 1:
        deviceMatrix->m[0][0] = -deviceMatrix->m[0][0];
        deviceMatrix->m[0][1] = -deviceMatrix->m[0][1];
        deviceMatrix->m[0][2] = -deviceMatrix->m[0][2];
        deviceMatrix->m[0][3] = -deviceMatrix->m[0][3];
        swapFirstRows(deviceMatrix);
        goto L51;
    case 2:
        deviceMatrix->m[1][0] = -deviceMatrix->m[1][0];
        deviceMatrix->m[1][1] = -deviceMatrix->m[1][1];
        deviceMatrix->m[1][2] = -deviceMatrix->m[1][2];
        deviceMatrix->m[1][3] = -deviceMatrix->m[1][3];
        swapFirstRows(deviceMatrix);
        goto L51;
    case 3:
        deviceMatrix->m[0][0] = -deviceMatrix->m[0][0];
        deviceMatrix->m[0][1] = -deviceMatrix->m[0][1];
        deviceMatrix->m[0][2] = -deviceMatrix->m[0][2];
        deviceMatrix->m[0][3] = -deviceMatrix->m[0][3];
        break;
    case 4:
        deviceMatrix->m[0][0] = -deviceMatrix->m[0][0];
        deviceMatrix->m[0][1] = -deviceMatrix->m[0][1];
        deviceMatrix->m[0][2] = -deviceMatrix->m[0][2];
        deviceMatrix->m[0][3] = -deviceMatrix->m[0][3];
        goto L51;
    case 5:
        break;
    case 0: default:
        goto L51;
    }
    deviceMatrix->m[1][0] = -deviceMatrix->m[1][0];
    deviceMatrix->m[1][1] = -deviceMatrix->m[1][1];
    deviceMatrix->m[1][2] = -deviceMatrix->m[1][2];
    deviceMatrix->m[1][3] = -deviceMatrix->m[1][3];
L51:;
    deviceMatrix->m[2][0] *= mDeviceZScale;
    deviceMatrix->m[2][1] *= mDeviceZScale;
    deviceMatrix->m[2][2] = (deviceMatrix->m[2][2] + deviceMatrix->m[3][2] * mDeviceZOffset) * mDeviceZScale;
    deviceMatrix->m[2][3] = deviceMatrix->m[2][3] * mDeviceZScale + deviceMatrix->m[3][3] * mDeviceZOffset;
}

sead::Matrix44f* sead::Projection::getDeviceProjectionMatrix()
{
    if (mIsDirty) {
        doUpdateMatrix(&mMatrix);
        mIsDirty = false;
        mIsDeviceDirty = true;
    }
    if (mIsDeviceDirty) {
        doUpdateDeviceMatrix(&mDeviceMatrix, &mMatrix, mDevicePosture);
        mIsDeviceDirty = false;
    }
    return &mDeviceMatrix;
}
