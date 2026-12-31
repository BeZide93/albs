#pragma once

#include "Types.hpp"

class LayoutAnim;
struct S_0055BF20;
struct S_0055BF20_24;

// 0x8 bytes, as far as is known
struct S_0055BF20_24
{
    u8 unk0[0x4];
    LayoutAnim* unk4; // 4
};

// 0x44 bytes, as far as is known
struct S_0055BF20
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x4];
    S_0055BF20_24* unk24; // 24
    u8 unk28[0x14];
    f32 unk3C; // 3C
    s32 unk40; // 40
};
