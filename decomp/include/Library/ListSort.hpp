#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_0049F434_4;
struct S_0049F500_4;
struct S_0049F500_4_0;

// 0x8 bytes, as far as is known
struct S_0049F500_4
{
    S_0049F500_4_0* unk0; // 0
    S_0049F500_4* unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0049F434_4
{
    u8 unk0[0x4];
    S_0049F434_4* unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0049F500_4_0
{
    u8 unk0[0x4];
    S_0049F500_4* unk4; // 4
};

void func_0049F434(sead::ListImpl* a0, s32 a1, s32 a2); // 0049F434
s32 func_0049F500(sead::ListImpl* a0, s32 a1, s32 a2); // 0049F500
