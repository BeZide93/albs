#pragma once

#include "Types.hpp"

// How the camera looks along the wall in the fight against Ganon, one for each value of PlayerCamera's mVsGanonIndex.
// 0x14 bytes, as far as is known
class VsGanonView
{
public:
    s32 mAngleX; // 0
    f32 mDistance; // 4
    f32 mFovy; // 8
    s32 mTurnSpeed; // C
    s32 mMaxAngle; // 10
};
