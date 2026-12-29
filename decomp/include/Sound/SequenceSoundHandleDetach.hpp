#pragma once

#include "Types.hpp"

struct S_0040C58C_0;
struct S_0040C5C0_0;
struct S_0040C5C0_0_0;
namespace nw { namespace snd { class SequenceSoundHandle; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { namespace internal { class SequenceSound; } } }

// 0x4 bytes, as far as is known
class nw::snd::SequenceSoundHandle
{
public:
    SequenceSoundHandle(nw::snd::SoundHandle* handle); // 0040C5C0
    void detachSound(); // 0040C58C
    static void writeGlobalVariable(s32 index, s32 value); // 004102BC

    nw::snd::internal::SequenceSound* mSound; // 0
};

// 0x118 bytes, as far as is known
struct S_0040C5C0_0
{
    S_0040C5C0_0_0* unk0; // 0
    u8 unk4[0x110];
    nw::snd::SequenceSoundHandle* unk114; // 114
};

// 0x1c bytes, as far as is known
struct S_0040C5C0_0_0
{
    s32 unk0; // 0
    u8 unk4[0x14];
    s32 unk18; // 18
};

// 0x118 bytes, as far as is known
struct S_0040C58C_0
{
    u8 unk0[0x114];
    s32 unk114; // 114
};

extern void* sSequenceSoundTypeInfo;
