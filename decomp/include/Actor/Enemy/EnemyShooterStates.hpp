#pragma once

#include "System/StateMachineEnemyKodongo.hpp"
#include "Types.hpp"

struct S_001AE2F4;
struct S_001AE2F4_994;
struct S_001AE3F4;
struct S_001AE3F4_994;
struct S_001AE3F4_9A0;

// 0x9e4 bytes, as far as is known
struct S_001AE2F4
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x104];
    f32 unk3D4; // 3D4
    u8 unk3D8[0x10];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x520];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0x64];
    S_001AE2F4_994* unk994; // 994
    u8 unk998[0x38];
    s32 unk9D0; // 9D0
    u8 unk9D4[0x4];
    f32 unk9D8; // 9D8
    s32 unk9DC; // 9DC
    u8 unk9E0; // 9E0
    u8 unk9E1[0x3];
};

// 0xc bytes, as far as is known
struct S_001AE2F4_994
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x9e4 bytes, as far as is known
struct S_001AE3F4
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x118];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x520];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0x64];
    S_001AE3F4_994* unk994; // 994
    u8 unk998[0x8];
    S_001AE3F4_9A0* unk9A0; // 9A0
    u8 unk9A4[0x2c];
    s32 unk9D0; // 9D0
    u8 unk9D4[0x4];
    f32 unk9D8; // 9D8
    s32 unk9DC; // 9DC
    u8 unk9E0; // 9E0
    u8 unk9E1[0x3];
};

// 0xc bytes, as far as is known
struct S_001AE3F4_994
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x62 bytes, as far as is known
struct S_001AE3F4_9A0
{
    u8 unk0[0x61];
    u8 unk61; // 61
};
