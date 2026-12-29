#pragma once

#include "Types.hpp"

// 0x8 bytes, as far as is known
class AtanTableEntry
{
public:
    s32 mAngle; // 0
    f32 mStep; // 4
};
