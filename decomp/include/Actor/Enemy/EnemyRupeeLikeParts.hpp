#pragma once

#include "Actor/Enemy/EnemyPartsShow.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class HitAttr;
struct S_0026CEE4;
struct S_0026D050_430;
struct S_0026D050_8FC;
struct S_0026D050_908;
struct S_0026D050_90C;
struct S_0026D050_910;
struct S_0026D050_91C;
struct S_0026D170;
struct S_0026D170_430;

// 0x654 bytes, as far as is known
struct S_0026CEE4
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x8];
    S_004FCD5C unk5A8; // 5A8
};

// 0x8e0 bytes, as far as is known
struct S_0026D170
{
    u8 unk0[0x3a4];
    HitAttr* unk3A4; // 3A4
    u8 unk3A8[0x38];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4c];
    S_0026D170_430* unk430; // 430
    u8 unk434[0xc4];
    f32 unk4F8; // 4F8
    u8 unk4FC[0x3e0];
    s32 unk8DC; // 8DC
};

// 0x2a bytes, as far as is known
struct S_0026D170_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x20 bytes, as far as is known
struct S_0026D050_8FC
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x68 bytes, as far as is known
struct S_0026D050_908
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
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
    s32 unk48; // 48
    s32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
};

// 0xb0 bytes, as far as is known
struct S_0026D050_91C
{
    u8 unk0[0x80];
    sead::Matrix34f unk80; // 80
};

// 0x2a bytes, as far as is known
struct S_0026D050_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x68 bytes, as far as is known
struct S_0026D050_910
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
    s32 unk38; // 38
    s32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_0026D050_90C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    s32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    f32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    f32 unk50; // 50
    s32 unk54; // 54
    f32 unk58; // 58
    s32 unk5C; // 5C
    f32 unk60; // 60
    s32 unk64; // 64
};
