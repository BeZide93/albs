#pragma once

#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EaseOutAngle;
class EnemyRopeBase;
struct S_0021D924;
struct S_0021D9C8;
struct S_0021DA58;
struct S_0021DA68;
struct S_0021DA68_510;
struct S_0021DAA0;
struct S_0021DB54;
struct S_0021DBF0;
struct S_0021DC08;
struct S_0021DC08_A14;

// 0x8c4 bytes, as far as is known
struct S_0021D924
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x4d9];
    u8 unk8C1; // 8C1
    u8 unk8C2[0x2];
};

// 0x8f0 bytes, as far as is known
struct S_0021D9C8
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x1b4];
    s32 unk59C; // 59C
    u8 unk5A0[0x344];
    s32 unk8E4; // 8E4
    s32 unk8E8; // 8E8
    f32 unk8EC; // 8EC
};

// 0x5a0 bytes, as far as is known
struct S_0021DA58
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0x8e0 bytes, as far as is known
struct S_0021DA68
{
    u8 unk0[0x508];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_0021DA68_510* unk510; // 510
    u8 unk514[0x3a8];
    StateMachine<EnemyRopeBase> unk8BC; // 8BC
};

// 0x5 bytes, as far as is known
struct S_0021DA68_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0xa2c bytes, as far as is known
struct S_0021DAA0
{
    u8 unk0[0x3dc];
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d0];
    StateMachine<EnemyRopeBase> unk8BC; // 8BC
    u8 unk8E0[0x130];
    s32 unkA10; // A10
    EaseOutAngle* unkA14; // A14
    s32 unkA18; // A18
    s32 unkA1C; // A1C
    s32 unkA20; // A20
    u8 unkA24[0x4];
    f32 unkA28; // A28
};

// 0x8e0 bytes, as far as is known
struct S_0021DB54
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x1c0];
    s32 unk59C; // 59C
    u8 unk5A0[0x31c];
    StateMachine<EnemyRopeBase> unk8BC; // 8BC
};

// 0x3e8 bytes, as far as is known
struct S_0021DBF0
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
};

// 0xa30 bytes, as far as is known
struct S_0021DC08
{
    u8 unk0[0x3dc];
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x624];
    s32 unkA10; // A10
    S_0021DC08_A14* unkA14; // A14
    s32 unkA18; // A18
    s32 unkA1C; // A1C
    s32 unkA20; // A20
    u8 unkA24[0x4];
    f32 unkA28; // A28
    u8 unkA2C; // A2C
    u8 unkA2D[0x3];
};

// 0x1c bytes, as far as is known
struct S_0021DC08_A14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};
