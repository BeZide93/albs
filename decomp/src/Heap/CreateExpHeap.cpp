#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapParts.hpp"
#include "Heap/UnitHeapParts.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Size 0 takes all that the parent heap has left; returns NULL if there is no room.
sead::ExpHeap* sead::ExpHeap::tryCreate(u32 size, const sead::SafeString& name, sead::Heap* parent, s8 direction, bool isLockEnabled)
{
    s32 v4;
    void* p3;
    u32 v = size;
    sead::Heap* heap = parent;
    sHeapTreeLock.lock();
    if (!heap) {
        heap = sead::Heap::getCurrent();
        if (!heap) goto L3B;
    }
    if ((s32)v == 0) v = heap->getMaxAllocatableSize(4);
    v4 = (s32)v + 3 & ~3;
    if ((u32)v4 > 0xA8) {
        void* p = heap->tryAlloc(v4, direction << 2);
        void* p2 = p;
        if (p2) {
            if (direction != 1) {
                p = (u8*)p2 + v4 - 0x98;
                if ((s32)((u8*)p2 + v4 - 0x98) == 0) {
                    p3 = NULL;
                    goto L32;
                }
            }
            new (p) sead::ExpHeap(name, heap, p2, v4, direction, isLockEnabled);
            p3 = p;
        L32:;
            ((sead::ExpHeap*)p3)->createMaxSizeFreeMemBlock();
            sHeapTreeLock.unlock();
            return (sead::ExpHeap*)p3;
        }
    }
L3B:;
    sHeapTreeLock.unlock();
    return NULL;
}

void sead::TreeNode::clearLinks()
{
    mPrev = NULL;
    mNext = NULL;
    mChild = NULL;
    mParent = NULL;
}

void* operator new[](u32 size)
{
    sead::Heap* current = sead::Heap::getCurrent();
    if (!current) return current;
    return current->tryAlloc(size, 4);
}

void* operator new(u32 size)
{
    sead::Heap* current = sead::Heap::getCurrent();
    if (!current) return current;
    return current->tryAlloc(size, 4);
}
