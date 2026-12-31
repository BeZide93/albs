#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0056B62C;
namespace nw { namespace snd { namespace internal { class SoundArchiveStringBlock; } } }

// The names of the items of a sound archive, and a tree to find a name by its bits.
// 0x10 bytes, as far as is known
class nw::snd::internal::SoundArchiveStringBlock
{
public:
    s32 getItemId(s32 section, const char* name); // 0056B544
    const char* getString(s32 index); // 0056B62C

    u8 unk0[0x4];
    s32 mStringTableOffset; // 4
    u8 unk8[0x4];
    s32 mTreeOffset; // C
};

// 0xc bytes, as far as is known
struct S_0056B62C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};
