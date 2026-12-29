#pragma once

#include "Types.hpp"

struct S_001BCF78;
struct S_001BCF78_;
struct S_001BCF78__2C;

// 0x30 bytes, as far as is known
struct S_001BCF78_
{
    u8 unk0[0x28];
    s32 unk28; // 28
    S_001BCF78__2C* unk2C; // 2C
};

// 0x3ec bytes, as far as is known
struct S_001BCF78
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
};

// 0x2 bytes, as far as is known
struct S_001BCF78__2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};
