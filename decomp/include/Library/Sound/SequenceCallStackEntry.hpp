#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class SequenceCallStackEntry; } } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::driver::SequenceCallStackEntry
{
public:
    bool mIsLoop; // 0
    u8 mLoopCount; // 1
    u8 unk2[0x2];
    u8* mAddress; // 4
};
