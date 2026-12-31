#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class ClipTriangle;
struct S_0043625C__0;
struct S_00436438;

// 0x4c bytes, as far as is known
struct S_00436438
{
    S_00436438(); // 00436438

    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0x10 bytes, as far as is known
struct S_0043625C__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

void func_00436428(sead::ListNode* a0); // 00436428
s32 func_00436444(ClipTriangle* a0, s32 a1, s32 a2, s32 a3); // 00436444
