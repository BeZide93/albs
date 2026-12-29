#pragma once

#include "Types.hpp"

struct S_0053F1CC;
struct S_0053F1CC_0;
struct S_0053F2D4;

// 0x18 bytes, as far as is known
struct S_0053F2D4
{
    u8 unk0; // 0
    u8 unk1; // 1
    s8 unk2; // 2
    u8 unk3; // 3
    u8 unk4[0xc];
    u16 unk10; // 10
    u8 unk12[0x2];
    f32 unk14; // 14
};

// 0x2d0 bytes, as far as is known
struct S_0053F1CC_0
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
};

// 0x4 bytes, as far as is known
struct S_0053F1CC
{
    S_0053F1CC_0* unk0; // 0
};
