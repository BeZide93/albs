#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0064CB28_0;
struct S_0064CB28_1C;
struct S_0064CB28_20;
struct S_0064CB28_24;
struct S_0064CB28_24_0;
struct S_0064CB28_24_8;
struct S_0064CB28_28;
struct S_0064CB28_2C;
struct S_0064CB28_2C_0;
struct S_0064CB28_4;
struct S_0064CB28_8;
struct S_0064CB28__0;

// 0x4 bytes, as far as is known
struct S_0064CB28_28
{
    u8 unk0[0x4];
};

// 0x9c bytes, as far as is known
struct S_0064CB28_24_8
{
    sead::Vector3f unk0; // 0
    u8 unkC[0x24];
    S_0064CB28_4* unk30; // 30
    S_0064CB28_8* unk34; // 34
    s32 unk38; // 38
    u8 unk3C[0x38];
    S_0064CB28_0* unk74; // 74
    u8 unk78[0x24];
};

// 0x3c bytes, as far as is known
struct S_0064CB28_0
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
};

// 0xc bytes, as far as is known
struct S_0064CB28_24
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_0064CB28_24_8* unk8; // 8
};

// 0x6c bytes, as far as is known
struct S_0064CB28_20
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    sead::Vector3f unk30; // 30
    sead::Vector3f unk3C; // 3C
    u8 unk48[0xc];
    sead::Vector3f unk54; // 54
    u8 unk60[0x8];
    f32 unk68; // 68
};

// 0xc bytes, as far as is known
struct S_0064CB28_4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0064CB28_8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x6c bytes, as far as is known
struct S_0064CB28__0
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    S_0064CB28_4 unk48; // 48
    S_0064CB28_8 unk54; // 54
    u8 unk60[0x8];
    f32 unk68; // 68
};

// 0xc bytes, as far as is known
struct S_0064CB28_2C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0064CB28_2C_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0064CB28_24_0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0064CB28_1C
{
    S_0064CB28_4* unk0; // 0
    S_0064CB28_8* unk4; // 4
    s32 unk8; // 8
};
