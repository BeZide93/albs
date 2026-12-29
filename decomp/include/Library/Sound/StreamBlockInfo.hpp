#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class StreamBlockInfo; } } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::driver::StreamBlockInfo
{
public:
    s32 mStartSample; // 0
    s32 mLoopCount; // 4
};
