#pragma once

#include "Camera/CameraRequest.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/CameraStackView.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class CameraParam;
class CameraShake;
class CameraStack;
class PlayerCameraInfo;

// A camera that blends from what it showed before to what the controller on top of its stack wants, and shakes.
// 0x1d8 bytes, as far as is known
class CameraBase : public sead::IDisposer
{
public:
    CameraBase(f32 f0, f32 f1, f32 f2, f32 f3); // 00121C24
    ~CameraBase(); // 00121DD0
    void skipBlend(); // 001215C0
    bool moveTo(CameraRequest* request, sead::Vector3f* target, CameraParam* param, s32 frames, s32 blendKind, sead::Vector3f* limit); // 00120FBC
    bool release(CameraRequest* request, s32 frames, s32 blendKind); // 001212EC
    void start(PlayerCameraInfo* player, s32 a2); // 001214F4
    void calc(PlayerCameraInfo* player); // 00121634
    s32 requestStairs(CameraRequest* request, bool isUp, bool isArrival); // 00121E7C

    sead::PerspectiveProjection mProjection; // 10
    CameraView mTargetView; // C8
    f32 mDistance; // E4
    f32 mFovy; // E8
    CameraView mStartView; // EC
    s32 mBlendKind; // 108
    s32 mBlendFrames; // 10C
    s32 mBlendDuration; // 110
    sead::LookAtCamera mLookAtCamera; // 114
    sead::Vector3f mShakenPosition; // 16C
    sead::Vector3f mShakenAt; // 178
    CameraShake* mShake; // 184
    s32 mHoldFlags; // 188
    StereoCameraParam mStartStereoParam; // 18C
    StereoCameraParam mStereoParam; // 198
    s32 mAngleX; // 1A4
    s32 mAngleY; // 1A8
    bool mBlendsAfterFade; // 1AC
    u8 unk1AD[0x3];
    sead::Vector3f mPosition; // 1B0
    sead::Vector3f mAt; // 1BC
    CameraStack* mStack; // 1C8
    StereoCameraParam mTargetStereoParam; // 1CC
};

inline CameraBase::~CameraBase()
{

}
