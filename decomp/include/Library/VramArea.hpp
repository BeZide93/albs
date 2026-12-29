#pragma once

#include "Actor/EventPlayer.hpp"
#include "Types.hpp"

struct S_0010BB50_0;
struct S_0010BB50_18;
struct S_0010BB50_20;
struct S_0010BB50_6C;
struct S_0010BB50_74;
struct S_0010BC94;
struct S_0010BC94_18;
struct S_0010BC94_20;

// 0x24 bytes, as far as is known
struct S_0010BC94
{
    s32 unk0; // 0
    s8 unk4; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
    s32 unk8; // 8
    s32 unkC; // C
    EventPlayer* unk10; // 10
    s32 unk14; // 14
    S_0010BC94_18* unk18; // 18
    u8 unk1C[0x4];
    S_0010BC94_20* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_0010BB50_0
{
    u8 unk0[0x4];
};

// 0x28 bytes, as far as is known
struct S_0010BB50_6C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    u8 unk24; // 24
    u8 unk25[0x3];
};

// 0x14 bytes, as far as is known
struct S_0010BB50_74
{
    u8 unk0[0x4];
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    u8 unk10; // 10
    u8 unk11[0x3];
};

// 0x8 bytes, as far as is known
struct S_0010BC94_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0010BC94_18
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0010BB50_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0010BB50_18
{
    s32 unk0; // 0
    s32 unk4; // 4
};

namespace nn { namespace gxlow { s32 getVramEndAddress(s32 area); } } // 0010BB14
