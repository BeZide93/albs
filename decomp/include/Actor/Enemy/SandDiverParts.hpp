#pragma once

#include "Actor/Enemy/EnemyLeeverSandDiver.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003C2668;
struct S_003C2698;
struct S_003C26D0;
struct S_003C26D0_;
struct S_003C2828;
struct S_003C2828_;
struct S_003C2D00;

// 0x958 bytes, as far as is known
struct S_003C2668
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x340];
    EnemyLeeverSandDiver unk8E0; // 8E0
};

// 0xb40 bytes, as far as is known
struct S_003C2698
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x340];
    EnemyLeeverSandDiver unk8E0; // 8E0
    u8 unk958[0x1e5];
    u8 unkB3D; // B3D
    u8 unkB3E[0x2];
};

// 0x2c bytes, as far as is known
struct S_003C26D0_
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x14];
    u16 unk20; // 20
    u8 unk22[0x6];
    s32 unk28; // 28
};

// 0x78 bytes, as far as is known
struct S_003C26D0
{
    u8 unk0[0x38];
    s32 unk38; // 38
    u8 unk3C[0x34];
    u8 unk70; // 70
    u8 unk71; // 71
    u8 unk72; // 72
    u8 unk73[0x4];
    u8 unk77; // 77
};

// 0x34 bytes, as far as is known
struct S_003C2828_
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x78 bytes, as far as is known
struct S_003C2828
{
    s32* unk0; // 0
    u8 unk4[0x28];
    s32 unk2C; // 2C
    u8 unk30[0x4];
    s32 unk34; // 34
    s32 unk38; // 38
    u8 unk3C[0xc];
    s32 unk48; // 48
    s32 unk4C; // 4C
    f32 unk50; // 50
    u8 unk54[0x1d];
    u8 unk71; // 71
    u8 unk72; // 72
    u8 unk73[0x3];
    u8 unk76; // 76
    u8 unk77[0x1];
};

// 0xc bytes, as far as is known
struct S_003C2D00
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

extern s32 cActorId_ObjSandPillar;
extern const char* sSandPillarMeshNames[2];
extern s32 data_007278F0;
