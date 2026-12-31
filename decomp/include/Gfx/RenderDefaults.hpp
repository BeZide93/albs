#pragma once

#include "Gfx/RenderDefaultSlot.hpp"
#include "Types.hpp"

// What applies where a material says nothing, and the commands that set it.
// 0x4c bytes, as far as is known
class RenderDefaults
{
public:
    RenderDefaults() : mCommands(NULL), mCommandNum(0) { for (s32 i = 0; i < 7; i++) mSlots[i].reset(i < 3 ? 0 : 1); }
    u8 unk0[0xc];
    u32* mCommands; // C
    s32 mCommandNum; // 10
    RenderDefaultSlot mSlots[7]; // 14
};
