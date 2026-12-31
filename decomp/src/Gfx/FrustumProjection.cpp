#include "Gfx/FrustumProjectionParts.hpp"

#include "Gfx/DevicePosture.hpp"
#include "Gfx/FrustumProjection.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/OrthoProjectionParts.hpp"
#include "Types.hpp"

sead::FrustumProjection::FrustumProjection()
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = (DevicePosture)sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    mNear = 1.0f;
    mFar = 10000.0f;
    mTop = 0.5f;
    mBottom = -0.5f;
    mLeft = -0.6666667f;
    mRight = 0.6666667f;
}

void sead::FrustumProjection::doUpdateMatrix(sead::Matrix44f* matrix)
{
    f32 inverseWidth = 1.0f / (mRight - mLeft);
    matrix->m[0][0] = mNear * (inverseWidth * 2.0f);
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = (mLeft + mRight) * inverseWidth;
    matrix->m[0][3] = 0.0f;
    f32 top = mTop;
    f32 bottom = mBottom;
    matrix->m[1][0] = 0.0f;
    f32 inverseHeight = 1.0f / (top - bottom);
    matrix->m[1][1] = mNear * (inverseHeight * 2.0f);
    matrix->m[1][2] = (mTop + mBottom) * inverseHeight;
    matrix->m[1][3] = 0.0f;
    f32 far = mFar;
    f32 near = mNear;
    matrix->m[2][0] = 0.0f;
    matrix->m[2][1] = 0.0f;
    f32 inverseDepth = 1.0f / (far - near);
    matrix->m[2][2] = -(mFar * inverseDepth);
    matrix->m[2][3] = -(mFar * mNear * inverseDepth);
    matrix->m[3][0] = 0.0f;
    matrix->m[3][1] = 0.0f;
    matrix->m[3][2] = -1.0f;
    matrix->m[3][3] = 0.0f;
}
