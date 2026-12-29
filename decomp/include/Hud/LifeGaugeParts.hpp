#pragma once

#include "Types.hpp"

struct S_002326C0_C;
struct S_002326C0_C_0;
struct S_002326C0__0;
struct S_002326C0__AC;
struct S_0026E6DC;
struct S_004A523C_0;

// 0x4 bytes, as far as is known
struct S_002326C0_C
{
    S_002326C0_C_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_002326C0__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_004A523C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x24 bytes, as far as is known
struct S_002326C0__AC
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0xc4 bytes, as far as is known
struct S_002326C0_C_0
{
    u8 unk0[0xb0];
    s32 unkB0; // B0
    u8 unkB4[0xc];
    u8 unkC0; // C0
    u8 unkC1[0x3];
};

// 0x4 bytes, as far as is known
struct S_0026E6DC
{
    u8 unk0[0x4];
};

extern s32 sPartsPaneTypeInfo;
