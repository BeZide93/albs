#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_0014AFE8_10;
struct S_0014AFE8_70;
struct S_0014AFE8_8C;
struct S_0014AFE8_8C_8;
struct S_0014AFE8_8C_8_1C;
struct S_0014AFE8_8C_8_20;

// 0x3c bytes, as far as is known
struct S_0014AFE8_8C_8
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
    u8 unk18[0x4];
    S_0014AFE8_8C_8_1C* unk1C; // 1C
    S_0014AFE8_8C_8_20* unk20; // 20
    u8 unk24[0x14];
    u8 unk38; // 38
    u8 unk39[0x3];
};

// 0x4 bytes, as far as is known
struct S_0014AFE8_70
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0014AFE8_8C
{
    u8 unk0[0x4];
    S_0014AFE8_8C* unk4; // 4
    S_0014AFE8_8C_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0014AFE8_8C_8_20
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0014AFE8_8C_8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_0014AFE8_10
{
    u8 unk0[0x10];
    S_0014AFE8_10* unk10; // 10
};
