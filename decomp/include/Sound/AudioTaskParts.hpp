#pragma once

#include "Types.hpp"

struct S_0049E89C_0;
struct S_0049E89C_18_0;
struct S_0049E89C_2C;
namespace sead { class AudioSystem; }
namespace sead { class AudioSystemDisposer; }

// 0xc bytes, as far as is known
struct S_0049E89C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0049E89C_2C
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_0049E89C_18_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

extern sead::AudioSystem* sAudioSystem;
extern sead::AudioSystemDisposer* sAudioSystemDisposer;
