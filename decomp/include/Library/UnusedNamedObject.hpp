#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_004941D0;
struct S_004941D0_8;
struct S_004942CC;

// 0x80 bytes, as far as is known
struct S_004941D0_8
{
    u8 unk0[0x7f];
    u8 unk7F; // 7F
};

// 0x90 bytes, as far as is known
struct S_004941D0
{
    s32 unk0; // 0
    sead::BufferedSafeString unk4; // 4
    S_004941D0_8 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_004942CC
{
    s32 unk0; // 0
};

S_004941D0* func_004941D0(S_004941D0* a0); // 004941D0
void func_004942CC(S_004942CC* a0); // 004942CC
