#pragma once

#include "Library/EmitterComplexCalc.hpp"
#include "Types.hpp"

struct S_003EA524_13C;
struct S_003EA524__0;
struct S_003EA524__130;
struct S_003EA524__134;
struct S_003EA524__138;
struct S_003EA524__144;
struct S_003EA524__148;
struct S_003EA524__148_4;
struct S_003EA524__60;
struct S_003EA524__6C;
namespace nw { namespace eft { class Particle; } }

// 0x4 bytes, as far as is known
struct S_003EA524__0
{
    u8 unk0[0x4];
};

// 0x144 bytes, as far as is known
struct S_003EA524_13C
{
    u8 unk0[0x140];
    nw::eft::Particle* unk140; // 140
};

// 0x2c bytes, as far as is known
struct S_003EA524__130
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x4];
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
};

// 0x30 bytes, as far as is known
struct S_003EA524__134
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
};

// 0x10 bytes, as far as is known
struct S_003EA524__60
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x18 bytes, as far as is known
struct S_003EA524__6C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x584c bytes, as far as is known
struct S_003EA524__148
{
    u8 unk0[0x4];
    S_003EA524__148_4* unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x5800];
    s32 unk580C; // 580C
    u8 unk5810[0x8];
    S_003F62DC unk5818; // 5818
    f32 unk581C; // 581C
    f32 unk5820; // 5820
    f32 unk5824; // 5824
    f32 unk5828; // 5828
    f32 unk582C; // 582C
    f32 unk5830; // 5830
    f32 unk5834; // 5834
    f32 unk5838; // 5838
    f32 unk583C; // 583C
    f32 unk5840; // 5840
    f32 unk5844; // 5844
    f32 unk5848; // 5848
};

// 0x55c bytes, as far as is known
struct S_003EA524__138
{
    u8 unk0[0x374];
    f32 unk374; // 374
    f32 unk378; // 378
    u8 unk37C[0x10];
    f32 unk38C; // 38C
    f32 unk390; // 390
    u8 unk394[0x10];
    f32 unk3A4; // 3A4
    u8 unk3A8[0x44];
    f32 unk3EC; // 3EC
    f32 unk3F0; // 3F0
    u8 unk3F4[0x10];
    f32 unk404; // 404
    f32 unk408; // 408
    u8 unk40C[0x10];
    f32 unk41C; // 41C
    u8 unk420[0x13a];
    u16 unk55A; // 55A
};

// 0x4 bytes, as far as is known
struct S_003EA524__148_4
{
    u8 unk0[0x4];
};

// 0x84 bytes, as far as is known
struct S_003EA524__144
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x38];
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    f32 unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
};
