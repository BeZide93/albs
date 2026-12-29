#pragma once

#include "Types.hpp"

struct S_C_006E493C_34;
struct S_C_006E493C_34_20;

// 0x40 bytes, as far as is known
struct S_C_006E493C_34
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_C_006E493C_34_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_C_006E493C_34_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};
