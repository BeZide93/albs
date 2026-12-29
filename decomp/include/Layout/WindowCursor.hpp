#pragma once

#include "Types.hpp"

struct S_C_006EB32C_50;
struct S_C_006EB32C_60;
struct S_C_006EB32C_80;
struct S_C_006EB32C_8C;
struct S_C_006EB32C_90;
struct S_C_006EB32C_94;
class WindowCursor;

// 0x20 bytes, as far as is known
struct S_C_006EB32C_80
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x40 bytes, as far as is known
struct S_C_006EB32C_8C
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
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_C_006EB32C_50
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006EB32C_60
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_C_006EB32C_90
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_C_006EB32C_94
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
    f32 unk38; // 38
    f32 unk3C; // 3C
};

// 0xe bytes, as far as is known
class WindowCursor
{
public:
    u8 mColumnNum; // 0
    u8 unk1; // 1
    u8 mRowNum; // 2
    u8 unk3; // 3
    u16 mStartColumn; // 4
    u16 mStartRow; // 6
    u16 mColumn; // 8
    u16 mRow; // A
    u8 unkC; // C
    u8 unkD[0x1];
};
