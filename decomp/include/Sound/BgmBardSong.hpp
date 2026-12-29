#pragma once

#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

struct S_00257A68;
struct S_00257E5C;
struct S_00257E5C_3C;

// 0x64 bytes, as far as is known
struct S_00257A68
{
    u8 unk0[0xc];
    nw::snd::SoundHandle unkC; // C
    u8 unk10[0x50];
    u16 unk60; // 60
    u8 unk62[0x2];
};

// 0x64 bytes, as far as is known
struct S_00257E5C
{
    u8 unk0[0x3c];
    S_00257E5C_3C* unk3C; // 3C
    u8 unk40[0x20];
    u16 unk60; // 60
    u8 unk62[0x2];
};

// 0x4 bytes, as far as is known
struct S_00257E5C_3C
{
    u8 unk0[0x4];
};
