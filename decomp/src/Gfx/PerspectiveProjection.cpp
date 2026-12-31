#include "Gfx/PerspectiveProjectionParts.hpp"

#include "Gfx/DevicePosture.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/OrthoProjectionParts.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Math/FloatFunctions.hpp"
#include "Types.hpp"

sead::PerspectiveProjection::PerspectiveProjection(f32 near, f32 far, f32 fovy, f32 aspect)
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = (DevicePosture)sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    mAspect = aspect;
    mNear = near;
    mFar = far;
    f32 x = fovy * 0.5f;
    mOffset = *&sVector2Zero;
    mAngle = fovy;
    mFovySin = sinF(x);
    mFovyCos = cosF(x);
    mFovyTan = tanF(x);
    mIsDirty = true;
}

sead::PerspectiveProjection::PerspectiveProjection()
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = (DevicePosture)sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    mAspect = 1.3333334f;
    mNear = 1.0f;
    mFar = 10000.0f;
    mOffset = *&sVector2Zero;
    mAngle = 0.7853982f;
    mFovySin = sinF(0.3926991f);
    mFovyCos = cosF(0.3926991f);
    mFovyTan = tanF(0.3926991f);
    mIsDirty = true;
}

void sead::PerspectiveProjection::doUpdateMatrix(sead::Matrix44f* matrix)
{
    f32 near = mNear;
    f32 height = near * mFovyTan * 2.0f;
    f32 width = height * mAspect;
    f32 offsetX = mOffset.x * width;
    f32 x4 = width * 0.5f;
    f32 offsetY = mOffset.y * height;
    f32 halfHeight = height * 0.5f;
    f32 inverseWidth = 1.0f / (x4 + offsetX - (offsetX - x4));
    matrix->m[0][0] = near * (inverseWidth * 2.0f);
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = (x4 + offsetX + (offsetX - x4)) * inverseWidth;
    f32 inverseHeight = 1.0f / (halfHeight + offsetY - (offsetY - halfHeight));
    matrix->m[0][3] = 0.0f;
    matrix->m[1][0] = 0.0f;
    matrix->m[1][1] = mNear * (inverseHeight * 2.0f);
    matrix->m[1][2] = (halfHeight + offsetY + (offsetY - halfHeight)) * inverseHeight;
    matrix->m[1][3] = 0.0f;
    f32 far = mFar;
    f32 near2 = mNear;
    matrix->m[2][0] = 0.0f;
    matrix->m[2][1] = 0.0f;
    f32 x9 = 1.0f / (far - near2);
    matrix->m[2][2] = -(mFar * x9);
    matrix->m[2][3] = -(mFar * mNear * x9);
    matrix->m[3][0] = 0.0f;
    matrix->m[3][1] = 0.0f;
    matrix->m[3][2] = -1.0f;
    matrix->m[3][3] = 0.0f;
}
