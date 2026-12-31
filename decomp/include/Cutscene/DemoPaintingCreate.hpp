#pragma once

#include "Sound/SoundLink.hpp"
#include "Types.hpp"

struct S_001FF22C_;
struct S_001FF22C_80;
struct S_001FF22C_80_0;
struct S_001FF22C__;

// 0x14 bytes, as far as is known
struct S_001FF22C_80_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x168 bytes, as far as is known
struct S_001FF22C_80
{
    S_001FF22C_80_0* unk0; // 0
    u8 unk4[0x160];
    s32 unk164; // 164
};

// 0xc bytes, as far as is known
struct S_001FF22C__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x210 bytes, as far as is known
struct S_001FF22C_
{
    s32 unk0; // 0
    u8* unk4; // 4
    u8 unk8[0x4];
    S_0011130C unkC; // C
    u8 unk130[0xe0];
};
