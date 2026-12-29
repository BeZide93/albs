#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Animator;
class EaseOutAngle;
class EnemyHinoxBase;
struct S_00262D1C;
struct S_00262D1C_40C;
struct S_00262D1C_40C_24;
struct S_00262F44;
struct S_00262F44_420;
struct S_00262FF8;
struct S_00262FF8_420;
struct S_00262FF8_A14;
struct S_00263124;
struct S_00263124_510;
struct S_0026324C;
struct S_0026324C_40C;
struct S_0026324C_40C_24;
struct S_00263548;
struct S_002635FC;

// 0xa44 bytes, as far as is known
struct S_00262D1C
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x118];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x20];
    S_00262D1C_40C* unk40C; // 40C
    u8 unk410[0x4ac];
    StateMachine<EnemyHinoxBase> unk8BC; // 8BC
    u8 unk8E0[0x158];
    s32 unkA38; // A38
    s32 unkA3C; // A3C
    s32 unkA40; // A40
};

// 0x28 bytes, as far as is known
struct S_00262D1C_40C
{
    u8 unk0[0x24];
    S_00262D1C_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00262D1C_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x8f0 bytes, as far as is known
struct S_00262F44
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x38];
    S_00262F44_420* unk420; // 420
    u8 unk424[0x178];
    s32 unk59C; // 59C
    u8 unk5A0[0x344];
    s32 unk8E4; // 8E4
    s32 unk8E8; // 8E8
    f32 unk8EC; // 8EC
};

// 0x32 bytes, as far as is known
struct S_00262F44_420
{
    u8 unk0[0x22];
    u8 unk22; // 22
    u8 unk23[0xd];
    u16 unk30; // 30
};

// 0xa58 bytes, as far as is known
struct S_00262FF8
{
    u8 unk0[0x3d0];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    sead::Vector3f unk3DC; // 3DC
    u8 unk3E8[0x38];
    S_00262FF8_420* unk420; // 420
    u8 unk424[0x178];
    s32 unk59C; // 59C
    u8 unk5A0[0x470];
    s32 unkA10; // A10
    S_00262FF8_A14* unkA14; // A14
    u8 unkA18[0xc];
    Animator* unkA24; // A24
    u8 unkA28[0x4];
    s32 unkA2C; // A2C
    s32 unkA30; // A30
    s32 unkA34; // A34
    u8 unkA38[0x10];
    u8 unkA48; // A48
    u8 unkA49[0x3];
    sead::Vector3f unkA4C; // A4C
};

// 0x8e0 bytes, as far as is known
struct S_00263124
{
    u8 unk0[0x508];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_00263124_510* unk510; // 510
    u8 unk514[0x88];
    s32 unk59C; // 59C
    u8 unk5A0[0x31c];
    StateMachine<EnemyHinoxBase> unk8BC; // 8BC
};

// 0x5 bytes, as far as is known
struct S_00263124_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0xa5c bytes, as far as is known
struct S_0026324C
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x100];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x1c];
    S_0026324C_40C* unk40C; // 40C
    u8 unk410[0x4ac];
    StateMachine<EnemyHinoxBase> unk8BC; // 8BC
    u8 unk8E0[0x4];
    s32 unk8E4; // 8E4
    s32 unk8E8; // 8E8
    f32 unk8EC; // 8EC
    u8 unk8F0[0x120];
    s32 unkA10; // A10
    u8 unkA14[0x10];
    s32 unkA24; // A24
    u8 unkA28[0x14];
    s32 unkA3C; // A3C
    s32 unkA40; // A40
    u8 unkA44[0x4];
    u8 unkA48; // A48
    u8 unkA49[0xf];
    u8 unkA58; // A58
    u8 unkA59[0x3];
};

// 0x28 bytes, as far as is known
struct S_0026324C_40C
{
    u8 unk0[0x24];
    S_0026324C_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_0026324C_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xa4c bytes, as far as is known
struct S_00263548
{
    u8 unk0[0x3dc];
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d0];
    StateMachine<EnemyHinoxBase> unk8BC; // 8BC
    u8 unk8E0[0x130];
    s32 unkA10; // A10
    EaseOutAngle* unkA14; // A14
    s32 unkA18; // A18
    s32 unkA1C; // A1C
    s32 unkA20; // A20
    u8 unkA24[0x4];
    f32 unkA28; // A28
    u8 unkA2C[0x1c];
    u8 unkA48; // A48
    u8 unkA49[0x3];
};

// 0x5a0 bytes, as far as is known
struct S_002635FC
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x1b4];
    s32 unk59C; // 59C
};

// 0x32 bytes, as far as is known
struct S_00262FF8_420
{
    u8 unk0[0x22];
    u8 unk22; // 22
    u8 unk23[0xd];
    u16 unk30; // 30
};

// 0x14 bytes, as far as is known
struct S_00262FF8_A14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
};

extern s32 cActorId_EnemyHinox;
