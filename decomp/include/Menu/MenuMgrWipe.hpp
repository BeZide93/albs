#pragma once

#include "Types.hpp"

struct S_0058DA24;
struct S_0058DA24_20;

// 0x24 bytes, as far as is known
struct S_0058DA24
{
    u8 unk0[0x20];
    S_0058DA24_20* unk20; // 20
};

// 0xf bytes, as far as is known
struct S_0058DA24_20
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};
