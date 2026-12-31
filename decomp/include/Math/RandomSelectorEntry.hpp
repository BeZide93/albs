#pragma once

#include "Types.hpp"

// 0x8 bytes, as far as is known
class RandomSelectorEntry
{
public:
    s32 mValue; // 0
    f32 mWeight; // 4
};
