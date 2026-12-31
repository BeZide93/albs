#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00272C20;
struct S_00272C20_24;

// 0x620 bytes, as far as is known
struct S_00272C20_24
{
    u8 unk0[0x568];
    f32 unk568; // 568
    f32 unk56C; // 56C
    f32 unk570; // 570
    u8 unk574[0xd];
    s8 unk581; // 581
    u8 unk582[0x9e];
};

// 0x7cac bytes, as far as is known
struct S_00272C20
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x4];
    S_00272C20_24* unk24; // 24
    u8 unk28[0x7c84];
};

extern sead::Vector3f sDefaultEffectLightParams;
