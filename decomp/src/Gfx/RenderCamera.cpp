#include "Gfx/RenderCameraParts.hpp"

#include "Camera/CameraWorldToCamera.hpp"
#include "Camera/DirectCamera.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Projection.hpp"
#include "Gfx/RenderCamera.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/TaskRender.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void RenderCamera::setDefaultProjection()
{
    f32 x;
    RenderViewport* bottomViewport = sTaskRender->mBottomViewport;
    mPerspectiveProjection.set(1.0f, 1000.0f, 0.7853982f, (bottomViewport->mMax.x - bottomViewport->mMin.x) / (bottomViewport->mMax.y - bottomViewport->mMin.y));
    mDirectProjection.setDirectProjectionMatrix(mPerspectiveProjection.getProjectionMatrix(), 0);
}

sead::Projection* RenderCamera::getCenterProjection()
{
    return (s32)(mFlags & 2) != 0 ? (sead::Projection*)&mDirectProjection : (sead::Projection*)&mPerspectiveProjection;
}

void RenderCamera::setDefault()
{
    sead::Vector3f position;
    f32 x;
    position.setMul(sead::Vector3f::ones, 5.0f);
    mLookAtCamera.mPosition = position;
    mLookAtCamera.mAt = sead::Vector3f::zero;
    mLookAtCamera.mUp.x = sead::Vector3f::ey.x;
    mLookAtCamera.mUp.y = flt((s32)data_007A9240);
    mLookAtCamera.mUp.z = flt((s32)data_007A9244);
    f32 length = mLookAtCamera.mUp.normalize();
    mLookAtCamera.doUpdateMatrix(&mLookAtCamera.mMatrix);
    copyMatrix(&mDirectCamera.mDirectMatrix, &mLookAtCamera.mMatrix);
    invertMatrix(&mInverseViewMatrix, &mLookAtCamera.mMatrix);
    setDefaultProjection();
}

RenderCamera::RenderCamera()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    f32 x;
    nn::math::MTX34Copy(&mLookAtCamera.mMatrix, &sIdentityMatrix);
    mLookAtCamera.mPosition.x = 0.0f;
    mLookAtCamera.mPosition.y = 0.0f;
    mLookAtCamera.mPosition.z = 10.0f;
    mLookAtCamera.mAt.x = 0.0f;
    mLookAtCamera.mAt.y = 0.0f;
    mLookAtCamera.mAt.z = 0.0f;
    mLookAtCamera.mUp.x = 0.0f;
    mLookAtCamera.mUp.y = 1.0f;
    mLookAtCamera.mUp.z = 0.0f;
    nn::math::MTX34Copy(&mDirectCamera.mMatrix, &sIdentityMatrix);
    nn::math::MTX34Copy(&mDirectCamera.mDirectMatrix, &sIdentityMatrix);
    mFlags = 0;
    mIsFogEnabled = false;
    mIsFogZFlipped = false;
    mFogColor[0] = 0;
    mFogColor[1] = 0;
    mFogColor[2] = 0;
    __aeabi_memclr((void*)mFogTableCommands, 0x210);
    unk4E4 = 0;
    unk4E8 = 0;
    unk4EC = 0;
    unk4F0 = 0;
    unk4F4 = 0;
    unk4F8 = 0;
    unk4FC = 0;
    unk500 = 0;
    unk504 = 0;
    unk508 = 0;
    unk50C = 0;
    unk514 = 0;
    unk518 = 0;
    unk51C = 0;
    unk510 = -1;
    unk520 = 0;
    mIsFogDirty = true;
    mLookAtCamera.doUpdateMatrix(&mLookAtCamera.mMatrix);
    mDirectCamera.doUpdateMatrix(&mDirectCamera.mMatrix);
}

