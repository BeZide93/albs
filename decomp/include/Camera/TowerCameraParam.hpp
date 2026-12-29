#pragma once

#include "Types.hpp"

// How the player's camera turns around a tower (TagTowerCamera).
// 0x40 bytes, as far as is known
class TowerCameraParam
{
public:
    s32 mAngleX; // 0
    f32 mDistance; // 4
    f32 mAtHeight; // 8
    f32 mLowAtHeight; // C
    f32 mDistanceStep; // 10
    s32 mTurnSpeed; // 14
    f32 mFullTurnPlayerSpeed; // 18
    f32 mInnerRadius; // 1C
    f32 mOuterRadius; // 20
    f32 mTurnRateStep; // 24
    s32 mSlowAngle; // 28
    s32 mOppositeSlowAngle; // 2C
    s32 mAngleYOffset; // 30
    f32 mBottomHeight; // 34
    f32 mBlendHeight; // 38
    s32 mBottomAngleY; // 3C
};
