#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Library/SoundFrameHeapState.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundHeap; } }

// The heap sound data is loaded into. What it holds can be thrown away in sections, and whoever used it is told.
// 0x20 bytes, as far as is known
class nw::snd::SoundHeap
{
public:
    SoundHeap(); // 0041E1F4
    virtual ~SoundHeap(); // 0041E234 v00
    virtual void* alloc(s32 size); // 0041E05C v08
    bool create(void* buffer, s32 size); // 0041E0C0
    void destroy(); // 0041E100
    void loadState(s32 level); // 0041E178
    static void disposeCallback(void* start, u32 size); // 0041E018

    nn::os::CriticalSection mLock; // 4
    nw::snd::internal::FrameHeap mFrameHeap; // 10
};
