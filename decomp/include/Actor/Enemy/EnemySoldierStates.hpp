#pragma once

#include "Math/Vector.hpp"
#include "System/StateMachineEnemyKodongo.hpp"
#include "Types.hpp"

struct S_001B0854;
struct S_001B0878;
struct S_001B0878_9B8;
struct S_001B089C;
struct S_001B089C_9B8;

// 0xa20 bytes, as far as is known
struct S_001B0854
{
    u8 unk0[0x90c];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0xec];
    s32 unkA1C; // A1C
};

// 0x9bc bytes, as far as is known
struct S_001B0878
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x344];
    s32 unk8E4; // 8E4
    u8 unk8E8[0x21];
    u8 unk909; // 909
    u8 unk90A[0xae];
    S_001B0878_9B8* unk9B8; // 9B8
};

// 0x4 bytes, as far as is known
struct S_001B0878_9B8
{
    s32 unk0; // 0
};

// 0xa30 bytes, as far as is known
struct S_001B089C
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x1c0];
    s32 unk59C; // 59C
    u8 unk5A0[0x330];
    s32 unk8D0; // 8D0
    s32 unk8D4; // 8D4
    s32 unk8D8; // 8D8
    u8 unk8DC[0x8];
    f32 unk8E4; // 8E4
    u8 unk8E8[0x21];
    u8 unk909; // 909
    u8 unk90A[0x56];
    sead::Vector3f unk960; // 960
    u8 unk96C[0x10];
    s32 unk97C; // 97C
    u8 unk980[0x38];
    S_001B089C_9B8* unk9B8; // 9B8
    u8 unk9BC[0x60];
    s32 unkA1C; // A1C
    s32 unkA20; // A20
    u8 unkA24[0x8];
    s32 unkA2C; // A2C
};

// 0x8 bytes, as far as is known
struct S_001B089C_9B8
{
    u8 unk0[0x4];
    f32 unk4; // 4
};
