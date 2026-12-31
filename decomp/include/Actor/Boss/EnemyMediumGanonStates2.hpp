#pragma once

#include "Types.hpp"

struct S_002F187C_40C;
struct S_002F187C_40C_24;
struct S_002F2300_40C;
struct S_002F2300_40C_24;

// 0x28 bytes, as far as is known
struct S_002F187C_40C
{
    u8 unk0[0x24];
    S_002F187C_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_002F187C_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_002F2300_40C
{
    u8 unk0[0x24];
    S_002F2300_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_002F2300_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};
