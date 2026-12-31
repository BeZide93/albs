#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveArchiveInfoEntry; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::WaveArchiveInfoEntry
{
public:
    u16 mType; // 0
    u8 unk2[0x2];
    s32 mOffset; // 4
    u32 mSize; // 8
};
