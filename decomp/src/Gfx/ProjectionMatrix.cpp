#include "Gfx/DirectProjection.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/Projection.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Matrix44f* sead::Projection::getProjectionMatrix()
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
    return &mMatrix;
}

void sead::DirectProjection::project(sead::Vector3f* outPosition, sead::Vector3f* position)
{
    f32 x;
    if (mIsDirty) {
        doUpdateMatrix(&mMatrix);
        mIsDirty = false;
        mIsDeviceDirty = true;
    }
    if (mIsDeviceDirty) {
        doUpdateDeviceMatrix(&mDeviceMatrix, &mMatrix, mDevicePosture);
        mIsDeviceDirty = false;
    }
    f32 x9 = position->x;
    f32 y = position->y;
    f32 z = position->z;
    f32 x10 = 1.0f / (mMatrix.m[3][1] * y + mMatrix.m[3][2] * z + (mMatrix.m[3][3] + mMatrix.m[3][0] * x9));
    outPosition->x = (mMatrix.m[0][3] + mMatrix.m[0][0] * x9 + (mMatrix.m[0][1] * y + mMatrix.m[0][2] * z)) * x10;
    outPosition->y = (mMatrix.m[1][3] + mMatrix.m[1][0] * x9 + (mMatrix.m[1][1] * y + mMatrix.m[1][2] * z)) * x10;
    outPosition->z = (mMatrix.m[2][3] + mMatrix.m[2][0] * x9 + (mMatrix.m[2][1] * y + mMatrix.m[2][2] * z)) * x10;
}
