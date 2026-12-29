#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

// How each of the player's animations is played (sPlayerAnimInfos).
// 0x18 bytes, as far as is known
class PlayerAnimInfo
{
public:
    sead::SafeString mName; // 0
    bool mLoops; // 8
    u8 unk9[0x3];
    f32 mSpeed; // C
    f32 mStartFrame; // 10
    f32 mEndFrame; // 14
};
