#pragma once

#include "Types.hpp"

struct S_C_006F6E1C_10;
struct S_C_006F6E1C_10_0;
struct S_C_006F6E1C_4;
struct S_C_006F6E1C_4_0;
struct S_C_006F6E1C_8;
struct S_C_006F6E1C_8_0;
struct S_C_006F6E1C_C;
struct S_C_006F6E1C_C_0;

// 0x14 bytes, as far as is known
struct S_C_006F6E1C_4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_C_006F6E1C_C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_C_006F6E1C_8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_C_006F6E1C_10_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_006F6E1C_4
{
    S_C_006F6E1C_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F6E1C_8
{
    S_C_006F6E1C_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F6E1C_C
{
    S_C_006F6E1C_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F6E1C_10
{
    S_C_006F6E1C_10_0* unk0; // 0
};
