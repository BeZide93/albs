#pragma once

#include "Types.hpp"

struct S_001DDCCC;
struct S_001DDDF0_614;

// 0x6c0 bytes, as far as is known
struct S_001DDCCC
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x2c4];
    s32 unk2E0; // 2E0
    u8 unk2E4[0xf8];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x2d5];
    u8 unk6BD; // 6BD
    u8 unk6BE[0x2];
};

// 0x48 bytes, as far as is known
struct S_001DDDF0_614
{
    u8 unk0[0x42];
    s16 unk42; // 42
    s32 unk44; // 44
};
