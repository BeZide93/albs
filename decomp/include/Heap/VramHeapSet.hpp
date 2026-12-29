#pragma once

#include "Library/OsLightEvent.hpp"
#include "Types.hpp"

class GfxMemoryMgr;

// Up to seven pairs of heaps in the two banks of video memory, one pair for each level of the resource heaps.
// 0x74 bytes, as far as is known
class VramHeapSet
{
public:
    VramHeapSet(); // 001063C0
    void createHeapA(VramHeap* parent, s32 size); // 0010A574
    void createHeapB(VramHeap* parent, s32 size); // 0010A644
    void push(s32 index); // 001339A4
    void pop(s32 index); // 00133C7C

    VramHeapPair mPairs[7]; // 0
    s32 mIndex; // 70
};

extern GfxMemoryMgr* sGfxMemoryMgr;
