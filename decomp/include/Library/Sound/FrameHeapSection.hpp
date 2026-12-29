#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class FrameHeapSection; } } }

// 0x18 bytes, as far as is known
class nw::snd::internal::FrameHeapSection
{
public:
    nw::ut::internal::LinkListNode mLink; // 0
    nw::ut::internal::LinkListImpl mBlocks; // 8
    bool mCallsDisposeCallbacks; // 14
    u8 unk15[0x3];
};
