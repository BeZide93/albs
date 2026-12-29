#pragma once

#include "Types.hpp"

namespace sead { class BitFlag32; }

// 32 flags.
// 0x4 bytes, as far as is known
class sead::BitFlag32
{
public:
    BitFlag32(); // 0010BE38

    u32 mBits; // 0
};
