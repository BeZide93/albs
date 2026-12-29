#pragma once

#include "Types.hpp"

struct S_00409B8C;
struct S_00409B8C_0;
struct S_00409BC8_0;
struct S_00409BC8_0_0;
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class StreamSoundHandle; } }
namespace nw { namespace snd { namespace internal { class StreamSound; } } }

// 0x4 bytes, as far as is known
struct S_00409B8C
{
    S_00409B8C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
class nw::snd::StreamSoundHandle
{
public:
    StreamSoundHandle(nw::snd::SoundHandle* handle); // 00409BC8
    void detachSound(); // 00409B8C

    nw::snd::internal::StreamSound* mSound; // 0
};

// 0x29e4 bytes, as far as is known
struct S_00409BC8_0
{
    S_00409BC8_0_0* unk0; // 0
    u8 unk4[0x29dc];
    nw::snd::StreamSoundHandle* unk29E0; // 29E0
};

// 0x1c bytes, as far as is known
struct S_00409BC8_0_0
{
    s32 unk0; // 0
    u8 unk4[0x14];
    s32 unk18; // 18
};

// 0x29e4 bytes, as far as is known
struct S_00409B8C_0
{
    u8 unk0[0x29e0];
    s32 unk29E0; // 29E0
};

extern void* sStreamSoundTypeInfo;
