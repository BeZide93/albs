#pragma once

#include "Types.hpp"

struct S_00260250_0;
struct S_00260250_40;
struct S_002604BC_24;
struct S_002604BC_28;
struct S_002604BC_2C;
struct S_002604BC_54;
struct S_002604BC_C;
struct S_00260848_0;

// 0xc bytes, as far as is known
struct S_00260250_40
{
    s32 unk0; // 0
    u8 unk4[0x8];
};

// 0x10 bytes, as far as is known
struct S_00260250_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x14 bytes, as far as is known
struct S_00260848_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_002604BC_24
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x8];
};

// 0x4 bytes, as far as is known
struct S_002604BC_C
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_002604BC_2C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002604BC_28
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x45 bytes, as far as is known
struct S_002604BC_54
{
    u8 unk0[0x44];
    u8 unk44; // 44
};
