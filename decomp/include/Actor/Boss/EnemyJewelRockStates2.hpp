#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002678DC_9A4;
struct S_00267A24_8EC;
struct S_00267BAC_510;

// 0x62 bytes, as far as is known
struct S_002678DC_9A4
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x1c bytes, as far as is known
struct S_00267A24_8EC
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x5 bytes, as far as is known
struct S_00267BAC_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

extern s32 sEnemyJewelRockBulletSpread;
extern sead::Vector3f sEnemyJewelRockFallOffset;
