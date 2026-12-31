#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveId; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::WaveId
{
public:
    u32 mWaveArchiveId; // 0
    u32 mWaveIndex; // 4
};
