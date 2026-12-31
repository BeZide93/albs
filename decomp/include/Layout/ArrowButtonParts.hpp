#pragma once

#include "Types.hpp"

struct S_00376774_14;
struct S_00376774_1C;
struct S_00376774_1C_0;
struct S_00376774_1C_0_10;

// 0x14 bytes, as far as is known
struct S_00376774_1C_0
{
    u8 unk0[0x10];
    S_00376774_1C_0_10* unk10; // 10
};

// 0x74 bytes, as far as is known
struct S_00376774_1C
{
    S_00376774_1C_0* unk0; // 0
    u8 unk4[0x6c];
    u8 unk70; // 70
    u8 unk71[0x3];
};

// 0x45 bytes, as far as is known
struct S_00376774_1C_0_10
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x18 bytes, as far as is known
struct S_00376774_14
{
    u8 unk0[0x16];
    u16 unk16; // 16
};
