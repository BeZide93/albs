#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SoundArchiveFileReader; } } }

// 0x8 bytes, as far as is known
struct S_0056CAB8
{
    u8 unk0[0x4];
    nw::snd::internal::SoundArchiveFileReader* unk4; // 4
};
