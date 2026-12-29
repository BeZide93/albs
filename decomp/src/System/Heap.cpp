#include "System/HeapFunctions.hpp"

#include "Heap/FindContainHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/ThreadMgr.hpp"
#include "System/ThreadMgrDisposer.hpp"
#include "Types.hpp"

extern u8 data_006F7E10[];
extern s32 data_007151D8;

sead::IDisposer::IDisposer()
{
    mDisposerHeap = NULL;
    mPrev = NULL;
    mNext = NULL;
    sead::HeapMgr* sHeapMgr2 = sHeapMgr;
    if (sHeapMgr2) {
        sead::Heap* heap = sHeapMgr2->findContainHeap(this);
        mDisposerHeap = heap;
        if (heap) appendDisposer(heap, this);
    }
}

// heap may be NULL: nullOption 0 and 1 take the heap that the object lies in, 2 none, 3 the current one.
sead::IDisposer::IDisposer(sead::Heap* heap, sead::HeapNullOption option)
{
    mDisposerHeap = heap;
    mPrev = NULL;
    mNext = NULL;
    sead::Heap* disposerHeap = mDisposerHeap;
    if (!disposerHeap) {
        if (option == sead::HeapNullOption_AlwaysUseSpecifiedHeap || option == sead::HeapNullOption_FindContainHeap) {
            sead::HeapMgr* sHeapMgr2 = sHeapMgr;
            if (!sHeapMgr2) return;
            disposerHeap = sHeapMgr2->findContainHeap(this);
            mDisposerHeap = disposerHeap;
            if (!disposerHeap) return;
        } else {
            if (option == sead::HeapNullOption_DoNotAppendDisposer || option != sead::HeapNullOption_UseCurrentHeap || !sHeapMgr) return;
            disposerHeap = sead::Heap::getCurrent();
            mDisposerHeap = disposerHeap;
            if (!disposerHeap) return;
        }
    }
    appendDisposer(disposerHeap, this);
}

void createThreadMgr(sead::Heap* heap)
{
    void* p4;
    if (!sThreadMgr) {
        void* p = operator new[](0x28, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x4);
        if (iDisposer) new (iDisposer) sead::ThreadMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sThreadMgrDisposer = iDisposer;
        if (p) {
            new (p) sead::ThreadMgr();
            p4 = p;
        } else {
            p4 = NULL;
        }
        sThreadMgr = (sead::ThreadMgr*)p4;
    }
}

// The heap that new takes from now.
sead::Heap* sead::Heap::getCurrent()
{
    s32 value = sThreadMgr->mCurrentThread.getValue();
    return (sead::Heap*)field<s32>(value, 0x68);
}

// Nintendo's sead::Heap::appendDisposer_.
void appendDisposer(sead::Heap* heap, sead::IDisposer* disposer)
{
    sead::CriticalSection* criticalSection = NULL;
    s32 v = heap->mFlags & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = &heap->mCriticalSection;
        heap->mCriticalSection.lock();
    }
    heap->mDisposers.mStartEnd.insertFront((sead::ListNode*)((u8*)disposer + heap->mDisposersOffset));
    heap->mDisposers.mCount++;
    if (!criticalSection) return;
    criticalSection->unlock();
}

// Nintendo's sead::Heap::removeDisposer_.
void removeDisposer(sead::Heap* heap, sead::IDisposer* disposer)
{
    sead::CriticalSection* criticalSection = NULL;
    s32 v = heap->mFlags & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = &heap->mCriticalSection;
        heap->mCriticalSection.lock();
    }
    ((sead::ListNode*)((u8*)disposer + heap->mDisposersOffset))->erase();
    heap->mDisposers.mCount--;
    if (!criticalSection) return;
    criticalSection->unlock();
}

sead::IDisposer::~IDisposer()
{
    sead::Heap* disposerHeap = mDisposerHeap;
    if ((u32)(s32)disposerHeap != (u32)data_007151D8) {
        if (disposerHeap) removeDisposer(disposerHeap, this);
        mDisposerHeap = (sead::Heap*)data_007151D8;
    }
}
