// Random numbers: Marsaglia's xorshift with 128 bits of state.
#pragma once

#include "Types.hpp"

namespace sead {

class Random
{
public:
    /// Starts it from the clock.
    void init();
    /// Starts it from a number.
    void init(u32 seed);
    void init(u32 x, u32 y, u32 z, u32 w);

    /// Any number.
    u32 getU32();

    /// A number below max.
    u32 getU32(u32 max) { return (u32)(((u64)getU32() * max) >> 32); }

    /// A number from 0 to 1 (never 1 itself).
    f32 getF32() { return getU32() * 2.3283064365386963e-10f; }

    u32 mX;     // 0
    u32 mY;     // 4
    u32 mZ;     // 8
    u32 mW;     // C
};

} // namespace sead

/// The one that the game itself uses.
sead::Random* getRandom();
