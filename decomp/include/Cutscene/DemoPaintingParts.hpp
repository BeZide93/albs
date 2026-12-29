#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_001FF5FC;
struct S_001FF628_8;
struct S_001FF628_80;
struct S_001FF628_84;
struct S_004F1164_;
struct S_004F1164_40;
struct S_004F1164_40_24;
struct S_004F1164_8;
struct S_004F1164_8_24;

// 0x10 bytes, as far as is known
struct S_001FF5FC
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x18 bytes, as far as is known
struct S_004F1164_40_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xac bytes, as far as is known
struct S_004F1164_8
{
    u8 unk0[0x24];
    S_004F1164_8_24* unk24; // 24
    u8 unk28[0x58];
    f32 unk80; // 80
    s32 unk84; // 84
    s32 unk88; // 88
    u8 unk8C[0x4];
    f32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    u8 unk9C[0x4];
    s32 unkA0; // A0
    f32 unkA4; // A4
    f32 unkA8; // A8
};

// 0x18 bytes, as far as is known
struct S_004F1164_8_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x3bb0 bytes, as far as is known
struct S_001FF628_84
{
    u8 unk0[0x8];
    sead::ListImpl unk8; // 8
    u8 unk14[0x4];
    sead::ListImpl unk18; // 18
    u8 unk24[0x3b8a];
    u8 unk3BAE; // 3BAE
    u8 unk3BAF[0x1];
};

// 0xc bytes, as far as is known
struct S_004F1164_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x168 bytes, as far as is known
struct S_001FF628_80
{
    u8 unk0[0x30];
    u8 unk30; // 30
    u8 unk31[0x133];
    s32 unk164; // 164
};

// 0x28 bytes, as far as is known
struct S_004F1164_40
{
    u8 unk0[0x24];
    S_004F1164_40_24* unk24; // 24
};

// 0x168 bytes, as far as is known
struct S_001FF628_8
{
    u8 unk0[0x80];
    s32 unk80; // 80
    s32 unk84; // 84
    s32 unk88; // 88
    s32 unk8C; // 8C
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    s32 unkA8; // A8
    s32 unkAC; // AC
    u8 unkB0[0xb4];
    s32 unk164; // 164
};
