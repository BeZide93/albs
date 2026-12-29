#pragma once

#include "Types.hpp"

struct S_004C7BF4;
struct S_00589EF8;
struct S_00589EF8_24;

// 0x584 bytes, as far as is known
struct S_004C7BF4
{
    u8 unk0[0x580];
    s32 unk580; // 580
};

// 0x168 bytes, as far as is known
struct S_00589EF8
{
    u8 unk0[0x24];
    S_00589EF8_24* unk24; // 24
    u8 unk28[0x13c];
    s32 unk164; // 164
};

// 0x18 bytes, as far as is known
struct S_00589EF8_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};
