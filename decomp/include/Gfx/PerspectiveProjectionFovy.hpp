#pragma once

#include "Gfx/Matrix44f.hpp"
#include "Types.hpp"

// 0xb8 bytes, as far as is known
struct S_00498514
{
    u8 unk0[0x4];
    u8 unk4; // 4
    u8 unk5; // 5
    u8 unk6[0x2];
    sead::Matrix44f unk8; // 8
    sead::Matrix44f unk48; // 48
    u8 unk88; // 88
    u8 unk89[0x3];
    s32 unk8C; // 8C
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    s32 unkA8; // A8
    s32 unkAC; // AC
    s32 unkB0; // B0
    s32 unkB4; // B4
};
