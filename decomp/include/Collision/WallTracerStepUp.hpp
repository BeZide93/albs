#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00650A24_20;
struct S_00650A24_28;
struct S_00650A24_2C;
struct S_00650A24_2C_0;

// 0x4 bytes, as far as is known
struct S_00650A24_28
{
    u8 unk0[0x4];
};

// 0x6c bytes, as far as is known
struct S_00650A24_20
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    sead::Vector3f unk30; // 30
    sead::Vector3f unk3C; // 3C
    sead::Vector3f unk48; // 48
    sead::Vector3f unk54; // 54
    u8 unk60[0x8];
    f32 unk68; // 68
};

// 0xc bytes, as far as is known
struct S_00650A24_2C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00650A24_2C_0
{
    u8 unk0[0x4];
};
