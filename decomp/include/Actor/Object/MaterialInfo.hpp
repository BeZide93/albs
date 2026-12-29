#pragma once

#include "Types.hpp"

// What passes through a collision material, and its name. In the flags, 2 lets sword beams and the hookshot through and 8 fire.
// 0x8 bytes, as far as is known
class MaterialInfo
{
public:
    u16 mPassFlags; // 0
    u8 unk2[0x2];
    const char* mName; // 4
};
