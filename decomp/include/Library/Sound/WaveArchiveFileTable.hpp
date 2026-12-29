#pragma once

#include "Library/Sound/BlockReference.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveArchiveFileTable; } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::WaveArchiveFileTable
{
public:
    u32 mCount; // 0
    nw::snd::internal::BlockReference mFiles[1]; // 4
};
