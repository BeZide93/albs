#pragma once

#include "Types.hpp"

// A value that is pulled to a target and swings past it.
// 0x8 bytes, as far as is known
class Spring
{
public:
    Spring(); // 0014D9C4
    void update(f32 target, f32 rate, f32 damping); // 0014D994
    void reset(f32 value); // 0014D9B4

    f32 mValue; // 0
    f32 mVelocity; // 4
};
