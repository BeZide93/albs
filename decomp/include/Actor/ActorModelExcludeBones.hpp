#pragma once

#include "Gfx/NameTree.hpp"
#include "Types.hpp"

struct S_00584D1C_50;
struct S_00584D1C_50_8;

// 0xc bytes, as far as is known
struct S_00584D1C_50
{
    u8 unk0[0x8];
    S_00584D1C_50_8* unk8; // 8
};

// 0x7c bytes, as far as is known
struct S_00584D1C_50_8
{
    u8 unk0[0x74];
    NameTree unk74; // 74
};
