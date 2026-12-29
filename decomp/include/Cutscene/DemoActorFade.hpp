#pragma once

#include "Cutscene/DemoPaintingCreate.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_004F076C_130;
struct S_004F076C_38;
struct S_004F076C_40;
struct S_004F076C_40_24;
struct S_004F076C_8;
struct S_004F076C_8_24;
struct S_004F0810;
struct S_004F0810__38;

// 0x14 bytes, as far as is known
struct S_004F0810
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_001FF22C__ unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_004F076C_130
{
    u8 unk0[0x4];
};

// 0xa4 bytes, as far as is known
struct S_004F0810__38
{
    u8 unk0[0x94];
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    u8 unkA0; // A0
    u8 unkA1[0x3];
};

// 0x18 bytes, as far as is known
struct S_004F076C_40_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xb0 bytes, as far as is known
struct S_004F076C_8
{
    u8 unk0[0x24];
    S_004F076C_8_24* unk24; // 24
    u8 unk28[0x58];
    sead::Matrix34f unk80; // 80
};

// 0x18 bytes, as far as is known
struct S_004F076C_8_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xa4 bytes, as far as is known
struct S_004F076C_38
{
    u8 unk0[0x88];
    s32 unk88; // 88
    s32 unk8C; // 8C
    s32 unk90; // 90
    u8 unk94[0xc];
    u8 unkA0; // A0
    u8 unkA1[0x3];
};

// 0x28 bytes, as far as is known
struct S_004F076C_40
{
    u8 unk0[0x24];
    S_004F076C_40_24* unk24; // 24
};
