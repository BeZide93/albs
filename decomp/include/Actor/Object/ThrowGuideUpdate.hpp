#pragma once

#include "Types.hpp"

struct S_0037C06C_34;
struct S_0037C06C_38;
struct S_0037C06C_4;

// 0xc bytes, as far as is known
struct S_0037C06C_4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0037C06C_34
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0037C06C_38
{
    u8 unk0[0x1];
    S_0037C06C_34 unk1; // 1
    u8 unk5[0x3];
};
