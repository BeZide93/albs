#pragma once

#include "Gfx/LightMgr.hpp"
#include "Gfx/S_001150CC.hpp"
#include "Types.hpp"

// 0xfec bytes, as far as is known
struct S_00561C34
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_001150CC unk8; // 8
    u8 unk3C[0x4];
    LightMgr unk40; // 40
};