void RenderCamera::updateMatrices()
{
    invertMatrix(&mInverseViewMatrix, &((s32)(mFlags & 1) != 0 ? &mDirectCamera : (sead::DirectCamera*)&mLookAtCamera)->mMatrix);
    mInverseProjectionMatrix.setInverse(((s32)(mFlags & 2) != 0 ? (sead::Projection*)&mDirectProjection : &mPerspectiveProjection)->getDeviceProjectionMatrix());
}

sead::Projection* RenderCamera::getProjection(bool isLeftEye)
{
    return (s32)(mFlags & 2) != 0 ? (sead::Projection*)&mDirectProjection : (sead::Projection*)&mPerspectiveProjection;
}

sead::Camera* RenderCamera::getCamera(bool isLeftEye)
{
    return (s32)(mFlags & 1) != 0 ? (sead::Camera*)&mDirectCamera : (sead::Camera*)&mLookAtCamera;
}

void RenderCamera::copyFrom(RenderCamera* other)
{
    f32 x;
    copyMatrix(&other->mLookAtCamera.mMatrix, &mLookAtCamera.mMatrix);
    other->mLookAtCamera.mPosition = mLookAtCamera.mPosition;
    other->mLookAtCamera.mAt = mLookAtCamera.mAt;
    other->mLookAtCamera.mUp = mLookAtCamera.mUp;
    other->mPerspectiveProjection.mIsDirty = mPerspectiveProjection.mIsDirty;
    other->mPerspectiveProjection.mIsDeviceDirty = mPerspectiveProjection.mIsDeviceDirty;
    copyMatrix(&other->mPerspectiveProjection.mMatrix, &mPerspectiveProjection.mMatrix);
    copyMatrix(&other->mPerspectiveProjection.mDeviceMatrix, &mPerspectiveProjection.mDeviceMatrix);
    other->mPerspectiveProjection.mDevicePosture = mPerspectiveProjection.mDevicePosture;
    other->mPerspectiveProjection.mDeviceZScale = mPerspectiveProjection.mDeviceZScale;
    other->mPerspectiveProjection.mDeviceZOffset = mPerspectiveProjection.mDeviceZOffset;
    other->mPerspectiveProjection.mNear = mPerspectiveProjection.mNear;
    other->mPerspectiveProjection.mFar = mPerspectiveProjection.mFar;
    other->mPerspectiveProjection.mAngle = mPerspectiveProjection.mAngle;
    other->mPerspectiveProjection.mFovySin = mPerspectiveProjection.mFovySin;
    other->mPerspectiveProjection.mFovyCos = mPerspectiveProjection.mFovyCos;
    other->mPerspectiveProjection.mFovyTan = mPerspectiveProjection.mFovyTan;
    other->mPerspectiveProjection.mAspect = mPerspectiveProjection.mAspect;
    other->mPerspectiveProjection.mOffset.x = mPerspectiveProjection.mOffset.x;
    other->mPerspectiveProjection.mOffset.y = mPerspectiveProjection.mOffset.y;
    copyMatrix(&other->mInverseViewMatrix, &mInverseViewMatrix);
    copyMatrix(&other->mDirectCamera.mMatrix, &mDirectCamera.mMatrix);
    copyMatrix(&other->mDirectCamera.mDirectMatrix, &mDirectCamera.mDirectMatrix);
    other->mDirectProjection.mIsDirty = mDirectProjection.mIsDirty;
    other->mDirectProjection.mIsDeviceDirty = mDirectProjection.mIsDeviceDirty;
    copyMatrix(&other->mDirectProjection.mMatrix, &mDirectProjection.mMatrix);
    copyMatrix(&other->mDirectProjection.mDeviceMatrix, &mDirectProjection.mDeviceMatrix);
    other->mDirectProjection.mDevicePosture = mDirectProjection.mDevicePosture;
    other->mDirectProjection.mDeviceZScale = mDirectProjection.mDeviceZScale;
    other->mDirectProjection.mDeviceZOffset = mDirectProjection.mDeviceZOffset;
    copyMatrix(&other->mDirectProjection.mDirectMatrix, &mDirectProjection.mDirectMatrix);
    other->mFlags = mFlags;
}
