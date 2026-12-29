#include "Gfx/WorldRendererView.hpp"

#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Camera/CameraWorldToCamera.hpp"
#include "Camera/DirectCamera.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::Camera* WorldRenderer::getViewCamera()
{
    StereoRenderCamera* cameras = mCameras[0];
    return (s32)(cameras->mFlags & 1) != 0 ? (sead::Camera*)&cameras->mDirectCamera : (sead::Camera*)&cameras->mLookAtCamera;
}

sead::DirectProjection* WorldRenderer::getMainProjection()
{
    StereoRenderCamera* cameras = mCameras[0];
    return (s32)(cameras->mFlags & 2) != 0 ? &cameras->mDirectProjection : (sead::DirectProjection*)&cameras->mPerspectiveProjection;
}

sead::Matrix33f* WorldRenderer::makeTiltMatrix(sead::Matrix33f* out, sead::Vector3f* front, f32 backRate, f32 frontRate)
{
    sead::Quatf quat;
    if (mTiltAngle != 0) {
        f32 tiltRate2 = getTiltRate(front, backRate, frontRate);
        if (bits(tiltRate2) != 0x3F800000) {
            f32 exactAngle = (f32)mTiltAngle * tiltRate2;
            s32 angle = toInt(exactAngle);
            if ((f32)angle != exactAngle && !(0.0f <= exactAngle)) angle--;
            makeQuat(&quat, &mTiltAxis, angle);
            makeMatrix(out, &quat);
            return out;
        }
    }
    copyMatrix(out, &mTiltMatrix);
    return out;
}

sead::Matrix34f* WorldRenderer::getViewMatrix()
{
    StereoRenderCamera* cameras = mCameras[0];
    return &((s32)(cameras->mFlags & 1) != 0 ? &cameras->mDirectCamera : (sead::DirectCamera*)&cameras->mLookAtCamera)->mMatrix;
}

bool isSphereInView(WorldRenderer* view, sead::Vector3f* center, f32 radius)
{
    f32 x = center->x;
    u8 planeNum = view->mFrustum.mPlaneNum;
    f32 y = center->y;
    f32 z = center->z;
    s32 i = 0;
    if (planeNum > 0) {
        for (;;) {
            Plane* plane = &view->mFrustum.mPlanes[i];
            if (radius < plane->mNormal.y * y + plane->mNormal.z * z + (plane->mDistance + plane->mNormal.x * x)) break;
            i++;
            if (planeNum <= i) return true;
        }
        return false;
    }
    return true;
}
