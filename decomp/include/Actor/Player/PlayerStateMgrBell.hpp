#pragma once

#include "Types.hpp"

class PlayerMover;

// 0xd0 bytes, as far as is known
struct S_00290470
{
    u8 unk0[0x1c];
    PlayerMover* unk1C; // 1C
    u8 unk20[0x22];
    s16 unk42; // 42
    u8 unk44[0x4];
    s32 unk48; // 48
    u8 unk4C[0x28];
    s32 unk74; // 74
    u8 unk78[0x56];
    u8 unkCE; // CE
    u8 unkCF[0x1];
};
