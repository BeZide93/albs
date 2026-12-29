#pragma once

#include "Types.hpp"

// From which state to which the player goes, with what the new one was asked with.
// 0x28 bytes, as far as is known
class PlayerStateChange
{
public:
    s16 mPrevState; // 0
    s16 mState; // 2
    u8 mPrevGroup; // 4
    u8 mGroup; // 5
    u8 unk6[0x2];
    s32 mArg[8]; // 8
};
