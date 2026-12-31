#pragma once

#include "Library/Sound/WaveArchiveInfoEntry.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveArchiveInfoBlock; } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::WaveArchiveInfoBlock
{
public:
    u32 mWaveCount; // 0
    nw::snd::internal::WaveArchiveInfoEntry mEntries[1]; // 4
};
