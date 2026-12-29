#pragma once

#include "Types.hpp"

struct S_0047A84C_208;
struct S_0047A84C_208_1C;
struct S_0047A84C_208_1C_0;
struct S_0047A84C_208_1C_0_10;
struct S_0047A84C_210;
struct S_0047A84C_218;

// 0x20 bytes, as far as is known
struct S_0047A84C_208
{
    u8 unk0[0x1c];
    S_0047A84C_208_1C* unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_0047A84C_208_1C
{
    S_0047A84C_208_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0047A84C_208_1C_0
{
    u8 unk0[0x10];
    S_0047A84C_208_1C_0_10* unk10; // 10
};

// 0x68 bytes, as far as is known
struct S_0047A84C_208_1C_0_10
{
    u8 unk0[0x54];
    s32 unk54; // 54
    u8 unk58[0xc];
    s32 unk64; // 64
};

// 0x99 bytes, as far as is known
struct S_0047A84C_210
{
    u8 unk0[0x98];
    u8 unk98; // 98
};

// 0x81 bytes, as far as is known
struct S_0047A84C_218
{
    u8 unk0[0x80];
    u8 unk80; // 80
};
