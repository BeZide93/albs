#pragma once

#include "Actor/EventPlayer.hpp"
#include "Types.hpp"

struct S_0018E270;
struct S_0065A840;
struct S_0065AAC8;
struct S_0065AD50;
struct S_0065AD50_20;

// 0x8 bytes, as far as is known
struct S_0065A840
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0065AAC8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_0065AD50
{
    s32 unk0; // 0
    s8 unk4; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
    s32 unk8; // 8
    s32 unkC; // C
    EventPlayer* unk10; // 10
    s32 unk14; // 14
    S_0018E270* unk18; // 18
    u8 unk1C[0x4];
    S_0065AD50_20* unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_0065AD50_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};
