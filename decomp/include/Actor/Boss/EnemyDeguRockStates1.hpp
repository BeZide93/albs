#pragma once

#include "Types.hpp"

struct S_00207CA8;
struct S_00207F20_510;
struct S_00207F20_8E4;
struct S_00207F20_8E4_14;

// 0x2c bytes, as far as is known
struct S_00207CA8
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x6 bytes, as far as is known
struct S_00207F20_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
    u8 unk5; // 5
};

// 0x18 bytes, as far as is known
struct S_00207F20_8E4
{
    u8 unk0[0x14];
    S_00207F20_8E4_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_00207F20_8E4_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

extern s32 sEnemyDeguRockLandTilt;
