#pragma once

#include "Types.hpp"

struct S_003256E4;
struct S_0054DF14;
struct S_0054DF14__;

// 0x4 bytes, as far as is known
struct S_003256E4
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0054DF14__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0054DF14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

bool isHeightDifferent(f32 height, f32 otherHeight, f32 tolerance); // 0054E650
