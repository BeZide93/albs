#pragma once

#include "Types.hpp"

struct S_0014F804;
struct S_0054012C_10;
struct S_0054012C_48;
struct S_0054012C_48_30;

// 0x4 bytes, as far as is known
struct S_0014F804
{
    s32 unk0; // 0
};

// 0x5b4 bytes, as far as is known
struct S_0054012C_10
{
    u8 unk0[0x5b0];
    s32 unk5B0; // 5B0
};

// 0x8 bytes, as far as is known
struct S_0054012C_48_30
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0x84 bytes, as far as is known
struct S_0054012C_48
{
    u8 unk0[0x30];
    S_0054012C_48_30* unk30; // 30
    u8 unk34[0x44];
    f32 unk78; // 78
    u8 unk7C[0x4];
    f32 unk80; // 80
};

bool startShieldCooldown(s32* actorId); // 0014F804
