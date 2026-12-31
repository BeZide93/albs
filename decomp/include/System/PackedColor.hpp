#pragma once

#include "Types.hpp"

// A color as the library keeps it in a number, 0xRRGGBBAA: alpha comes first in memory. The graphics chip and the layouts have red first (sead::Color4u8).
// 0x4 bytes, as far as is known
class PackedColor
{
public:
    u8 a; // 0
    u8 b; // 1
    u8 g; // 2
    u8 r; // 3
};
