#pragma once

#include "Camera/CameraStackPush.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// How the camera looks at a point: from which angle and how far away, and over how many frames it gets there and back.
// 0x2c bytes, as far as is known
class CameraParam
{
public:
    f32 mFovy; // 0
    s32 mAngleX; // 4
    s32 mAngleY; // 8
    f32 mDistance; // C
    StereoCameraParam mStereoParam; // 10
    sead::Vector3f mAtOffset; // 1C
    u16 mStartFrames; // 28
    u16 mEndFrames; // 2A
};
