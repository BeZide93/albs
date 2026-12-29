#pragma once

#include "Types.hpp"

struct S_001683EC;
struct S_0023248C;
struct S_0023248C_0;

// 0x4 bytes, as far as is known
struct S_0023248C
{
    S_0023248C_0* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_0023248C_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x10 bytes, as far as is known
struct S_001683EC
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};
