#pragma once

#include "Types.hpp"

struct S_00194650;
struct S_0057559C_110;
struct S_0057559C_110_0;
struct S_0057559C_110_4;
struct S_0057559C_110_8;
struct S_006535CC_;
struct S_006535CC_0;

// 0x4d0 bytes, as far as is known
struct S_00194650
{
    u8 unk0[0x32];
    u16 unk32; // 32
    u8 unk34[0x49a];
    u8 unk4CE; // 4CE
    u8 unk4CF[0x1];
};

// 0x85 bytes, as far as is known
struct S_0057559C_110_0
{
    u8 unk0[0x84];
    u8 unk84; // 84
};

// 0x85 bytes, as far as is known
struct S_0057559C_110_4
{
    u8 unk0[0x84];
    u8 unk84; // 84
};

// 0x85 bytes, as far as is known
struct S_0057559C_110_8
{
    u8 unk0[0x84];
    u8 unk84; // 84
};

// 0xb4 bytes, as far as is known
struct S_006535CC_0
{
    u8 unk0[0xb0];
    s32 unkB0; // B0
};

// 0x4 bytes, as far as is known
struct S_006535CC_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0057559C_110
{
    S_0057559C_110_0* unk0; // 0
    S_0057559C_110_4* unk4; // 4
    S_0057559C_110_8* unk8; // 8
};

extern s32 cActorId_ObjPotShop;
