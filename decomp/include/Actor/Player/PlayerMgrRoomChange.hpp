#pragma once

#include "Types.hpp"

struct S_00556D7C_14;
struct S_00556D7C_14_70;

// 0x74 bytes, as far as is known
struct S_00556D7C_14
{
    u8 unk0[0x70];
    S_00556D7C_14_70* unk70; // 70
};

// 0x7d bytes, as far as is known
struct S_00556D7C_14_70
{
    u8 unk0[0x7c];
    u8 unk7C; // 7C
};
