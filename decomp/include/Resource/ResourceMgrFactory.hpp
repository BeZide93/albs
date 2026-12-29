#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0048B814;
struct S_0048B814__14;
struct S_0048B814__2C;
struct S_0048B8B8_18;
struct S_0048BB48__;

// 0x28 bytes, as far as is known
struct S_0048B814
{
    u8 unk0[0x20];
    sead::SafeString unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_0048B8B8_18
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0048B814__14
{
    u8 unk0[0x4];
    S_0048B814__14* unk4; // 4
    S_0048B814* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0048B814__2C
{
    u8 unk0[0x4];
    S_0048B814__2C* unk4; // 4
    S_0048BB48__* unk8; // 8
};
