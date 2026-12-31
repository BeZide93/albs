#pragma once

#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

struct S_00258038;
struct S_0025808C;
namespace nw { namespace snd { namespace internal { class StreamSound; } } }

// 0x4 bytes, as far as is known
struct S_00258038
{
    nw::snd::internal::StreamSound* unk0; // 0
};

// 0x70 bytes, as far as is known
struct S_0025808C
{
    u8 unk0[0xc];
    nw::snd::SoundHandle unkC; // C
    u8 unk10[0x50];
    u16 unk60; // 60
    u8 unk62[0xa];
    u8 unk6C; // 6C
    u8 unk6D[0x3];
};

extern s32 cActorId_NpcZoraQueenBig;
