#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrackSetter; } } } }

// A pointer to a member function of SequenceTrack, as the compiler stores it.
// 0x8 bytes, as far as is known
class nw::snd::internal::driver::SequenceTrackSetter
{
public:
    s32 mFunction; // 0
    s32 mThisAdjustment; // 4
};
