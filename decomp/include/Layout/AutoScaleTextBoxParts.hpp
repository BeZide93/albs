#pragma once

#include "Types.hpp"

struct S_00545248;
struct S_00545248_;

// 0x18 bytes, as far as is known
struct S_00545248_
{
    u8 unk0[0x14];
    S_00545248* unk14; // 14
};

// 0x2d bytes, as far as is known
struct S_00545248
{
    u8 unk0[0x2c];
    s8 unk2C; // 2C
};

S_00545248* func_00545248(S_00545248_* a0); // 00545248
