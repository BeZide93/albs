#pragma once

#include "Types.hpp"

// 0xc bytes, as far as is known
class RenderEnvironmentArg
{
public:
    s32 calcBufferSize(); // 003FA02C

    u16 mCameraNum; // 0
    u16 mLightSetNum; // 2
    u16 mFogNum; // 4
    u16 mExtraCommandSize; // 6
    bool mHasDefaults; // 8
    bool mIsBlendEnabled; // 9
    bool mHasLightCommands; // A
    bool mIsRightEye; // B
};
