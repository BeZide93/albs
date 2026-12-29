#include "Heap/FrameHeap.hpp"

#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapParts.hpp"
#include "Heap/UnitHeapParts.hpp"
#include "Library/FallbackFont.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006F7DA4[];

void* sead::FrameHeap::resizeBack(void* memory, u32 size)
{
    return NULL;
}

void* sead::FrameHeap::resizeFront(void* memory, u32 size)
{
    return NULL;
}

void sead::FrameHeap::free(void* memory)
{

}

u32 sead::FrameHeap::adjust()
{
    u32 size2;
    u32 size;
    sead::Heap* heap = mParent;
    if (!heap) {
        size = mSize;
    } else {
        sead::CriticalSection* criticalSection = NULL;
        s32 v = mFlags & 1;
        if (v != 0) v = 1;
        if (v != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        if ((u8)mDirection == 1) {
            size2 = mSize;
            if ((u32)(s32)((u8*)mStart + size2) != (u32)(s32)mFreeEnd) goto L28;
            void* startAddress = getStartAddress();
            size2 = (s32)((u8*)mFreeStart + -(s32)startAddress);
            sead::Heap* parent = mParent;
            if (parent->resizeBack(mStart, size2)) {
                void* freeStart = mFreeStart;
                mSize = size2;
                mFreeEnd = freeStart;
                goto L28;
            }
        } else if (mStart == mFreeStart) {
            void* endAddress = getEndAddress();
            size2 = (s32)((u8*)endAddress + -(s32)mFreeEnd);
            sead::Heap* parent2 = mParent;
            if (parent2->resizeFront(mStart, size2)) {
                void* freeEnd = mFreeEnd;
                mFreeStart = freeEnd;
                mStart = freeEnd;
                mSize = size2;
                goto L28;
            }
        }
        size2 = mSize;
    L28:;
        if (criticalSection) criticalSection->unlock();
        size = size2;
    }
    return size;
}

void sead::FrameHeap::destroy()
{
    sHeapTreeLock.lock();
    sead::Heap* parent = mParent;
    void* start = mStart;
    this->~FrameHeap();
    if (parent != NULL && parent->isFreeable()) parent->free(start);
    sHeapTreeLock.unlock();
}

void sead::FrameHeap::freeAll()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 v = mFlags & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    dispose(NULL, NULL);
    s8 direction = mDirection;
    void* start = mStart;
    if (direction == 1) start = (u8*)start + 0x7C;
    mFreeStart = start;
    mFreeEnd = direction == 1 ? (u8*)mStart + mSize : (u8*)mStart + mSize - 0x7C;
    if (!criticalSection) return;
    criticalSection->unlock();
}

