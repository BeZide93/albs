#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_001329C4_0;
struct S_001329C4_48;
struct S_001329C4_50;

// 0x20 bytes, as far as is known
struct S_001329C4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x8];
    s32 unk1C; // 1C
};

// 0xcc bytes, as far as is known
struct S_001329C4_50
{
    u8 unk0[0xc4];
    sead::ListNode unkC4; // C4
};

// 0xc bytes, as far as is known
struct S_001329C4_48
{
    u8 unk0[0x8];
    s32 unk8; // 8
};
