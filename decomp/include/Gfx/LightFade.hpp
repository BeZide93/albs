#pragma once

#include "Types.hpp"

struct S_002FF068;
struct S_002FF068_;
struct S_002FF5D0_180;
struct S_002FF5D0_98;
struct S_002FF73C_180;
namespace sead { class Heap; }

// 0x5c bytes, as far as is known
struct S_002FF068_
{
    u8 unk0[0x40];
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x4];
    f32 unk54; // 54
    f32 unk58; // 58
};

// 0x4 bytes, as far as is known
struct S_002FF5D0_180
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002FF73C_180
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x20 bytes, as far as is known
struct S_002FF5D0_98
{
    u8 unk0[0x18];
    sead::Heap* unk18; // 18
    s32 unk1C; // 1C
};

// 0x5c bytes, as far as is known
struct S_002FF068
{
    u8 unk0[0x28];
    u8 unk28; // 28
    u8 unk29[0x7];
    u8 unk30; // 30
    u8 unk31; // 31
    u8 unk32; // 32
    u8 unk33[0x1];
    u8 unk34; // 34
    u8 unk35; // 35
    u8 unk36; // 36
    u8 unk37[0x1];
    u8 unk38; // 38
    u8 unk39; // 39
    u8 unk3A; // 3A
    u8 unk3B[0x1];
    u8 unk3C; // 3C
    u8 unk3D; // 3D
    u8 unk3E; // 3E
    u8 unk3F[0x1];
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x4];
    f32 unk54; // 54
    f32 unk58; // 58
};
