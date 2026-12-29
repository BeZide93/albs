#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x6c bytes, as far as is known
class RenderEnvironmentCamera
{
public:
    u8 mFlags; // 0
    u8 mProjectionKind; // 1
    u8 unk2[0x2];
    sead::Matrix34f mProjection; // 4
    sead::Matrix34f mView; // 34
    f32 mNear; // 64
    f32 mFar; // 68
};
