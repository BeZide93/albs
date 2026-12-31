#pragma once

#include "Camera/CameraStackPush.hpp"
#include "Gfx/CameraAxes.hpp"
#include "Gfx/RenderCamera.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class Camera; }
namespace sead { class FrustumProjection; }
namespace sead { class Projection; }

// 0x80c bytes
class StereoRenderCamera : public RenderCamera
{
public:
    SEAD_RTTI_OVERRIDE(StereoRenderCamera, RenderCamera);
    StereoRenderCamera(); // 00388254
    ~StereoRenderCamera(); // 003882C0
    virtual void updateMatrices(); // 003880E8 v10
    virtual void copyFrom(RenderCamera* other); // 0055A3DC v14
    virtual sead::Camera* getCamera(bool isLeftEye); // 0055A3C8 v18
    virtual sead::Projection* getProjection(bool isLeftEye); // 0055A3B0 v20
    virtual void setDefaultProjection(); // 00388090 v28
    void getEyeFrustum(sead::FrustumProjection* frustum, bool isLeftEye, f32 near, f32 far); // 0055A478

    sead::StereoCamera mStereoCamera; // 528
    StereoCameraParam mStereoParam; // 7F8
    f32 mNear; // 804
    f32 mFar; // 808
};
