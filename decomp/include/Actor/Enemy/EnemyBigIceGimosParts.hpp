#pragma once

#include "System/SafeString.hpp"
#include "System/StateMachineEnemyBigIceGimos.hpp"
#include "Types.hpp"

class EnemyParam;
struct S_002E4B50_8C4;
struct S_002E4CC8__2C;
struct S_002E5268_8F8;
struct S_002E5308;
struct S_002E5378;
struct S_002E5460_430;
struct S_002E5460_8BC;
struct S_002E5460_8C4;
struct S_002E5460_8C8;
struct S_002E5460_8D8;
struct S_002E5460_8E4;
struct S_002E5460_8E8;
struct S_002E5460_8EC;

// 0x45 bytes, as far as is known
struct S_002E4B50_8C4
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x8f0 bytes, as far as is known
struct S_002E5308
{
    u8 unk0[0x4f0];
    f32 unk4F0; // 4F0
    u8 unk4F4[0x4];
    f32 unk4F8; // 4F8
    u8 unk4FC[0x3d0];
    S_00663E64_ unk8CC; // 8CC
};

// 0x90c bytes, as far as is known
struct S_002E5378
{
    u8 unk0[0x8];
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    u8 unk14[0x1a];
    u16 unk2E; // 2E
    u8 unk30[0x3a4];
    s32 unk3D4; // 3D4
    u8 unk3D8[0x4f4];
    S_00663E64_ unk8CC; // 8CC
    u8 unk8F0[0x18];
    s32 unk908; // 908
};

// 0x48 bytes, as far as is known
struct S_002E5460_8E4
{
    f32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x40];
};

// 0x20 bytes, as far as is known
struct S_002E5460_8D8
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_002E5460_430
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x2a bytes, as far as is known
struct S_002E5460_8BC
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_002E4CC8__2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
    u8 unk2[0x1];
    u8 unk3; // 3
};

// 0x4 bytes, as far as is known
struct S_002E5268_8F8
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_002E5460_8C4
{
    u8 unk0[0x18];
    S_002E5460_8BC* unk18; // 18
    u8 unk1C[0x10];
    u16 unk2C; // 2C
    u8 unk2E[0x2];
};

// 0x62 bytes, as far as is known
struct S_002E5460_8C8
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x48 bytes, as far as is known
struct S_002E5460_8E8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x48 bytes, as far as is known
struct S_002E5460_8EC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
};

extern sead::SafeString sEnemyBigIceGimosAnimNames[5];
extern EnemyParam sEnemyBigIceGimosParam;
