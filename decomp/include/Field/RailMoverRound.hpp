#pragma once

#include "System/StateMachineEnemyRupeeLike.hpp"
#include "Types.hpp"

struct S_00273CF4;
struct S_00273CF4_C;
struct S_00273CF4_C_9C;
struct S_00273CF4_C_A8;
struct S_00273CF4_C_AC;
struct S_00273CF4_C_AC_28;

// 0x88 bytes, as far as is known
struct S_00273CF4
{
    u8 unk0[0x8];
    S_00273CF4_C* unk8; // 8
    S_00273CF4_C* unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    u16 unk20; // 20
    u16 unk22; // 22
    s32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x33];
    S_00660CE8 unk64; // 64
};

// 0x4 bytes, as far as is known
struct S_00273CF4_C_A8
{
    S_00273CF4_C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00273CF4_C_9C
{
    S_00273CF4_C* unk0; // 0
};

// 0xb4 bytes, as far as is known
struct S_00273CF4_C
{
    u8 unk0[0x40];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x44];
    s32 unk94; // 94
    u8 unk98[0x4];
    S_00273CF4_C_9C* unk9C; // 9C
    s32 unkA0; // A0
    u8 unkA4[0x4];
    S_00273CF4_C_A8* unkA8; // A8
    S_00273CF4_C_AC* unkAC; // AC
    u8 unkB0; // B0
    u8 unkB1; // B1
    u8 unkB2[0x2];
};

// 0x2c bytes, as far as is known
struct S_00273CF4_C_AC
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_00273CF4_C_AC_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_00273CF4_C_AC_28
{
    S_00273CF4_C* unk0; // 0
};
