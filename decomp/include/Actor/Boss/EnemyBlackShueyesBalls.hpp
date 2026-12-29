#pragma once

#include "Types.hpp"

class RailPoint;
struct S_00328BA4_A98_28;
struct S_00328BA4_A98_28_9C;
struct S_00328BA4_A98_28_9C_0;
struct S_00328BA4_A98_28_A8;
struct S_00328BA4_A98_28_A8_0;
struct S_00328BA4_C60;
struct S_00328BA4_C64;

// 0x4 bytes, as far as is known
struct S_00328BA4_C60
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00328BA4_C64
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00328BA4_A98_28_9C
{
    S_00328BA4_A98_28_9C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00328BA4_A98_28_A8
{
    S_00328BA4_A98_28_A8_0* unk0; // 0
};

// 0xac bytes, as far as is known
struct S_00328BA4_A98_28
{
    RailPoint* unk0; // 0
    u8 unk4[0x14];
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    u8 unk24[0x70];
    s32 unk94; // 94
    u8 unk98[0x4];
    S_00328BA4_A98_28_9C* unk9C; // 9C
    s32 unkA0; // A0
    u8 unkA4[0x4];
    S_00328BA4_A98_28_A8* unkA8; // A8
};

// 0x24 bytes, as far as is known
struct S_00328BA4_A98_28_9C_0
{
    u8 unk0[0x18];
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x24 bytes, as far as is known
struct S_00328BA4_A98_28_A8_0
{
    u8 unk0[0x18];
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
};
