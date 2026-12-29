#pragma once

#include "Types.hpp"

// What the damage states are asked with (PlayerStateDamage).
// 0x14 bytes, as far as is known
class PlayerDamageArg
{
public:
    s32 mAngle; // 0
    f32 mSpeed; // 4
    bool mIsBlinkOff; // 8
    bool mCanFlutter; // 9
    bool mIsHarmless; // A
    u8 unkB[0x1];
    s32 mActorId; // C
    s32 mLikeLikeDamage; // 10
};
