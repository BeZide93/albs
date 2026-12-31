#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001B7660_8;
struct S_001B7660_8_0;
struct S_001B7660__24;
struct S_001B7660__24_4;
struct S_001B7660__24_C;
struct S_006D3BAC;

// 0x4 bytes, as far as is known
struct S_001B7660_8
{
    S_001B7660_8_0* unk0; // 0
};

// 0xa4 bytes, as far as is known
struct S_001B7660__24
{
    S_006D3BAC* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    S_001B7660__24_C* unkC; // C
    u8 unk10[0x48];
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    s32 unk88; // 88
    s32 unk8C; // 8C
    f32 unk90; // 90
    s32 unk94; // 94
    sead::Vector3f* unk98; // 98
    sead::Vector3f* unk9C; // 9C
    u16 unkA0; // A0
    u8 unkA2; // A2
    u8 unkA3[0x1];
};

// 0x4 bytes, as far as is known
struct S_001B7660__24_C
{
    u16 unk0; // 0
    u8 unk2; // 2
    u8 unk3; // 3
};

// 0x29 bytes, as far as is known
struct S_001B7660_8_0
{
    u8 unk0[0x28];
    u8 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001B7660__24_4
{
    u8 unk0[0x4];
};
