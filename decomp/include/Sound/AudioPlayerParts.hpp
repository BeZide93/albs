#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

struct S_00409DE4;
struct S_0040DB4C_0;
struct S_0040DB4C_14;
struct S_0040DB4C_1C;
struct S_0040DB4C_1C_0;
struct S_0040DB4C_20;
struct S_0040DB4C_20_0;
struct S_0040DB4C_80;
struct S_0040DB4C_A4;
struct S_0040DB4C_A8;
struct S_00494504_0;
namespace nw { namespace snd { class SoundArchive; } }

// 0x34 bytes, as far as is known
struct S_0040DB4C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x8];
    s32 unk20; // 20
    u8 unk24[0x4];
    s32 unk28; // 28
    u8 unk2C[0x4];
    s32 unk30; // 30
};

// 0xc bytes, as far as is known
struct S_0040DB4C_20_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0040DB4C_1C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x24 bytes, as far as is known
struct S_00409DE4
{
    nw::snd::SoundArchive* unk0; // 0
    f32 unk4; // 4
    sead::IDisposer* unk8; // 8
    s32 unkC; // C
    sead::IDisposer* unk10; // 10
    s32 unk14; // 14
    sead::IDisposer* unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_00494504_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0040DB4C_A4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0040DB4C_A8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0040DB4C_80
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0040DB4C_20
{
    S_0040DB4C_20_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0040DB4C_1C
{
    S_0040DB4C_1C_0* unk0; // 0
};

// 0x54 bytes, as far as is known
struct S_0040DB4C_14
{
    u8 unk0[0x48];
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
};
