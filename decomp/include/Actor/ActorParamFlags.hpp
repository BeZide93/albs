#pragma once

#include "Types.hpp"

struct S_005474F0;
struct S_005474F0_0;
struct S_00547550;
struct S_00547550_0;
struct S_00547578;
struct S_00547578_0;

// 0x58 bytes, as far as is known
struct S_005474F0
{
    S_005474F0_0* unk0; // 0
    u8 unk4[0x52];
    s16 unk56; // 56
};

// 0x22 bytes, as far as is known
struct S_005474F0_0
{
    u8 unk0[0x21];
    u8 unk21; // 21
};

// 0x58 bytes, as far as is known
struct S_00547550
{
    S_00547550_0* unk0; // 0
    u8 unk4[0x52];
    s16 unk56; // 56
};

// 0x22 bytes, as far as is known
struct S_00547550_0
{
    u8 unk0[0x21];
    u8 unk21; // 21
};

// 0x4c bytes, as far as is known
struct S_00547578
{
    S_00547578_0* unk0; // 0
    u8 unk4[0x32];
    u8 unk36; // 36
    u8 unk37; // 37
    u16 unk38; // 38
    u16 unk3A; // 3A
    u8 unk3C[0xc];
    s32 unk48; // 48
};

// 0xc bytes, as far as is known
struct S_00547578_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};
