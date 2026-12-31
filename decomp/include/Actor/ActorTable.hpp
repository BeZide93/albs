#pragma once

#include "Types.hpp"

struct S_001E5810;
struct S_001E5810_;
struct S_001E5810_0;
struct S_001E5810_2C8;
struct S_001E5810_2C8_0;
struct S_001E5810__4;

// 0x10 bytes, as far as is known
struct S_001E5810_
{
    s32 unk0; // 0
    S_001E5810__4* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x2d0 bytes, as far as is known
struct S_001E5810
{
    S_001E5810_0* unk0; // 0
    u8 unk4[0x2c4];
    S_001E5810_2C8* unk2C8; // 2C8
    s32 unk2CC; // 2CC
};

// 0x10 bytes, as far as is known
struct S_001E5810_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x14 bytes, as far as is known
struct S_001E5810_2C8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001E5810__4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E5810_2C8
{
    S_001E5810_2C8_0* unk0; // 0
};
