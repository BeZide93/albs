#pragma once

#include "Types.hpp"

// One of the animations that an AnimRequest asks for.
// 0x18 bytes, as far as is known
class AnimRequestTrack
{
public:
    s32 mAnim; // 0
    f32 mStartFrame; // 4
    f32 mSpeed; // 8
    f32 mEndFrame; // C
    f32 mWeight; // 10
    s8 mLoops; // 14
    u8 unk15[0x3];
};