void* sead::FrameHeap::tryAlloc(u32 size, s32 alignment)
{
    s32 allocFailedArg[6];
    s32 address;
    sead::HeapMgr* sHeapMgr2 = sHeapMgr;
    s32 alignedSize = (s32)(size >= 4 ? (s32)size : 4) + 3 & ~3;
    s32 absAlignment = (alignment ^ alignment >> 0x1F) - (alignment >> 0x1F);
    s32 extraBits = absAlignment & absAlignment - 1;
    if (extraBits == 0) {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLocked = mFlags & 1;
        if (isLocked != 0) isLocked = 1;
        if (isLocked != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        s32 directedAlignment = mDirection * alignment;
        if (directedAlignment < 0) {
            void* freeEnd = mFreeEnd;
            if ((u32)(s32)freeEnd < (u32)(s32)((u8*)freeEnd + -alignedSize)) {
                if (sHeapMgr2) {
                    S_0010983C_4* allocFailedCallback2 = sHeapMgr2->mAllocFailedCallback;
                    if (allocFailedCallback2) {
                        field<s32>(allocFailedArg, 0x10) = -directedAlignment;
                        field<s32>(allocFailedArg, 0xC) = alignedSize;
                        field<s32>(allocFailedArg, 0x0) = (s32)this;
                        field<s32>(allocFailedArg, 0x4) = size;
                        field<s32>(allocFailedArg, 0x8) = alignment;
                        vcall<void>(allocFailedCallback2, 0x0, (s32)allocFailedArg, (s32)allocFailedCallback2);
                    }
                }
                if (!criticalSection) return NULL;
                goto L3F;
            }
            address = (s32)((u8*)freeEnd + -alignedSize) & ~(-directedAlignment - 1);
            if ((u32)address < (u32)(s32)mFreeStart) {
                if (sHeapMgr2) {
                    S_0010983C_4* allocFailedCallback = sHeapMgr2->mAllocFailedCallback;
                    if (allocFailedCallback) {
                        field<s32>(allocFailedArg, 0x10) = -directedAlignment;
                        field<s32>(allocFailedArg, 0xC) = alignedSize;
                        field<s32>(allocFailedArg, 0x0) = (s32)this;
                        field<s32>(allocFailedArg, 0x4) = size;
                        field<s32>(allocFailedArg, 0x8) = alignment;
                        vcall<void>(allocFailedCallback, 0x0, (s32)allocFailedArg, (s32)allocFailedCallback);
                    }
                }
                if (criticalSection) goto L3F;
                return NULL;
            }
            mFreeEnd = (void*)address;
        } else {
            address = (s32)((u8*)mFreeStart + directedAlignment - 0x1) & ~(directedAlignment - 1);
            s32 end = address + alignedSize;
            if ((u32)end < (u32)address) {
                if (sHeapMgr2) {
                    S_0010983C_4* allocFailedCallback4 = sHeapMgr2->mAllocFailedCallback;
                    if (allocFailedCallback4) {
                        field<s32>(allocFailedArg, 0x10) = directedAlignment;
                        field<s32>(allocFailedArg, 0xC) = alignedSize;
                        field<s32>(allocFailedArg, 0x0) = (s32)this;
                        field<s32>(allocFailedArg, 0x4) = size;
                        field<s32>(allocFailedArg, 0x8) = alignment;
                        vcall<void>(allocFailedCallback4, 0x0, (s32)allocFailedArg, (s32)allocFailedCallback4);
                    }
                }
                if (!criticalSection) return NULL;
                goto L3F;
            }
            if ((u32)(s32)mFreeEnd < (u32)end) {
                if (sHeapMgr2) {
                    S_0010983C_4* allocFailedCallback3 = sHeapMgr2->mAllocFailedCallback;
                    if (allocFailedCallback3) {
                        field<s32>(allocFailedArg, 0x10) = directedAlignment;
                        field<s32>(allocFailedArg, 0xC) = alignedSize;
                        field<s32>(allocFailedArg, 0x0) = (s32)this;
                        field<s32>(allocFailedArg, 0x4) = size;
                        field<s32>(allocFailedArg, 0x8) = alignment;
                        vcall<void>(allocFailedCallback3, 0x0, (s32)allocFailedArg, (s32)allocFailedCallback3);
                    }
                }
                if (!criticalSection) return NULL;
                goto L3F;
            }
            mFreeStart = (void*)end;
        }
        if (criticalSection) criticalSection->unlock();
        return (void*)address;
    L3F:;
        criticalSection->unlock();
    } else if (sHeapMgr2) {
        S_0010983C_4* allocFailedCallback5 = sHeapMgr2->mAllocFailedCallback;
        if (allocFailedCallback5) {
            field<s32>(allocFailedArg, 0x0) = (s32)this;
            field<s32>(allocFailedArg, 0x4) = size;
            field<s32>(allocFailedArg, 0x8) = alignment;
            field<s32>(allocFailedArg, 0xC) = alignedSize;
            field<s32>(allocFailedArg, 0x10) = alignment;
            vcall<void>(allocFailedCallback5, 0x0, (s32)allocFailedArg);
        }
    }
    return NULL;
}

sead::Heap* sead::FrameHeap::tryCreate(u32 size, const sead::SafeString& name, sead::Heap* parent, s8 direction, bool isLockEnabled)
{
    sHeapTreeLock.lock();
    if (!parent) parent = sead::Heap::getCurrent();
    if (parent) {
        if (size == 0) size = parent->getMaxAllocatableSize(4);
        u32 heapSize = size + 3 & ~3;
        if (heapSize >= sizeof(sead::FrameHeap)) {
            u8* memory = (u8*)parent->tryAlloc(heapSize, direction * 4);
            if (memory) {
                void* place = direction == 1 ? memory : memory + heapSize - sizeof(sead::FrameHeap); // the heap itself stands at the end that everything is given out from
                sead::FrameHeap* heap = new (place) sead::FrameHeap(name, parent, memory, heapSize, direction, isLockEnabled);
                field<s32>(heap, 0x18) = (s32)data_006F7DA4;
                sead::CriticalSection* lock = heap->mFlags & 1 ? &heap->mCriticalSection : NULL;
                if (lock) lock->lock();
                bool isForward = heap->mDirection == 1;
                heap->mFreeStart = (u8*)heap->mStart + (isForward ? sizeof(sead::FrameHeap) : 0);
                heap->mFreeEnd = (u8*)heap->mStart + heap->mSize - (isForward ? 0 : sizeof(sead::FrameHeap));
                if (lock) lock->unlock();
                sHeapTreeLock.unlock();
                return heap;
            }
        }
    }
    sHeapTreeLock.unlock();
    return NULL;
}

sead::FrameHeap::~FrameHeap()
{
    unk18 = (s32)data_006F7DA4;
    destruct();
}

bool sead::FrameHeap::isFreeable()
{
    return false;
}

u32 sead::FrameHeap::getFreeSize()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 isLocked = mFlags & 1;
    if (isLocked != 0) isLocked = 1;
    if (isLocked != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    s32 freeSize = (s32)((u8*)mFreeEnd + -(s32)mFreeStart);
    if (criticalSection) criticalSection->unlock();
    return freeSize;
}

void* sead::FrameHeap::getEndAddress()
{
    return (u8*)mStart + mSize;
}

void* sead::FrameHeap::getStartAddress()
{
    return mStart;
}

u32 sead::FrameHeap::getMaxAllocatableSize(s32 alignment)
{
    s32 absAlignment = (alignment ^ alignment >> 0x1F) - (alignment >> 0x1F);
    s32 extraBits = absAlignment & absAlignment - 1;
    if (extraBits == 0) {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLocked = mFlags & 1;
        if (isLocked != 0) isLocked = 1;
        if (isLocked != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        void* freeEnd = mFreeEnd;
        s32 start = (s32)((u8*)mFreeStart + absAlignment - 0x1) & ~(absAlignment - 1);
        if ((u32)start <= (u32)(s32)freeEnd) {
            if (criticalSection) criticalSection->unlock();
            return (s32)((u8*)freeEnd + -start);
        }
        if (criticalSection) criticalSection->unlock();
    }
    return 0;
}

u32 sead::FrameHeap::getSize()
{
    return mSize;
}

bool sead::FrameHeap::isInclude(void* address)
{
    s8 direction = mDirection;
    void* start = mStart;
    u32 size = mSize;
    void* p = direction != 1 ? (void*)start : (void*)((u8*)start + 0x7C);
    return address < p || (u32)(s32)(direction == 1 ? (u8*)start + size : (u8*)start + size - 0x7C) <= (u32)(s32)address ? 0 : 1;
}
