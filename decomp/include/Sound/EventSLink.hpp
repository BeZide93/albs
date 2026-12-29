#pragma once

#include "Types.hpp"

struct S_004A6DE0_1C;
struct S_004A6DE0_1C_8;
struct S_004A6DE0_1C_8_24;
struct S_004A6DE0_1C_8_24_0;
struct S_004A6DE0_20;
struct S_004A6DE0_20_0;

// 0x8 bytes, as far as is known
struct S_004A6DE0_20_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_004A6DE0_1C_8
{
    u8 unk0[0x24];
    S_004A6DE0_1C_8_24* unk24; // 24
};

// 0xc bytes, as far as is known
struct S_004A6DE0_1C_8_24_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_004A6DE0_20
{
    S_004A6DE0_20_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_004A6DE0_1C
{
    u8 unk0[0x8];
    S_004A6DE0_1C_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_004A6DE0_1C_8_24
{
    S_004A6DE0_1C_8_24_0* unk0; // 0
};
