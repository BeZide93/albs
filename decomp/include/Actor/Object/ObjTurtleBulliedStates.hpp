#pragma once

#include "Types.hpp"

struct S_0031A710_444;
struct S_0031A710_444_14;
struct S_0031A7E8_454;
struct S_0031A7E8_454_0;

// 0x18 bytes, as far as is known
struct S_0031A710_444
{
    u8 unk0[0x14];
    S_0031A710_444_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_0031A7E8_454_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x20 bytes, as far as is known
struct S_0031A710_444_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x4 bytes, as far as is known
struct S_0031A7E8_454
{
    S_0031A7E8_454_0* unk0; // 0
};
