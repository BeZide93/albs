#pragma once

#include "Types.hpp"

struct S_0015C2DC_960;
struct S_0015C2DC_960_1C;
struct S_0015C2DC_960_1C_14;

// 0x20 bytes, as far as is known
struct S_0015C2DC_960
{
    u8 unk0[0x1c];
    S_0015C2DC_960_1C* unk1C; // 1C
};

// 0x18 bytes, as far as is known
struct S_0015C2DC_960_1C
{
    u8 unk0[0x14];
    S_0015C2DC_960_1C_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_0015C2DC_960_1C_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

extern u8 data_00697E28[];
