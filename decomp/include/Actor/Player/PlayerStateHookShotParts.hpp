#pragma once

#include "Types.hpp"

struct S_00341200;
struct S_003776F8_2C;
struct S_003776F8_30;
struct S_003776F8_34;
struct S_003776F8_48;
struct S_00559304;

// 0x28 bytes, as far as is known
struct S_003776F8_48
{
    u8 unk0[0x24];
    f32 unk24; // 24
};

// 0xc bytes, as far as is known
struct S_00341200
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00559304
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc4 bytes, as far as is known
struct S_003776F8_2C
{
    u8 unk0[0x42];
    s16 unk42; // 42
    u8 unk44[0x7e];
    s8 unkC2; // C2
    u8 unkC3[0x1];
};

// 0xc bytes, as far as is known
struct S_003776F8_30
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003776F8_34
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};
