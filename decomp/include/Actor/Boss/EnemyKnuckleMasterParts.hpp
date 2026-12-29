#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyParam;
class ModelResource;
struct S_00353254_40C;
struct S_00353254_A04;
struct S_00353254_A10;
struct S_00353714_5A8;
struct S_00353714_A80;
struct S_0035394C__510;
struct S_0035394C__9F8;
struct S_0035394C__A1C;
struct S_0035394C__A28;
struct S_0035394C__A40;
struct S_0035394C__A4C;
struct S_0035394C__A80;
struct S_0035394C__A80_20;
struct S_0035394C__AE8;
struct S_0035394C__AEC;
struct S_00353C7C_A80;
struct S_00353C7C_A80_20;
struct S_003541E4__9F8;
struct S_003543B0_40C;
struct S_003560B0_40C;
struct S_00356ABC_A28;
struct S_00356ABC_A80;
struct S_00356ABC_A80_20;
struct S_00356D80_9F8;
struct S_00356E8C_2D0;
struct S_00356E8C_40C;
struct S_00356E8C_40C_50;
struct S_00356E8C_40C_50_8;
struct S_00356E8C_40C_50_8_70;
struct S_00356E8C_5A8;
struct S_00356E8C_A68;
struct S_00356E8C_A74;
struct S_00356E8C_A78;
struct S_00356E8C_A7C;
struct S_00356E8C_A88;
struct S_00356E8C_BA0;
struct S_00356E8C_BA0_50;
struct S_00356E8C_BA0_50_8;
struct S_00356E8C_BA0_50_8_70;
class ShadowVolume;
namespace sead { class Matrix33f; }

// 0x5 bytes, as far as is known
struct S_0035394C__510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x15c bytes, as far as is known
struct S_003543B0_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x4 bytes, as far as is known
struct S_0035394C__AE8
{
    S_0035394C__AEC* unk0; // 0
};

// 0x1d0 bytes, as far as is known
struct S_00356E8C_2D0
{
    u8 unk0[0x1cc];
    ModelResource* unk1CC; // 1CC
};

// 0x20 bytes, as far as is known
struct S_00356E8C_A88
{
    u8 unk0[0x1c];
    ShadowVolume* unk1C; // 1C
};

// 0x54 bytes, as far as is known
struct S_00356E8C_BA0
{
    u8 unk0[0x50];
    S_00356E8C_BA0_50* unk50; // 50
};

// 0x54 bytes, as far as is known
struct S_00356E8C_40C
{
    u8 unk0[0x50];
    S_00356E8C_40C_50* unk50; // 50
};

// 0xc bytes, as far as is known
struct S_00356E8C_BA0_50
{
    u8 unk0[0x8];
    S_00356E8C_BA0_50_8* unk8; // 8
};

// 0x78 bytes, as far as is known
struct S_00356E8C_BA0_50_8
{
    u8 unk0[0x70];
    S_00356E8C_BA0_50_8_70* unk70; // 70
    u16 unk74; // 74
    u8 unk76[0x2];
};

// 0x64 bytes, as far as is known
struct S_00356E8C_BA0_50_8_70
{
    u8 unk0[0x5c];
    s32 unk5C; // 5C
    u8 unk60[0x4];
};

// 0x64 bytes, as far as is known
struct S_00356E8C_40C_50_8_70
{
    u8 unk0[0x5c];
    s32 unk5C; // 5C
    u8 unk60[0x4];
};

// 0x20 bytes, as far as is known
struct S_00356E8C_A68
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x58 bytes, as far as is known
struct S_00356E8C_A74
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    f32 unk40; // 40
    s32 unk44; // 44
    f32 unk48; // 48
    s32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
};

// 0x15c bytes, as far as is known
struct S_00353254_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x4 bytes, as far as is known
struct S_00353254_A04
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_00353254_A10
{
    u8 unk0[0x10];
};

// 0x40 bytes, as far as is known
struct S_00353714_A80
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x1c];
    s32 unk3C; // 3C
};

// 0x168 bytes, as far as is known
struct S_00353714_5A8
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

// 0x4 bytes, as far as is known
struct S_0035394C__A4C
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_00353C7C_A80
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_00353C7C_A80_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_00353C7C_A80_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// 0x4 bytes, as far as is known
struct S_0035394C__A28
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_0035394C__A80
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_0035394C__A80_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_0035394C__A80_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// 0x4 bytes, as far as is known
struct S_0035394C__A40
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0035394C__9F8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0035394C__A1C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0035394C__AEC
{
    S_0035394C__AEC* unk0; // 0
};

// 0x15c bytes, as far as is known
struct S_003560B0_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x4 bytes, as far as is known
struct S_00356ABC_A28
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_00356ABC_A80
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_00356ABC_A80_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_00356ABC_A80_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// 0x4 bytes, as far as is known
struct S_00356D80_9F8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003541E4__9F8
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00356E8C_40C_50
{
    u8 unk0[0x8];
    S_00356E8C_40C_50_8* unk8; // 8
};

// 0x78 bytes, as far as is known
struct S_00356E8C_40C_50_8
{
    u8 unk0[0x70];
    S_00356E8C_40C_50_8_70* unk70; // 70
    u16 unk74; // 74
    u8 unk76[0x2];
};

// 0x58 bytes, as far as is known
struct S_00356E8C_A7C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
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
    s32 unk38; // 38
    s32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
};

// 0x58 bytes, as far as is known
struct S_00356E8C_A78
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    s32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
};

// 0x168 bytes, as far as is known
struct S_00356E8C_5A8
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

void multiplyMatrix(sead::Matrix34f* out, sead::Matrix33f* a, sead::Matrix34f* b); // 00491F5C

extern s32 cActorId_MojFloorBreakDokuro;
extern EnemyParam sEnemyKnuckleMasterParam;
