#pragma once

#include "Types.hpp"

struct S_00579EF8_1C;
struct S_00579EF8_1C_C;
struct S_00579F5C_1C;
struct S_00579F5C_1C_C;

// 0x38 bytes, as far as is known
struct S_00579F5C_1C_C
{
    u8 unk0[0x14];
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x19];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x10 bytes, as far as is known
struct S_00579EF8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_00579EF8_1C_C* unkC; // C
};

// 0x38 bytes, as far as is known
struct S_00579EF8_1C_C
{
    u8 unk0[0x35];
    u8 unk35; // 35
    u8 unk36[0x2];
};

// 0x10 bytes, as far as is known
struct S_00579F5C_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_00579F5C_1C_C* unkC; // C
};
