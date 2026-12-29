#include "Gfx/OrthoProjectionParts.hpp"

#include "Gfx/DevicePosture.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Types.hpp"

sead::OrthoProjection::OrthoProjection(RenderViewport* viewport, f32 near, f32 far)
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = (DevicePosture)sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    mNear = near;
    mFar = far;
    mTop = (viewport->mMax.y - viewport->mMin.y) * 0.5f;
    mBottom = -((viewport->mMax.y - viewport->mMin.y) * 0.5f);
    mLeft = -((viewport->mMax.x - viewport->mMin.x) * 0.5f);
    mRight = (viewport->mMax.x - viewport->mMin.x) * 0.5f;
    mDevicePosture = (DevicePosture)viewport->mDevicePosture;
}

sead::OrthoProjection::OrthoProjection(f32 near, f32 far, f32 top, f32 bottom, f32 left, f32 right)
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = (DevicePosture)sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    mNear = near;
    mFar = far;
    mTop = top;
    mBottom = bottom;
    mLeft = left;
    mRight = right;
}

sead::OrthoProjection::OrthoProjection()
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = (DevicePosture)sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    mTop = 0.5f;
    mBottom = -0.5f;
    mLeft = -0.5f;
    mRight = 0.5f;
    mNear = 0.0f;
    mFar = 1.0f;
}

void sead::OrthoProjection::doUpdateMatrix(sead::Matrix44f* matrix)
{
    f32 right = mRight;
    f32 minusCenterX = -((mLeft + right) * 0.5f);
    f32 x2 = (right - mLeft) * 0.5f;
    f32 minusCenterY = -((mTop + mBottom) * 0.5f);
    matrix->m[0][0] = 1.0f / x2;
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = 0.0f;
    matrix->m[0][3] = minusCenterX / x2;
    f32 top = mTop;
    f32 bottom = mBottom;
    matrix->m[1][0] = 0.0f;
    f32 halfHeight = (top - bottom) * 0.5f;
    matrix->m[1][1] = 1.0f / halfHeight;
    matrix->m[1][2] = 0.0f;
    matrix->m[1][3] = minusCenterY / halfHeight;
    f32 far = mFar;
    f32 near = mNear;
    matrix->m[2][0] = 0.0f;
    matrix->m[2][1] = 0.0f;
    f32 inverseDepth = 1.0f / (far - near);
    matrix->m[2][2] = -inverseDepth;
    matrix->m[2][3] = -(mNear * inverseDepth);
    matrix->m[3][0] = 0.0f;
    matrix->m[3][1] = 0.0f;
    matrix->m[3][2] = 0.0f;
    matrix->m[3][3] = 1.0f;
}
