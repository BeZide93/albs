#pragma once

#include "Types.hpp"

// 0x8 bytes, as far as is known
class SharedWindowEntry
{
public:
    s32 mLayer; // 0
    s32 mCreate; // 4
};
