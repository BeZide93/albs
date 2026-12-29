#include "Heap/FindContainHeap.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "Types.hpp"

// The innermost heap that holds an address, starting at heap; NULL if it is outside.
sead::Heap* findContainHeap(sead::Heap* heap, void* address)
{
    sead::Heap* heap2 = (sead::Heap*)heap->isInclude(address);
    sead::Heap* heap3 = heap2;
    if (heap3) {
        sead::CriticalSection* criticalSection = NULL;
        s32 v2 = heap->mFlags & 1;
        if (v2 != 0) v2 = 1;
        if (v2 != 0) {
            criticalSection = &heap->mCriticalSection;
            heap->mCriticalSection.lock();
        }
        sead::ListNode* node = heap->mChildren.mStartEnd.mNext;
        s32 nodeOffset = heap->mChildrenOffset;
        for (;;) {
            sead::Heap* heap4 = (sead::Heap*)((u8*)node + -nodeOffset);
            if ((u32)(s32)heap4 == (u32)(s32)((u8*)heap + -heap->mChildrenOffset + 0x28)) break;
            if (heap4->isInclude(address)) {
                sead::Heap* heap5 = findContainHeap(heap4, address);
                if (criticalSection) criticalSection->unlock();
                heap2 = heap5;
                return heap2;
            }
            node = (sead::ListNode*)field<s32>(heap4, nodeOffset + 0x4);
        }
        if (criticalSection) criticalSection->unlock();
        return heap;
    }
    return heap2;
}
