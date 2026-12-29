#pragma once

#include "Types.hpp"

struct S_0058DDB0_12C;
struct S_0058DDB0_12C_28;
struct S_0058DDB0_20;
struct S_0058DDB0_F0;
struct S_0058DEA4;

// 0xc6 bytes, as far as is known
struct S_0058DDB0_F0
{
    u8 unk0[0xc5];
    u8 unkC5; // C5
};

// 0x2c bytes, as far as is known
struct S_0058DDB0_12C
{
    u8 unk0[0x28];
    S_0058DDB0_12C_28* unk28; // 28
};

// 0x89 bytes, as far as is known
struct S_0058DDB0_20
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x79];
    u8 unk88; // 88
};

// 0xf bytes, as far as is known
struct S_0058DDB0_12C_28
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// 0x16d bytes, as far as is known
struct S_0058DEA4
{
    u8 unk0[0x16c];
    s8 unk16C; // 16C
};
