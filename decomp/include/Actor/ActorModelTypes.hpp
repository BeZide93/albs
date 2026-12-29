#pragma once

#include "Types.hpp"

class Drawable;
struct S_C_006EBEF0_1C;
struct S_C_006EBEF0_48;
struct S_C_006EBEF0_54;
struct S_C_006EBEF0_54_0;
struct S_C_006EBEF0_5C;
struct S_C_006EBEF0_64;
struct S_C_006EBEF0_68;
struct S_C_006EBEF0_70;

// 0x4 bytes, as far as is known
struct S_C_006EBEF0_64
{
    Drawable* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006EBEF0_5C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006EBEF0_70
{
    Drawable* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006EBEF0_68
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006EBEF0_54
{
    S_C_006EBEF0_54_0* unk0; // 0
    s32 unk4; // 4
};

// 0x34 bytes, as far as is known
struct S_C_006EBEF0_54_0
{
    u8 unk0[0x23];
    u8 unk23; // 23
    u8 unk24[0x8];
    s32 unk2C; // 2C
    s32 unk30; // 30
};

// 0xc bytes, as far as is known
struct S_C_006EBEF0_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_C_006EBEF0_48
{
    u8 unk0[0x8];
    s32 unk8; // 8
};
