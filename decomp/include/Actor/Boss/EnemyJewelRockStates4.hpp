#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0026A284_40C;
struct S_0026A284_40C_24;
struct S_0026A284_9A4;
struct S_0026A4D8_AC0;
struct S_0026A4D8_ACC;

// 0x28 bytes, as far as is known
struct S_0026A284_40C
{
    u8 unk0[0x24];
    S_0026A284_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_0026A284_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x64 bytes, as far as is known
struct S_0026A284_9A4
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    u8 unk30[0x31];
    u8 unk61; // 61
    u8 unk62[0x2];
};

// 0x4 bytes, as far as is known
struct S_0026A4D8_ACC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0026A4D8_AC0
{
    u8 unk0[0x4];
};

extern s32 sEnemyJewelRockRunMaxStep;
extern s32 sEnemyJewelRockFastRunMaxStep;
extern s32 sEnemyJewelRockRunMinStep;
extern sead::Vector3f sEnemyJewelRockAppearCameraOffset;
extern sead::Vector3f sEnemyJewelRockRunOffset;
