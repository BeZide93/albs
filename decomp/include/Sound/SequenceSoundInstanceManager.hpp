#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SequenceSoundInstanceManager; } } }

// 0x20 bytes, as far as is known
class nw::snd::internal::SequenceSoundInstanceManager
{
public:
    void* mBuffer; // 0
    u32 mBufferSize; // 4
    nw::ut::internal::LinkListImpl mPriorityList; // 8
    nw::ut::internal::LinkListImpl mFreeList; // 14
};
