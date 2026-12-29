#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00308B54;
struct S_0030906C_2C;
struct S_00309128;
struct S_00309128_2C;

// 0xc bytes, as far as is known
struct S_00308B54
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x34 bytes, as far as is known
struct S_00309128
{
    u8 unk0[0x10];
    sead::Vector3f unk10; // 10
    u8 unk1C[0x10];
    S_00309128_2C* unk2C; // 2C
    s32 unk30; // 30
};

// 0x2 bytes, as far as is known
struct S_0030906C_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0x2 bytes, as far as is known
struct S_00309128_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

extern s32 cActorId_MojWallBreakBigM;
extern s32 cActorId_MojWallBreakBigL;
extern s32 cActorId_MojWallBreakBigGanon;
