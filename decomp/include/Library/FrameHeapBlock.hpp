#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class FrameHeapBlock; } } }

// 0x20 bytes, as far as is known
class nw::snd::internal::FrameHeapBlock
{
public:
    nw::ut::internal::LinkListNode mLink; // 0
    void* mBuffer; // 8
    s32 mSize; // C
    void* mDisposeCallback; // 10
    void* mDisposeCallbackArg; // 14
    u8 unk18[0x8];
};
