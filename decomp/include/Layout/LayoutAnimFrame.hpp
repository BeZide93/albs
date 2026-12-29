#pragma once

#include "Types.hpp"

struct S_0023194C;
struct S_0023194C_8;
struct S_0023194C_8_C;
struct S_002319B8_4;
struct S_002319B8_4C;
struct S_002319B8_4_0;
struct S_002319B8_70;
struct S_002319B8_8C;
struct S_002319B8_8C_0;

// 0x38 bytes, as far as is known
struct S_0023194C_8_C
{
    u8 unk0[0x10];
    S_0023194C* unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x20];
};

// 0x18 bytes, as far as is known
struct S_002319B8_4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_002319B8_4C
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_002319B8_8C_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x8 bytes, as far as is known
struct S_002319B8_70
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_0023194C_8
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_0023194C_8_C* unkC; // C
};

// 0x14 bytes, as far as is known
struct S_0023194C
{
    u8 unk0[0x2];
    s16 unk2; // 2
    u8 unk4[0x4];
    S_0023194C_8* unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_002319B8_4
{
    S_002319B8_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002319B8_8C
{
    S_002319B8_8C_0* unk0; // 0
};
