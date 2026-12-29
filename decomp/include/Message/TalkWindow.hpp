#pragma once

#include "Types.hpp"

class MessageText;
struct S_0012F080;
struct S_00425C38_14;
struct S_00425C38_74_0;
struct S_004288B0_0;

// 0x64 bytes, as far as is known
struct S_00425C38_74_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x10 bytes, as far as is known
struct S_00425C38_14
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x42 bytes, as far as is known
struct S_004288B0_0
{
    u8 unk0[0x41];
    u8 unk41; // 41
};

// 0x10c bytes, as far as is known
struct S_0012F080
{
    u8 unk0[0x104];
    f32 unk104; // 104
    f32 unk108; // 108
};

void func_0012F080(S_0012F080* a0, f32 f0, f32 f1); // 0012F080
void func_004288B0(MessageText* a0, f32 f0); // 004288B0
void func_004288EC(MessageText* a0); // 004288EC
void func_0042892C(MessageText* a0, f32 f0); // 0042892C
void func_00428948(MessageText* a0); // 00428948
