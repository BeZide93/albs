#pragma once

#include "Types.hpp"

struct S_0014B1B0_0;
struct S_0014B1B0_1C;
struct S_0014B1B0_1C0;
struct S_0014B1B0_1C0_0;
struct S_0014B1B0_1C_0;
struct S_0014B1B0_1C_0_10;
struct S_0014B1B0_1D0;

// 0x2c bytes, as far as is known
struct S_0014B1B0_1C0_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_0014B1B0_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_0014B1B0_1C
{
    S_0014B1B0_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0014B1B0_1C_0
{
    u8 unk0[0x10];
    S_0014B1B0_1C_0_10* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0014B1B0_1C0
{
    S_0014B1B0_1C0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0014B1B0_1D0
{
    u8 unk0[0x4];
};

// 0x48 bytes, as far as is known
struct S_0014B1B0_1C_0_10
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x1c];
    u8 unk44; // 44
    u8 unk45[0x3];
};
