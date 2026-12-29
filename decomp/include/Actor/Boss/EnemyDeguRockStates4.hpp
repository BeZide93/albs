#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0020BE2C_40C;
struct S_0020BE2C_D3C;

// 0x134 bytes, as far as is known
struct S_0020BE2C_40C
{
    u8 unk0[0x104];
    sead::Matrix34f unk104; // 104
};

// 0x40 bytes, as far as is known
struct S_0020BE2C_D3C
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x1c];
    s32 unk3C; // 3C
};
