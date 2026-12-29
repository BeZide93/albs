#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class FrameHeap; } } }
namespace nw { namespace ut { class FrameHeap; } }

// 0x10 bytes, as far as is known
class nw::snd::internal::FrameHeap
{
public:
    FrameHeap(); // 0041DCF4
    ~FrameHeap(); // 0041DD0C
    bool create(void* buffer, s32 size); // 0041DB10
    void destroy(); // 0041DB94
    void clear(); // 0041D858
    bool newSection(); // 0041D87C
    void* alloc(s32 size, void* disposeCallback, void* disposeCallbackArg); // 0041DAA0
    void loadState(s32 level); // 0041DBD0
    s32 saveState(); // 0041DCAC
    void clearSections(); // 0041D908
    bool disposeSectionsAtOnce(s32 sectionIndex); // 0041D9A0

    nw::ut::FrameHeap* mHeap; // 0
    nw::ut::internal::LinkListImpl mSections; // 4
};
