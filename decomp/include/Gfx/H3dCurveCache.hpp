#pragma once

#include "Types.hpp"

// The frame is in 32nds, the slope in 256ths.
// 0x6 bytes, as far as is known
class H3dKeyUnifiedHermite48
{
public:
    u16 mFrame; // 0
    u16 mValue; // 2
    s16 mSlope; // 4
};
