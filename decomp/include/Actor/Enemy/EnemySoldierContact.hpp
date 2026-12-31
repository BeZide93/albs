#pragma once

#include "Types.hpp"

struct S_001B00E4;
struct S_001B00E4_;
struct S_001B00E4__2C;
struct S_001B03A4;

// 0x914 bytes, as far as is known
struct S_001B00E4
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x524];
    u8 unk910; // 910
    u8 unk911[0x3];
};

// 0x30 bytes, as far as is known
struct S_001B00E4_
{
    u8 unk0[0x28];
    s32 unk28; // 28
    S_001B00E4__2C* unk2C; // 2C
};

// 0x911 bytes, as far as is known
struct S_001B03A4
{
    u8 unk0[0x910];
    u8 unk910; // 910
};

// 0x2 bytes, as far as is known
struct S_001B00E4__2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};
