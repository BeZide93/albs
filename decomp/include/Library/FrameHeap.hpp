#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

struct S_003E67D8_30;
struct S_003E68D8_4;
namespace nw { namespace ut { class FrameHeap; } }
namespace nw { namespace ut { class FrameHeapState; } }

// A heap that hands out memory from both ends and frees it all at once, or back to a saved state.
// 0x34 bytes, as far as is known
class nw::ut::FrameHeap
{
public:
    void initializeBase(s32 magic, s32 start, s32 end, s32 options); // 003E676C
    void finalizeBase(); // 003E6930
    void fillFreed(void* start, s32 size); // 003E6868
    void fillAllocated(void* start, s32 size); // 003E6894
    nw::ut::FrameHeap* free(s32 mode); // 003E67D8
    nw::ut::FrameHeap* destroy(); // 003E6D50
    bool restoreState(s32 tag); // 003E6AD4
    bool saveState(s32 tag); // 003E6B78
    void* alloc(s32 size, s32 alignment); // 003E6C04
    static nw::ut::FrameHeap* findContaining(nw::ut::internal::LinkListImpl* heaps, void* address); // 003E68D8
    static nw::ut::FrameHeap* create(void* start, s32 size, s32 options, s32 a3); // 003E6CBC

    u8 unk0[0x4];
    nw::ut::internal::LinkListNode mLink; // 4
    s32 mStart; // C
    s32 mEnd; // 10
    s32 mMagic; // 14
    nw::ut::internal::LinkListImpl mChildren; // 18
    s32 mOptions; // 24
    s32 mHead; // 28
    s32 mTail; // 2C
    nw::ut::FrameHeapState* mStates; // 30
};

// 0x20 bytes, as far as is known
struct S_003E68D8_4
{
    S_003E68D8_4* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x4];
    nw::ut::internal::LinkListImpl unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_003E67D8_30
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_003E67D8_30* unkC; // C
};

extern nw::ut::internal::LinkListImpl sHeaps;
