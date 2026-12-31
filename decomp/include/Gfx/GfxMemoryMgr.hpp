#pragma once

#include "Types.hpp"

class VramHeap;
namespace sead { class Heap; }

// Gives the graphics library its memory: the two banks of video memory, and heaps for the rest.
// 0x2c bytes
class GfxMemoryMgr
{
public:
    GfxMemoryMgr(); // 00103D30
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void* allocate(s32 area, s32 aim, s32 id, s32 size); // 001B7C24 v08
    virtual void free(s32 area, s32 aim, s32 id, s32 address); // 001B79E8 v0C
    virtual ~GfxMemoryMgr(); // 001B7D38 v10
    static void createInstance(sead::Heap* heap); // 00101E00
    bool canAllocate(s32 size, s32 alignment); // 00529744
    bool canAllocateA(s32 size, s32 alignment); // 00529808
    bool canAllocateB(s32 size, s32 alignment); // 00529874
    void* allocateVram(s32 size, s32 alignment, s32 bank); // 001B79FC

    u8 unk4; // 4
    u8 unk5[0x13];
    VramHeap* mHeapA; // 18
    VramHeap* mHeapB; // 1C
    VramHeap* mCurrentHeapA; // 20
    VramHeap* mCurrentHeapB; // 24
    sead::Heap* mHeap; // 28
};
