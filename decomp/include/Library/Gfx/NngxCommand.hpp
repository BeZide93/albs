#pragma once

#include "Types.hpp"

namespace nngx { class Command; }

// Writes a value to a register of the graphics chip; the header holds the register, the bytes to write and how many values follow.
// 0x8 bytes, as far as is known
class nngx::Command
{
public:
    s32 mValue; // 0
    s32 mHeader; // 4
};
