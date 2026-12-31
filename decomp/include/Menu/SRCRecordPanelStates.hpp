#pragma once

#include "Types.hpp"

struct S_004A432C_1C;
struct S_004A432C_1C_C;

// 0x10 bytes, as far as is known
struct S_004A432C_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_004A432C_1C_C* unkC; // C
};

// 0x38 bytes, as far as is known
struct S_004A432C_1C_C
{
    u8 unk0[0x14];
    f32 unk14; // 14
    u8 unk18[0x20];
};
