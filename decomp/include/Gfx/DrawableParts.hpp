#pragma once

#include "Types.hpp"

class H3dMesh;
struct S_001712B4;
struct S_001712B4_8C;
struct S_001712B4_8C_20;
struct S_001712B4_8C_20_0;
struct S_001712B4_94;
struct S_001712B4_94_0;
struct S_001712B4_94_0_D0;
struct S_005189DC;
class ShadowMgr;

// 0xac bytes, as far as is known
struct S_001712B4
{
    s32 unk0; // 0
    u8 unk4[0x74];
    s32 unk78; // 78
    s32 unk7C; // 7C
    s32 unk80; // 80
    u8 unk84; // 84
    u8 unk85; // 85
    u8 unk86; // 86
    u8 unk87; // 87
    u8 unk88; // 88
    u8 unk89; // 89
    u8 unk8A[0x2];
    S_001712B4_8C* unk8C; // 8C
    H3dMesh* unk90; // 90
    S_001712B4_94* unk94; // 94
    u8* unk98; // 98
    u8 unk9C; // 9C
    u8 unk9D; // 9D
    u8 unk9E[0x2];
    s32 unkA0; // A0
    u16 unkA4; // A4
    u16 unkA6; // A6
    s32 unkA8; // A8
};

// 0x4 bytes, as far as is known
struct S_001712B4_94
{
    S_001712B4_94_0* unk0; // 0
};

// 0xd4 bytes, as far as is known
struct S_001712B4_94_0
{
    s32 unk0; // 0
    u8 unk4[0x3];
    u8 unk7; // 7
    u8 unk8[0xc8];
    S_001712B4_94_0_D0* unkD0; // D0
};

// 0x24 bytes, as far as is known
struct S_001712B4_8C
{
    u8 unk0[0x20];
    S_001712B4_8C_20* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_001712B4_8C_20
{
    S_001712B4_8C_20_0* unk0; // 0
};

// 0x22 bytes, as far as is known
struct S_001712B4_8C_20_0
{
    u8 unk0[0x20];
    u16 unk20; // 20
};

// 0x14 bytes, as far as is known
struct S_001712B4_94_0_D0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x98 bytes, as far as is known
struct S_005189DC
{
    s32 unk0; // 0
    u8 unk4[0x74];
    s32 unk78; // 78
    s32 unk7C; // 7C
    s32 unk80; // 80
    u8 unk84; // 84
    u8 unk85; // 85
    u8 unk86; // 86
    u8 unk87; // 87
    u8 unk88; // 88
    u8 unk89; // 89
    u8 unk8A[0x2];
    ShadowMgr* unk8C; // 8C
    s32 unk90; // 90
    u8 unk94; // 94
    u8 unk95; // 95
    u8 unk96; // 96
    u8 unk97[0x1];
};
