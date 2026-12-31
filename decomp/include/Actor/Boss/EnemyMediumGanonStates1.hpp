#pragma once

#include "Types.hpp"

struct S_002EBA30_B0C;
struct S_002EBA30_DB4;
struct S_002EBA30_DB4_14;

// 0x18 bytes, as far as is known
struct S_002EBA30_DB4
{
    u8 unk0[0x14];
    S_002EBA30_DB4_14* unk14; // 14
};

// 0x20 bytes, as far as is known
struct S_002EBA30_DB4_14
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
struct S_002EBA30_B0C
{
    u8 unk0[0x4];
};

extern s32 sMediumGanonWallAttackPhaseSpeed;
