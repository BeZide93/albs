#pragma once

#include "Types.hpp"

// The library's two waiting times, of which every source file has a copy of its own: 64-bit nanoseconds, -1 waits without an end and 0 not at all.
// 0x10 bytes, as far as is known
class TimeoutConstants
{
public:
    s32 mInfiniteLow; // 0
    s32 mInfiniteHigh; // 4
    s32 mZeroLow; // 8
    s32 mZeroHigh; // C
};
