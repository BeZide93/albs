#include "Gfx/CameraAxes.hpp"

#include "Camera/CameraStackPush.hpp"
#include "Camera/CameraWorldToCamera.hpp"
#include "Camera/DirectCamera.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/FrustumProjection.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Projection.hpp"
#include "Gfx/RenderCamera.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/TaskRender.hpp"
#include "Layout/LayoutMgrParts.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Library/ThreadSync.hpp"
#include "Math/Acos.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/InvertMatrix34.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

extern f32 data_0079D144;

void sead::Matrix44f::makeIdentity()
{
    m[0][0] = 1.0f;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = 1.0f;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

void StereoRenderCamera::setDefaultProjection()
{
    f32 x;
    RenderViewport* topViewport = sTaskRender->mTopViewport;
    mPerspectiveProjection.set(1.0f, 1000.0f, 0.7853982f, (topViewport->mMax.x - topViewport->mMin.x) / (topViewport->mMax.y - topViewport->mMin.y));
}

void StereoRenderCamera::updateMatrices()
{
    f32 m;
    u32 flags = mFlags;
    bool isReal = mStereoParam.mIsReal;
    sead::DirectCamera* directCamera = (s32)(flags & 1) != 0 ? &mDirectCamera : (sead::DirectCamera*)&mLookAtCamera;
    f32 levelDistance = mStereoParam.mLevelDistance;
    f32 factor = mStereoParam.mFactor;
    sead::DirectProjection* directProjection = (s32)(flags & 2) != 0 ? &mDirectProjection : (sead::DirectProjection*)&mPerspectiveProjection;
    if (!isReal) {
        if (levelDistance < 0.1f) levelDistance = 0.1f;
        mStereoCamera.calculateMatrices(directProjection, directCamera, levelDistance, factor);
    } else {
        if (levelDistance < 0.1f) levelDistance = 0.1f;
        mStereoCamera.calculateMatricesReal(directProjection, directCamera, levelDistance, factor);
    }
    invertMatrix(&mInverseViewMatrix, &directCamera->mMatrix);
    sead::Matrix44f* projectionMatrix = directProjection->getProjectionMatrix();
    f32 projectionNear = projectionMatrix->m[2][3] / projectionMatrix->m[2][2];
    m = projectionMatrix->m[0][0];
    f32 doubleNear = projectionNear * 2.0f;
    f32 m2 = projectionMatrix->m[1][1];
    f32 rightAtNear = projectionNear * (projectionMatrix->m[0][2] + 1.0f) / m;
    f32 topAtNear = projectionNear * (projectionMatrix->m[1][2] + 1.0f) / m2;
    sead::PerspectiveProjection projection;
    f32 scale = mNear / projectionNear;
    projection.setTBLR(scale * topAtNear, scale * (topAtNear - doubleNear / m2), scale * (rightAtNear - doubleNear / m), scale * rightAtNear);
    f32 near = mNear;
    projection.mIsDirty = true;
    projection.mNear = near;
    projection.mFar = mFar;
    mInverseProjectionMatrix.setInverse(projection.getDeviceProjectionMatrix());
}

StereoRenderCamera::StereoRenderCamera()
{
    mStereoParam.mLevelDistance = 5.0f;
    mStereoParam.mFactor = 1.0f;
    mStereoParam.mIsReal = false;
    mNear = 1.0f;
    mFar = 1000.0f;
    mStereoCamera.initialize();
}

StereoRenderCamera::~StereoRenderCamera()
{
    mStereoCamera.finalize();
}

void sead::StereoCamera::initialize()
{
    mStereoCamera.initialize();
}

void nn::ulcd::StereoCamera::setBaseCamera(sead::Matrix34f* view)
{
    nn::ulcd::CameraAxes axes;
    nn::ulcd::StereoCamera::getCameraInfo(view, &mPosition, &axes);
    mRightDirection = axes.mRight;
    mUpDirection = axes.mUp;
    mTargetDirection = axes.mTarget;
}

void nn::ulcd::StereoCamera::calculateMatrices(sead::Matrix44f* leftProjection, sead::Matrix34f* leftView, sead::Matrix44f* rightProjection, f32 levelDistance, f32 factor, sead::Matrix34f* rightView, s32 pivot)
{
    s32 bc8[18];
    s32 b80[19];
    f32 x = 0.0f;
    if (factor < x || factor > 1.0f) nndbgPanic();
    mLevelDistance = levelDistance;
    f32 limitParallax = mLimitParallax;
    f32 near = mNear;
    f32 far = mFar;
    f32 x6 = far;
    f32 x7 = __builtin_fabsf(mTop - mBottom) * levelDistance / (near * data_0079D148);
    if (!(x6 > levelDistance)) far = x;
    if (!(x6 > levelDistance)) {
        mEyeOffset = x;
    } else {
        far = far / (far - levelDistance) * (x7 * limitParallax);
        mEyeOffset = far;
    }
    f32 x8 = far * factor;
    mEyeOffset = x8;
    f32 left = mLeft;
    if ((*(u8*)0x1FF81084) == 0) x = (*(f32*)0x1FF81080);
    f32 x9 = x * 0.5f * x8;
    mEyeOffset = x9;
    f32 x10 = x9 * near / levelDistance + left;
    field<f32>(b80, 0x0) = x10;
    field<f32>(b80, 0x4) = x9 * mNear / levelDistance + mRight;
    field<f32>(bc8, 0x4) = mRight - mEyeOffset * mNear / mLevelDistance;
    field<f32>(bc8, 0x0) = mLeft - mEyeOffset * mNear / mLevelDistance;
    f32 bottom = mBottom;
    field<f32>(bc8, 0x8) = bottom;
    field<f32>(b80, 0x8) = bottom;
    f32 top = mTop;
    field<f32>(bc8, 0xC) = top;
    field<f32>(b80, 0xC) = top;
    f32 near2 = mNear;
    field<f32>(bc8, 0x10) = near2;
    field<f32>(b80, 0x10) = near2;
    f32 far2 = mFar;
    field<f32>(bc8, 0x14) = far2;
    field<f32>(b80, 0x14) = far2;
    f32 eyeOffset = mEyeOffset;
    f32 x11 = mRightDirection.x * eyeOffset;
    field<f32>(b80, 0x18) = x11;
    f32 x12 = mRightDirection.y * eyeOffset;
    field<f32>(b80, 0x1C) = x12;
    f32 x13 = mRightDirection.z * eyeOffset;
    field<f32>(b80, 0x20) = x13;
    f32 x14 = mPosition.x - x11;
    field<f32>(b80, 0x18) = x14;
    f32 x15 = mPosition.y - x12;
    field<f32>(b80, 0x1C) = x15;
    f32 x16 = mPosition.z - x13;
    field<f32>(b80, 0x20) = x16;
    field<f32>(b80, 0x3C) = x14 + mTargetDirection.x;
    field<f32>(b80, 0x40) = x15 + mTargetDirection.y;
    field<f32>(b80, 0x44) = x16 + mTargetDirection.z;
    copy<3>((void*)((s32)b80 + 0x24), &mRightDirection);
    copy<3>((void*)((s32)b80 + 0x30), &mUpDirection);
    f32 eyeOffset2 = mEyeOffset;
    f32 x17 = mRightDirection.x * eyeOffset2;
    field<f32>(bc8, 0x18) = x17;
    f32 x18 = mRightDirection.y * eyeOffset2;
    field<f32>(bc8, 0x1C) = x18;
    f32 x19 = mRightDirection.z * eyeOffset2;
    field<f32>(bc8, 0x20) = x19;
    f32 x20 = mPosition.x + x17;
    field<f32>(bc8, 0x18) = x20;
    f32 x21 = mPosition.y + x18;
    field<f32>(bc8, 0x1C) = x21;
    f32 x22 = mPosition.z + x19;
    field<f32>(bc8, 0x20) = x22;
    field<f32>(bc8, 0x3C) = x20 + mTargetDirection.x;
    field<f32>(bc8, 0x40) = x21 + mTargetDirection.y;
    field<f32>(bc8, 0x44) = x22 + mTargetDirection.z;
    copy<3>((void*)((s32)bc8 + 0x24), &mRightDirection);
    copy<3>((void*)((s32)bc8 + 0x30), &mUpDirection);
    f32 near3 = mNear;
    f32 far3 = mFar;
    mNearDistance = near3;
    mFarDistance = far3;
    mLevelWidth = __builtin_fabsf(mRight - mLeft) * (mLevelDistance / near3);
    nn::math::MTX44Frustum(leftProjection, x10, field<f32>(b80, 0x4), field<f32>(b80, 0x8), field<f32>(b80, 0xC), field<f32>(b80, 0x10), field<f32>(b80, 0x14));
    nn::math::MTX44Pivot(leftProjection, pivot);
    nn::math::MTX44Frustum(rightProjection, field<f32>(bc8, 0x0), field<f32>(bc8, 0x4), field<f32>(bc8, 0x8), field<f32>(bc8, 0xC), field<f32>(bc8, 0x10), field<f32>(bc8, 0x14));
    nn::math::MTX44Pivot(rightProjection, pivot);
    nn::math::MTX34LookAt(leftView, (sead::Vector3f*)((s32)b80 + 0x18), (sead::Vector3f*)((s32)b80 + 0x30), (sead::Vector3f*)((s32)b80 + 0x3C));
    nn::math::MTX34LookAt(rightView, (sead::Vector3f*)((s32)bc8 + 0x18), (sead::Vector3f*)((s32)bc8 + 0x30), (sead::Vector3f*)((s32)bc8 + 0x3C));
}

// The depth is computed from the real distance between the eyes and the screen.
void nn::ulcd::StereoCamera::calculateMatricesReal(sead::Matrix44f* leftProjection, sead::Matrix34f* leftView, sead::Matrix44f* rightProjection, f32 levelDistance, f32 factor, sead::Matrix34f* rightView, s32 pivot)
{
    s32 be8[18];
    s32 ba0[27];
    f32 x = 0.0f;
    if (factor < x || factor > 1.0f) nndbgPanic();
    f32 right = mRight;
    f32 left = mLeft;
    f32 near = mNear;
    f32 x6 = levelDistance / near;
    f32 bottom = mBottom;
    f32 top = mTop;
    f32 x7 = __builtin_fabsf(top - bottom);
    f32 x8 = x7 * x6 / data_0079D148;
    f32 x9 = data_0079D140 * x8;
    mLevelDistance = x9;
    f32 x10 = x9 - (levelDistance - near);
    f32 x11 = mFar - levelDistance;
    if (x10 <= x) x10 = x9 * 0.01f;
    f32 x12 = x9 + x11;
    f32 x13 = x10 / x9;
    if (x12 <= x10) x12 = x10 * 2.0f;
    f32 x14 = x7 * x6 * x13 / x7;
    f32 x15 = data_0079D13C * x8 * factor;
    mEyeOffset = x15;
    if ((*(u8*)0x1FF81084) == 0) x = (*(f32*)0x1FF81080);
    f32 x16 = x * 0.5f * x15;
    mEyeOffset = x16;
    f32 x17 = x16 * x10 / x9;
    f32 x18 = x17 + left * x14;
    field<f32>(ba0, 0x0) = x18;
    field<f32>(ba0, 0x4) = x17 + right * x14;
    field<f32>(be8, 0x4) = right * x14 - mEyeOffset * x10 / mLevelDistance;
    field<f32>(be8, 0x0) = left * x14 - mEyeOffset * x10 / mLevelDistance;
    field<f32>(be8, 0x8) = bottom * x14;
    field<f32>(ba0, 0x8) = bottom * x14;
    field<f32>(be8, 0xC) = top * x14;
    field<f32>(ba0, 0xC) = top * x14;
    field<f32>(be8, 0x10) = x10;
    field<f32>(ba0, 0x10) = x10;
    field<f32>(be8, 0x14) = x12;
    field<f32>(ba0, 0x14) = x12;
    f32 x19 = mLevelDistance - levelDistance;
    f32 x20 = mPosition.x - mTargetDirection.x * x19;
    f32 x21 = mPosition.y - mTargetDirection.y * x19;
    f32 x22 = mPosition.z - mTargetDirection.z * x19;
    f32 eyeOffset = mEyeOffset;
    f32 x23 = mRightDirection.x * eyeOffset;
    field<f32>(ba0, 0x18) = x23;
    f32 x24 = mRightDirection.y * eyeOffset;
    field<f32>(ba0, 0x1C) = x24;
    f32 x25 = mRightDirection.z * eyeOffset;
    field<f32>(ba0, 0x20) = x25;
    field<f32>(ba0, 0x18) = x20 - x23;
    field<f32>(ba0, 0x1C) = x21 - x24;
    field<f32>(ba0, 0x20) = x22 - x25;
    field<f32>(ba0, 0x3C) = x20 - x23 + mTargetDirection.x;
    field<f32>(ba0, 0x40) = x21 - x24 + mTargetDirection.y;
    field<f32>(ba0, 0x44) = x22 - x25 + mTargetDirection.z;
    copy<3>((void*)((s32)ba0 + 0x24), &mRightDirection);
    copy<3>((void*)((s32)ba0 + 0x30), &mUpDirection);
    f32 eyeOffset2 = mEyeOffset;
    f32 x26 = mRightDirection.x * eyeOffset2;
    field<f32>(be8, 0x18) = x26;
    f32 x27 = mRightDirection.y * eyeOffset2;
    field<f32>(be8, 0x1C) = x27;
    f32 x28 = mRightDirection.z * eyeOffset2;
    field<f32>(be8, 0x20) = x28;
    field<f32>(be8, 0x20) = x22 + x28;
    field<f32>(be8, 0x18) = x20 + x26;
    field<f32>(be8, 0x1C) = x21 + x27;
    field<f32>(be8, 0x3C) = x20 + x26 + mTargetDirection.x;
    field<f32>(be8, 0x40) = x21 + x27 + mTargetDirection.y;
    field<f32>(be8, 0x44) = x22 + x28 + mTargetDirection.z;
    copy<3>((void*)((s32)be8 + 0x24), &mRightDirection);
    copy<3>((void*)((s32)be8 + 0x30), &mUpDirection);
    mNearDistance = x10;
    mFarDistance = x12;
    mLevelWidth = mLevelDistance / x10 * (__builtin_fabsf(right - left) * x6 * x13);
    nn::math::MTX44Frustum(leftProjection, x18, field<f32>(ba0, 0x4), field<f32>(ba0, 0x8), field<f32>(ba0, 0xC), field<f32>(ba0, 0x10), field<f32>(ba0, 0x14));
    nn::math::MTX44Pivot(leftProjection, pivot);
    nn::math::MTX44Frustum(rightProjection, field<f32>(be8, 0x0), field<f32>(be8, 0x4), field<f32>(be8, 0x8), field<f32>(be8, 0xC), field<f32>(be8, 0x10), field<f32>(be8, 0x14));
    nn::math::MTX44Pivot(rightProjection, pivot);
    nn::math::MTX34LookAt(leftView, (sead::Vector3f*)((s32)ba0 + 0x18), (sead::Vector3f*)((s32)ba0 + 0x30), (sead::Vector3f*)((s32)ba0 + 0x3C));
    nn::math::MTX34LookAt(rightView, (sead::Vector3f*)((s32)be8 + 0x18), (sead::Vector3f*)((s32)be8 + 0x30), (sead::Vector3f*)((s32)be8 + 0x3C));
}

void sead::StereoCamera::finalize()
{
    mStereoCamera.finalize();
}

void nn::ulcd::StereoCamera::finalize()
{

}

nn::ulcd::StereoCamera::StereoCamera()
{
    mLevelDistance = 0.0f;
    mEyeOffset = 0.0f;
}

void nn::ulcd::StereoCamera::getCameraInfo(sead::Matrix34f* view, sead::Vector3f* position, nn::ulcd::CameraAxes* axes)
{
    sead::Matrix34f inverse;
    f32 m;
    f32 x;
    f32 y;
    f32 z;
    nn::math::MTX34Inverse(&inverse, view);
    position->x = inverse.m[0][3];
    position->y = inverse.m[1][3];
    position->z = inverse.m[2][3];
    m = inverse.m[0][0];
    axes->mRight.x = m;
    f32 m2 = inverse.m[1][0];
    axes->mRight.y = m2;
    f32 m3 = inverse.m[2][0];
    axes->mRight.z = m3;
    axes->mUp.x = inverse.m[0][1];
    axes->mUp.y = inverse.m[1][1];
    axes->mUp.z = inverse.m[2][1];
    axes->mTarget.x = -inverse.m[0][2];
    axes->mTarget.y = -inverse.m[1][2];
    axes->mTarget.z = -inverse.m[2][2];
    f32 x5 = 1.0f / __builtin_sqrtf(m * m + m2 * m2 + m3 * m3);
    axes->mRight.x = m * x5;
    axes->mRight.y = m2 * x5;
    axes->mRight.z = m3 * x5;
    f32 x6 = axes->mUp.x;
    y = axes->mUp.y;
    z = axes->mUp.z;
    f32 x7 = 1.0f / __builtin_sqrtf(x6 * x6 + y * y + z * z);
    axes->mUp.x = x6 * x7;
    axes->mUp.y = y * x7;
    axes->mUp.z = z * x7;
    f32 x8 = axes->mTarget.x;
    f32 y2 = axes->mTarget.y;
    f32 z2 = axes->mTarget.z;
    f32 x9 = 1.0f / __builtin_sqrtf(x8 * x8 + y2 * y2 + z2 * z2);
    axes->mTarget.x = x8 * x9;
    axes->mTarget.y = y2 * x9;
    axes->mTarget.z = z2 * x9;
}

void getFrustumFromMatrix(f32* top, f32* bottom, f32* left, f32* right, f32* near, f32* far, sead::Matrix44f* matrix)
{
    f32 m;
    f32 nearValue = matrix->m[2][3] / matrix->m[2][2];
    *near = nearValue;
    m = matrix->m[2][2];
    *far = m * nearValue / (m + 1.0f);
    f32 x2 = *near * (matrix->m[0][2] + 1.0f) / matrix->m[0][0];
    *right = x2;
    *left = x2 - *near * 2.0f / matrix->m[0][0];
    f32 x3 = *near * (matrix->m[1][2] + 1.0f) / matrix->m[1][1];
    *top = x3;
    *bottom = x3 - *near * 2.0f / matrix->m[1][1];
}

// Fills the cameras and projections of both eyes out of the ones in the middle.
void calculateStereoMatrices(nn::ulcd::StereoCamera* stereoCamera, sead::DirectProjection* leftProjection, sead::DirectCamera* leftCamera, sead::DirectProjection* rightProjection, f32 levelDistance, f32 factor, sead::DirectCamera* rightCamera, sead::Projection* projection, sead::Camera* camera, s32 isReal)
{
    f32 far;
    s32 leftMatrix[16];
    s32 rightMatrix[16];
    sead::Matrix34f rightView;
    sead::Matrix34f leftView;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    s32 near[2];
    getFrustumFromMatrix(&top, &bottom, &left, &right, (f32*)near, &far, projection->getProjectionMatrix());
    f32 far2 = far;
    f32 x = field<f32>(near, 0x0);
    f32 top2 = top;
    f32 bottom2 = bottom;
    f32 right2 = right;
    stereoCamera->mLeft = left;
    stereoCamera->mRight = right2;
    stereoCamera->mBottom = bottom2;
    stereoCamera->mTop = top2;
    stereoCamera->mNear = x;
    stereoCamera->mFar = far2;
    stereoCamera->setBaseCamera(&camera->mMatrix);
    if (isReal == 0) {
        stereoCamera->calculateMatrices(((sead::Matrix44f*)leftMatrix), &leftView, ((sead::Matrix44f*)rightMatrix), levelDistance, factor, &rightView, 0);
    } else {
        stereoCamera->calculateMatricesReal(((sead::Matrix44f*)leftMatrix), &leftView, ((sead::Matrix44f*)rightMatrix), levelDistance, factor, &rightView, 0);
    }
    ((sead::Matrix44f*)leftMatrix)->m[2][0] = -((sead::Matrix44f*)leftMatrix)->m[2][0];
    ((sead::Matrix44f*)leftMatrix)->m[2][1] = -((sead::Matrix44f*)leftMatrix)->m[2][1];
    ((sead::Matrix44f*)leftMatrix)->m[2][2] = -((sead::Matrix44f*)leftMatrix)->m[2][2];
    ((sead::Matrix44f*)leftMatrix)->m[2][3] = -((sead::Matrix44f*)leftMatrix)->m[2][3];
    leftProjection->setDirectProjectionMatrix(((sead::Matrix44f*)leftMatrix), 0);
    ((sead::Matrix44f*)rightMatrix)->m[2][0] = -((sead::Matrix44f*)rightMatrix)->m[2][0];
    ((sead::Matrix44f*)rightMatrix)->m[2][1] = -((sead::Matrix44f*)rightMatrix)->m[2][1];
    ((sead::Matrix44f*)rightMatrix)->m[2][2] = -((sead::Matrix44f*)rightMatrix)->m[2][2];
    ((sead::Matrix44f*)rightMatrix)->m[2][3] = -((sead::Matrix44f*)rightMatrix)->m[2][3];
    rightProjection->setDirectProjectionMatrix(((sead::Matrix44f*)rightMatrix), 0);
    copyMatrix(&leftCamera->mDirectMatrix, &leftView);
    leftCamera->doUpdateMatrix(&leftCamera->mMatrix);
    copyMatrix(&rightCamera->mDirectMatrix, &rightView);
    rightCamera->doUpdateMatrix(&rightCamera->mMatrix);
    stereoCamera->getMaxParallax();
}

// The identity when the matrix has no inverse.
void sead::Matrix44f::setInverse(sead::Matrix44f* matrix)
{
    f32 m2 = matrix->m[1][1];
    f32 m3 = matrix->m[2][2];
    f32 m4 = matrix->m[1][0];
    f32 m5 = matrix->m[2][3];
    f32 m6 = matrix->m[1][2];
    f32 m7 = matrix->m[3][3];
    f32 m8 = matrix->m[1][3];
    f32 m9 = matrix->m[2][0];
    f32 m10 = matrix->m[2][1];
    f32 m11 = matrix->m[0][2];
    f32 m12 = matrix->m[0][3];
    f32 m13 = matrix->m[3][0];
    f32 m14 = matrix->m[3][1];
    f32 m15 = matrix->m[3][2];
    f32 m16 = matrix->m[0][0];
    f32 m17 = matrix->m[0][1];
    f32 x = (m2 * m3 * m7 + m6 * m5 * m14 + m8 * m10 * m15) * m16 + m17 * (m4 * m5 * m15 + m6 * m9 * m7 + m8 * m3 * m13) + m11 * (m4 * m10 * m7 + m2 * m5 * m13 + m8 * m9 * m14) + m12 * (m4 * m3 * m14 + m2 * m9 * m15 + m6 * m10 * m13) - m16 * (m2 * m5 * m15 + m6 * m10 * m7 + m8 * m3 * m14) - m17 * (m4 * m3 * m7 + m6 * m5 * m13 + m8 * m9 * m15) - m11 * (m4 * m5 * m14 + m2 * m9 * m7 + m8 * m10 * m13) - m12 * (m4 * m10 * m15 + m2 * m3 * m13 + m6 * m9 * m14);
    if (x == 0.0f) {
        makeIdentity();
        return;
    }
    f32 x2 = m10 * m7 - m5 * m14;
    f32 x3 = m9 * m7 - m5 * m13;
    f32 x4 = m4 * m7 - m8 * m13;
    f32 x5 = m3 * m14 - m10 * m15;
    f32 x6 = m3 * m7 - m5 * m15;
    f32 x7 = m3 * m13 - m9 * m15;
    f32 scale = 1.0f / x;
    f32 x9 = m4 * m14 - m2 * m13;
    f32 x10 = m6 * m7 - m8 * m15;
    f32 x11 = m10 * m13 - m9 * m14;
    f32 x12 = m2 * m15 - m6 * m14;
    f32 x13 = m6 * m13 - m4 * m15;
    f32 x14 = m8 * m14 - m2 * m7;
    f32 x15 = m6 * m10 - m2 * m3;
    f32 x16 = m8 * m9 - m4 * m5;
    f32 x17 = m8 * m3 - m6 * m5;
    f32 x18 = m2 * m9 - m4 * m10;
    f32 x19 = m2 * m5 - m8 * m10;
    f32 x20 = m4 * m3 - m6 * m9;
    m[0][2] = (m17 * x10 + m11 * x14 + m12 * x12) * scale;
    m[1][1] = (m16 * x6 - m11 * x3 - m12 * x7) * scale;
    m[1][2] = (m11 * x4 + m12 * x13 - m16 * x10) * scale;
    m[2][1] = (m17 * x3 + m12 * x11 - m16 * x2) * scale;
    m[2][2] = (m12 * x9 - m16 * x14 - m17 * x4) * scale;
    m[0][0] = (m2 * x6 - m6 * x2 - m8 * x5) * scale;
    m[0][1] = (m11 * x2 + m12 * x5 - m17 * x6) * scale;
    m[1][0] = (m6 * x3 + m8 * x7 - m4 * x6) * scale;
    m[2][0] = (m4 * x2 - m2 * x3 - m8 * x11) * scale;
    m[3][2] = (-(m11 * x9) - m16 * x12 - m17 * x13) * scale;
    m[0][3] = (m17 * x17 + m11 * x19 + m12 * x15) * scale;
    m[1][3] = (m11 * x16 + m12 * x20 - m16 * x17) * scale;
    m[2][3] = (m12 * x18 - m16 * x19 - m17 * x16) * scale;
    m[3][3] = (-(m11 * x18) - m16 * x15 - m17 * x20) * scale;
    m[3][0] = (m4 * x5 - m2 * x7 + m6 * x11) * scale;
    m[3][1] = (m17 * x7 - m11 * x11 - m16 * x5) * scale;
}

sead::StereoCamera::~StereoCamera()
{
}

void sead::FrustumProjection::setTBLR(f32 top, f32 bottom, f32 left, f32 right)
{
    mTop = top;
    mBottom = bottom;
    mLeft = left;
    mRight = right;
    mIsDirty = true;
}

void sead::StereoCamera::calculateMatrices(sead::Projection* projection, sead::Camera* camera, f32 levelDistance, f32 factor)
{
    calculateStereoMatrices(&mStereoCamera, &mLeftProjection, &mLeftCamera, &mRightProjection, levelDistance, factor, &mRightCamera, projection, camera, 0);
}

void sead::StereoCamera::calculateMatricesReal(sead::Projection* projection, sead::Camera* camera, f32 levelDistance, f32 factor)
{
    calculateStereoMatrices(&mStereoCamera, &mLeftProjection, &mLeftCamera, &mRightProjection, levelDistance, factor, &mRightCamera, projection, camera, 1);
}

sead::StereoCamera::StereoCamera()
{
    nn::math::MTX34Copy(&mLeftCamera.mMatrix, &sIdentityMatrix);
    nn::math::MTX34Copy(&mLeftCamera.mDirectMatrix, &sIdentityMatrix);
    nn::math::MTX34Copy(&mRightCamera.mMatrix, &sIdentityMatrix);
    nn::math::MTX34Copy(&mRightCamera.mDirectMatrix, &sIdentityMatrix);
}

void sead::PerspectiveProjection::set(f32 near, f32 far, f32 fovy, f32 aspect)
{
    mNear = near;
    mFar = far;
    mIsDirty = true;
    mAngle = fovy;
    f32 halfAngle = fovy * 0.5f;
    mFovySin = sinF(halfAngle);
    mFovyCos = cosF(halfAngle);
    mFovyTan = tanF(halfAngle);
    mIsDirty = true;
    mAspect = aspect;
}

void sead::PerspectiveProjection::setTBLR(f32 top, f32 bottom, f32 left, f32 right)
{
    f32 x;
    mAspect = (right - left) / (top - bottom);
    mIsDirty = true;
    f32 angle = atan2F((top - bottom) * 0.5f, mNear) * 2.0f;
    mAngle = angle;
    f32 halfAngle = angle * 0.5f;
    mFovySin = sinF(halfAngle);
    mFovyCos = cosF(halfAngle);
    mFovyTan = tanF(halfAngle);
    mIsDirty = true;
    mOffset.x = (right + left) * 0.5f / (right - left);
    mOffset.y = (top + bottom) * 0.5f / (top - bottom);
}

sead::Projection* StereoRenderCamera::getProjection(bool isLeftEye)
{
    return isLeftEye ? &mStereoCamera.mLeftProjection : &mStereoCamera.mRightProjection;
}

sead::Camera* StereoRenderCamera::getCamera(bool isLeftEye)
{
    return isLeftEye ? &mStereoCamera.mLeftCamera : &mStereoCamera.mRightCamera;
}

void StereoRenderCamera::copyFrom(RenderCamera* other)
{
    RenderCamera::copyFrom(other);
    StereoRenderCamera* stereoRenderCamera = sead::DynamicCast<StereoRenderCamera>(other);
    if (!stereoRenderCamera) return;
    stereoRenderCamera->mStereoParam.copyFrom(&mStereoParam);
}

// The frustum of one eye between other near and far planes.
void StereoRenderCamera::getEyeFrustum(sead::FrustumProjection* frustum, bool isLeftEye, f32 near, f32 far)
{
    StereoRenderCamera* self = this;
    f32 m;
    if (isLeftEye) self = (StereoRenderCamera*)&self->mStereoCamera;
    if (!isLeftEye) self = (StereoRenderCamera*)&self->mStereoCamera.mRightProjection;
    sead::Matrix44f* projectionMatrix = ((sead::Projection*)self)->getProjectionMatrix();
    f32 projectionNear = projectionMatrix->m[2][3] / projectionMatrix->m[2][2];
    m = projectionMatrix->m[0][0];
    f32 m2 = projectionMatrix->m[1][1];
    f32 doubleNear = projectionNear * 2.0f;
    f32 rightAtNear = projectionNear * (projectionMatrix->m[0][2] + 1.0f) / m;
    f32 topAtNear = projectionNear * (projectionMatrix->m[1][2] + 1.0f) / m2;
    f32 scale = near / projectionNear;
    frustum->setTBLR(scale * topAtNear, scale * (topAtNear - doubleNear / m2), scale * (rightAtNear - doubleNear / m), scale * rightAtNear);
    frustum->mNear = near;
    frustum->mIsDirty = true;
    frustum->mFar = far;
}

f32 nn::ulcd::StereoCamera::getMaxParallax()
{
    f32 limitParallax = mLimitParallax;
    f32 x = limitParallax / data_0079D144;
    u8 v = (*(u8*)0x1FF81084);
    if (v != 0) limitParallax = 0.0f;
    if (v == 0) limitParallax = (*(f32*)0x1FF81080);
    return x * 0.5f * limitParallax;
}

void StereoCameraParam::copyFrom(StereoCameraParam* other)
{
    f32 factor = other->mFactor;
    mLevelDistance = other->mLevelDistance;
    mFactor = factor;
    mIsReal = other->mIsReal;
}
