#pragma once

#include "Types.hpp"

// Ready-made commands for the graphics chip that set up how a text's letters are colored.
// 0x8 bytes, as far as is known
class MaterialCommands
{
public:
    u32* mCommands; // 0
    s32 mSize; // 4
};
