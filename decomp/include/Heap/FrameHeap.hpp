#pragma once

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class FrameHeap; }

// Nintendo's sead::FrameHeap: hands out memory from both ends and gives it back only all at once.
// 0x7c bytes, as far as is known
class sead::FrameHeap : public sead::Heap
{
public:
    FrameHeap(const sead::SafeString& name, sead::Heap* parent, void* start, u32 size, s8 direction, bool isLockEnabled) : sead::Heap(name, parent, start, size, direction, isLockEnabled), mFreeStart(NULL), mFreeEnd(NULL) {}
    ~FrameHeap(); // 004A1240
    virtual void destroy(); // 004A0D58 v10
    virtual u32 adjust(); // 004A0C3C v14
    virtual void* tryAlloc(u32 size, s32 alignment); // 004A0E58 v18
    virtual void free(void* memory); // 004A0C38 v1C
    virtual void* resizeFront(void* memory, u32 size); // 004A0C30 v20
    virtual void* resizeBack(void* memory, u32 size); // 004A0C28 v24
    virtual void freeAll(); // 004A0DC8 v28
    virtual void* getStartAddress(); // 00580EBC v2C
    virtual void* getEndAddress(); // 00580EAC v30
    virtual u32 getSize(); // 00580F44 v34
    virtual u32 getFreeSize(); // 00580E64 v38
    virtual u32 getMaxAllocatableSize(s32 alignment); // 00580EC4 v3C
    virtual bool isInclude(void* address); // 00580F4C v40
    virtual bool isFreeable(); // 00580E5C v44
    static sead::Heap* tryCreate(u32 size, const sead::SafeString& name, sead::Heap* parent, s8 direction, bool isLockEnabled); // 004A107C
    virtual bool isResizable() { return false; } // never called: not in the game, v48
    virtual bool isAdjustable() { return false; } // never called: not in the game, v4C

    void* mFreeStart; // 74
    void* mFreeEnd; // 78
};
