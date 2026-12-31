#pragma once

#include "Types.hpp"

struct S_0058E918;
struct S_0058E918_10;
struct S_0058E918_10_0;

// 0x14 bytes, as far as is known
struct S_0058E918
{
    s32 unk0; // 0
    u8 unk4[0xc];
    S_0058E918_10* unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_0058E918_10_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0058E918_10
{
    S_0058E918_10_0* unk0; // 0
};

s32 func_0058E918(S_0058E918* a0); // 0058E918

extern u8 data_006CE0A4[];
