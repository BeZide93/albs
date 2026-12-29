#pragma once

#include "Types.hpp"

// Bit 31 of the format is set for a w-buffer, bits 24 to 30 are the bits per depth value, the rest is the fixed offset.
// 0x10 bytes, as far as is known
class DepthRange
{
public:
    u32 mFormat; // 0
    u8 unk4[0x4];
    f32 mNear; // 8
    f32 mFar; // C
};
