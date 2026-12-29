#pragma once

#include "Library/Sound/WaveId.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveIdTable; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::WaveIdTable
{
public:
    u32 mCount; // 0
    nw::snd::internal::WaveId mItems[1]; // 4
};
