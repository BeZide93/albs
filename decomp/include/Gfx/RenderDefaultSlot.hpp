#pragma once

#include "Types.hpp"

// 0x8 bytes, as far as is known
class RenderDefaultSlot
{
public:
    void reset(u8 a1) { unk0 = a1; unk1 = 2; unk2 = 0xFF; unk3 = 0xFF; unk4 = 0; }
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    s32 unk4; // 4
};
