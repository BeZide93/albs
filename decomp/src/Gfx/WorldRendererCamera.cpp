#include "Gfx/LookAtCamera.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/SinCos.hpp"
#include "Types.hpp"

void WorldRenderer::selectCamera(s32 screen, s32 list)
{
    StereoRenderCamera** p = &mCameras[0];
    StereoRenderCamera** p2 = &p[list];
    if (screen == 0) {
        if ((u32)list < 3) p = p2;
        StereoRenderCamera* p3 = *p;
        mCurrentCamera = p3;
        mViewCamera = p3->getCamera(true);
        mCurrentCamera->getEyeFrustum(&mEyeProjection, true, mNear, mFar);
        mProjection = &mEyeProjection;
        return;
    }
    if (screen == 1) {
        if ((u32)list < 3) p = p2;
        StereoRenderCamera* p4 = *p;
        mCurrentCamera = p4;
        mViewCamera = p4->getCamera(false);
        mCurrentCamera->getEyeFrustum(&mEyeProjection, false, mNear, mFar);
        mProjection = &mEyeProjection;
        return;
    }
    if (screen == 2) {
        StereoRenderCamera** p5 = &p[3];
        if ((u32)list < 3) p5 = &p5[list];
        StereoRenderCamera* p52 = *p5;
        mCurrentCamera = p52;
        mViewCamera = p52->getCamera(true);
        StereoRenderCamera* currentCamera = mCurrentCamera;
        mProjection = currentCamera->getProjection(true);
    }
}

void WorldRenderer::setLookAtCamera(sead::LookAtCamera* camera)
{
    StereoRenderCamera* cameras = mCameras[0];
    copyMatrix(&cameras->mLookAtCamera.mMatrix, &camera->mMatrix);
    cameras->mLookAtCamera.mPosition = camera->mPosition;
    cameras->mLookAtCamera.mAt = camera->mAt;
    cameras->mLookAtCamera.mUp = camera->mUp;
    cameras->mFlags &= ~1;
}
