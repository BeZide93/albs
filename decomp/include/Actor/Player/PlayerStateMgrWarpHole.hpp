#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Types.hpp"

struct S_002918E0_4;
struct S_002919CC_28;
struct S_002919CC_2C;
struct S_002919CC_30;
struct S_002919CC_4C;

// 0x44 bytes, as far as is known
struct S_002919CC_2C
{
    u8 unk0[0x42];
    s16 unk42; // 42
};

// 0x364 bytes, as far as is known
struct S_002919CC_28
{
    u8 unk0[0x324];
    EventPlayer unk324; // 324
};

// 0x8 bytes, as far as is known
struct S_002919CC_30
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x7c bytes, as far as is known
struct S_002919CC_4C
{
    u8 unk0[0x3c];
    PlayerAnim unk3C; // 3C
    PlayerAnim unk5C; // 5C
};

// 0x44 bytes, as far as is known
struct S_002918E0_4
{
    u8 unk0[0x40];
    f32 unk40; // 40
};
