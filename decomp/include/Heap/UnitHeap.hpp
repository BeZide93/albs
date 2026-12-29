#pragma once

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class UnitHeap; }

// Nintendo's sead::UnitHeap: hands out pieces of one size; the free ones form a list.
// 0x8c bytes, as far as is known
class sead::UnitHeap : public sead::Heap
{
public:
    UnitHeap(const sead::SafeString& name, sead::Heap* parent, void* start, u32 size, s8 direction, bool isLockEnabled) : sead::Heap(name, parent, start, size, direction, isLockEnabled), mUnitStart(NULL), mUnitAreaSize(0), mFreeSize(0), mFreeList(NULL), mFirstUnit(NULL) {}
    ~UnitHeap(); // 004A0570
    virtual void destroy(); // 004A021C v10
    virtual u32 adjust(); // 004A0214 v14
    virtual void* tryAlloc(u32 size, s32 alignment); // 004A0454 v18
    virtual void free(void* memory); // 004A0188 v1C
    virtual void* resizeFront(void* memory, u32 size); // 004A0030 v20
    virtual void* resizeBack(void* memory, u32 size); // 004A0028 v24
    virtual void freeAll(); // 004A028C v28
    virtual void* getStartAddress(); // 005809F4 v2C
    virtual u32 getSize(); // 00580A10 v34
    virtual u32 getFreeSize(); // 005809EC v38
    virtual u32 getMaxAllocatableSize(s32 alignment); // 005809FC v3C
    virtual bool isInclude(void* address); // 00580A18 v40
    virtual bool isFreeable(); // 005809E4 v44
    static sead::Heap* tryCreate(u32 unitSize, u32 unitNum, const sead::SafeString& name, s32 alignment, sead::Heap* parent, bool isLockEnabled); // 004A0038
    void initialize(s32 alignment, bool isUnitAligned); // 004A034C
    virtual void* getEndAddress() { return NULL; } // never called: not in the game, v30
    virtual bool isResizable() { return false; } // never called: not in the game, v48
    virtual bool isAdjustable() { return false; } // never called: not in the game, v4C

    u32 mUnitSize; // 74
    void* mUnitStart; // 78
    u32 mUnitAreaSize; // 7C
    u32 mFreeSize; // 80
    void* mFreeList; // 84
    void* mFirstUnit; // 88
};
