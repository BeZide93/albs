#pragma once

#include "Sound/WaveFileReader.hpp"
#include "Types.hpp"

struct S_0056F15C;
struct S_0056F1C4;

// 0x1c bytes, as far as is known
struct S_0056F15C
{
    u8 unk0[0x10];
    u16 unk10; // 10
    u8 unk12[0x2];
    u16 unk14; // 14
    u8 unk16[0x2];
    s32 unk18; // 18
};

// 0x20 bytes, as far as is known
struct S_0056F1C4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_00410790_0 unk8; // 8
};
