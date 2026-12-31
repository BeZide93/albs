#pragma once

#include "Types.hpp"

struct S_00320EBC;
struct S_00322274_10;
struct S_00588A64;
namespace nw { namespace snd { class SoundPlayer; } }

// 0x4 bytes, as far as is known
struct S_00320EBC
{
    nw::snd::SoundPlayer* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00588A64
{
    S_00588A64* unk0; // 0
    u8 unk4[0x8];
};

// 0x4 bytes, as far as is known
struct S_00322274_10
{
    u8 unk0[0x4];
};

void setSoundPlayerVolume(nw::snd::SoundPlayer** soundPlayer, f32 volume); // 00320EBC
