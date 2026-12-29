#pragma once

#include "Types.hpp"

struct S_00261694_10;
struct S_00261694_10_40C;
struct S_00261694_18;

// 0x15c bytes, as far as is known
struct S_00261694_18
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x410 bytes, as far as is known
struct S_00261694_10
{
    u8 unk0[0x40c];
    S_00261694_10_40C* unk40C; // 40C
};

// 0x168 bytes, as far as is known
struct S_00261694_10_40C
{
    u8 unk0[0x8c];
    s32 unk8C; // 8C
    u8 unk90[0xc];
    s32 unk9C; // 9C
    u8 unkA0[0xc];
    s32 unkAC; // AC
    u8 unkB0[0xb4];
    s32 unk164; // 164
};
