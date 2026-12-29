#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class Heap; }

// Nintendo's sead::Heap. A direction of 1 hands out memory from the start, -1 from the end; bit 0 of the flags turns the lock on, bit 1 is set while the heap frees everything.
// 0x74 bytes, as far as is known
class sead::Heap : public sead::IDisposer
{
public:
    Heap(const sead::SafeString& name, sead::Heap* parent, void* start, u32 size, s8 direction, bool isLockEnabled); // 0010DF58
    ~Heap(); // 0049B194
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void destroy() = 0; // v10
    virtual u32 adjust() = 0; // v14
    virtual void* tryAlloc(u32 size, s32 alignment) = 0; // v18
    virtual void free(void* memory) = 0; // v1C
    virtual void* resizeFront(void* memory, u32 size) = 0; // v20
    virtual void* resizeBack(void* memory, u32 size) = 0; // v24
    virtual void freeAll() = 0; // v28
    virtual void* getStartAddress() = 0; // v2C
    virtual void* getEndAddress() = 0; // v30
    virtual u32 getSize() = 0; // v34
    virtual u32 getFreeSize() = 0; // v38
    virtual u32 getMaxAllocatableSize(s32 alignment) = 0; // v3C
    virtual bool isInclude(void* address) = 0; // v40
    virtual bool isFreeable() = 0; // v44
    virtual bool isResizable() = 0; // v48
    virtual bool isAdjustable() = 0; // v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    void dispose(void* begin, void* end); // 0049B044
    void destruct(); // 0049B0E4
    static sead::Heap* getCurrent(); // 0010DB90

    sead::SafeString mName; // 10
    s32 unk18; // 18
    void* mStart; // 1C
    u32 mSize; // 20
    sead::Heap* mParent; // 24
    sead::ListImpl mChildren; // 28
    s32 mChildrenOffset; // 34
    sead::ListNode mListNode; // 38
    sead::ListImpl mDisposers; // 40
    s32 mDisposersOffset; // 4C
    s8 mDirection; // 50
    u8 unk51[0x3];
    sead::CriticalSection mCriticalSection; // 54
    u8 unk68[0x8];
    u32 mFlags; // 70
};
