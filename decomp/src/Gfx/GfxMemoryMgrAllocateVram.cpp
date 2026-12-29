#include "Gfx/GfxMemoryMgrAllocateVram.hpp"

#include "Gfx/GfxMemoryMgr.hpp"
#include "Heap/Heap.hpp"
#include "Library/OsLightEvent.hpp"
#include "Types.hpp"

// The preferred bank is 0 for A, 1 for B and 2 for the one with more room; takes main memory if both are full.
void* GfxMemoryMgr::allocateVram(s32 size, s32 alignment, s32 bank)
{
    s32 addressB;
    s32 address;
    VramHeap* currentHeapA = mCurrentHeapA;
    s32 position = currentHeapA->mPosition;
    s32 startA = position < 0 ? (position - alignment + 1) / alignment * alignment : (position + alignment - 1) / alignment * alignment;
    VramHeap* currentHeapB = mCurrentHeapB;
    s32 endA = currentHeapA->mSize + currentHeapA->mStart;
    s32 position2 = currentHeapB->mPosition;
    s32 freeA = (u32)startA < (u32)endA ? endA - startA : 0;
    s32 startB = position2 < 0 ? (position2 - alignment + 1) / alignment * alignment : (position2 + alignment - 1) / alignment * alignment;
    s32 endB = currentHeapB->mSize + currentHeapB->mStart;
    s32 freeB = (u32)startB >= (u32)endB ? 0 : endB - startB;
    if (bank == 0) {
        if ((u32)freeA >= (u32)size) goto L52;
        if ((u32)freeB < (u32)size) goto L44;
    } else if (bank == 1) {
        if ((u32)freeB < (u32)size) {
            if ((u32)freeA >= (u32)size) goto L52;
            goto L44;
        }
    } else {
        if ((u32)freeA > (u32)freeB) {
            if ((u32)size <= (u32)freeA) goto L52;
            goto L44;
        }
        if ((u32)freeB < (u32)size) goto L44;
    }
    addressB = position2 < 0 ? (position2 - alignment + 1) / alignment * alignment : (position2 + alignment - 1) / alignment * alignment;
    currentHeapB->mPosition = addressB + size;
    return (void*)addressB;
L52:;
    address = position < 0 ? (position - alignment + 1) / alignment * alignment : (position + alignment - 1) / alignment * alignment;
    currentHeapA->mPosition = address + size;
    return (void*)address;
L44:;
    if (size > 0) {
        sead::Heap* heap = mHeap;
        if (!heap) heap = sead::Heap::getCurrent();
        return operator new[](size, heap, alignment);
    }
    address = 0;
    return (void*)address;
}
