#pragma once

#include "Types.hpp"

struct S_0040F100;
struct S_0040F394_0;
struct S_0040F3F4_8C;
struct S_004157F4_14;
struct S_004157F4_14_0;

// 0x2c38 bytes, as far as is known
struct S_0040F100
{
    u8 unk0[0x2c2e];
    u8 unk2C2E; // 2C2E
    u8 unk2C2F[0x1];
    s32 unk2C30; // 2C30
    s32 unk2C34; // 2C34
};

// 0xc bytes, as far as is known
struct S_0040F394_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x3c bytes, as far as is known
struct S_004157F4_14_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x4 bytes, as far as is known
struct S_004157F4_14
{
    S_004157F4_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0040F3F4_8C
{
    S_0040F3F4_8C* unk0; // 0
};
