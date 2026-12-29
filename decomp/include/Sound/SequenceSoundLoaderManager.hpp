#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundLoaderManager; } } } }

// 0x2c bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundLoaderManager
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void onBeginFrame(); // 0067F7F4 v08
    virtual void onEndFrame() {} // 00415620, v0C

    nw::ut::internal::LinkListNode mPlayerCallbackLink; // 4
    void* mBuffer; // C
    u32 mBufferSize; // 10
    nw::ut::internal::LinkListImpl mFreeList; // 14
    nw::ut::internal::LinkListImpl mUsedList; // 20
};
