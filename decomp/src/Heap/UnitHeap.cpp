#include "Heap/UnitHeapParts.hpp"

#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapParts.hpp"
#include "Heap/UnitHeap.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006F79B0[];
extern u8 data_006F7A14[];

void* sead::UnitHeap::resizeBack(void* memory, u32 size)
{
    return NULL;
}

void* sead::UnitHeap::resizeFront(void* memory, u32 size)
{
    return NULL;
}

sead::Heap* sead::UnitHeap::tryCreate(u32 unitSize, u32 unitNum, const sead::SafeString& name, s32 alignment, sead::Heap* parent, bool isLockEnabled)
{
    s32 unitAlignment = alignment;
    sead::Heap* heap = parent;
    sHeapTreeLock.lock();
    if (unitAlignment < 0) unitAlignment = -unitAlignment;
    if ((s32)unitNum != 0 && (s32)unitSize != 0) {
        if (unitAlignment < 4) unitAlignment = 4;
        s32 absAlignment = (unitAlignment ^ unitAlignment >> 0x1F) - (unitAlignment >> 0x1F);
        if ((absAlignment & absAlignment - 1) == 0) {
            if (!heap) {
                heap = sead::Heap::getCurrent();
                if (!heap) goto L4B;
            }
            s32 heapSize = (s32)(((s32)(unitSize + unitAlignment) - 1 & ~(unitAlignment - 1)) * unitNum + unitAlignment) + 0x8C;
            void* memory = heap->tryAlloc(heapSize, 4);
            if (memory) {
                new (memory) sead::UnitHeap(name, heap, memory, heapSize, 1, isLockEnabled);
                field<s32>(memory, 0x18) = (s32)data_006F7A14;
                field<s32>(memory, 0x74) = unitSize;
                ((sead::UnitHeap*)memory)->initialize(unitAlignment, true);
                sHeapTreeLock.unlock();
                return (sead::Heap*)memory;
            }
        }
    }
L4B:;
    sHeapTreeLock.unlock();
    return NULL;
}

void sead::UnitHeap::free(void* memory)
{
    if (!memory) return;
    s32 v2 = isInclude(memory);
    if (v2 != 0) {
        u32 flags = mFlags;
        if ((s32)(flags & 2) == 0) {
            s32 v3 = flags & 1;
            if (v3 != 0) v3 = 1;
            sead::CriticalSection* criticalSection = NULL;
            if (v3 != 0) {
                criticalSection = &mCriticalSection;
                mCriticalSection.lock();
            }
            field<s32>(memory, 0x0) = (s32)mFreeList;
            mFreeList = memory;
            mFreeSize += mUnitSize;
            if (criticalSection) criticalSection->unlock();
        }
    }
}

u32 sead::UnitHeap::adjust()
{
    return mSize;
}

void sead::UnitHeap::destroy()
{
    sHeapTreeLock.lock();
    sead::Heap* parent = mParent;
    void* start = mStart;
    this->~UnitHeap();
    if (parent != NULL && parent->isFreeable()) parent->free(start);
    sHeapTreeLock.unlock();
}

void sead::UnitHeap::freeAll()
{
    enum { cFlag_IsLockEnabled = 1 };

    sead::CriticalSection* criticalSection = NULL;
    if (mFlags & cFlag_IsLockEnabled) {
        criticalSection = &mCriticalSection;
        criticalSection->lock();
    }

    dispose(NULL, NULL);

    // All units are free again: each says where the next one is.
    s32 unitNum = mUnitAreaSize / mUnitSize;
    s32 unitWords = (s32)mUnitSize / 4;
    void** units = (void**)mUnitStart;
    mFreeSize = unitNum * mUnitSize;
    mFreeList = units;
    for (s32 i = 0; i < unitNum - 1; i++) units[i * unitWords] = &units[(i + 1) * unitWords];
    units[(unitNum - 1) * unitWords] = NULL;
    mFirstUnit = units;

    if (criticalSection != NULL) criticalSection->unlock();
}

void sead::UnitHeap::initialize(s32 alignment, bool isUnitAligned)
{
    s32 isLocked = mFlags & 1;
    if (isLocked != 0) isLocked = 1;
    sead::CriticalSection* criticalSection = NULL;
    if (isLocked != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    s32 unitStart = (s32)((u8*)this + alignment + 0x8B) & ~(alignment - 1);
    mUnitStart = (u8*)this + 0x8C;
    if (!isUnitAligned || (s32)((u8*)this + 0x8C) != unitStart) {
        mUnitStart = (void*)unitStart;
    } else {
        unitStart += alignment;
        mUnitStart = (void*)unitStart;
    }
    s32 units = unitStart;
    s32 unitSize = (s32)(mUnitSize + alignment) - 1 & ~(alignment - 1);
    s32 areaSize = (s32)((u8*)this + mSize - unitStart);
    mUnitSize = unitSize;
    mUnitAreaSize = areaSize;
    s32 lastUnit = (s32)((u32)areaSize / (u32)unitSize) - 1;
    s32 wordIndex = unitSize + ((u32)(unitSize >> 0x1F) >> 0x1E);
    mFreeSize = (u32)areaSize / (u32)unitSize * unitSize;
    s32 unitWords = wordIndex >> 2;
    mFreeList = (void*)units;
    if (lastUnit > 0) {
        wordIndex = 0;
        s32 leftNum = (s32)((u32)areaSize / (u32)unitSize) - 1;
        do {
            leftNum--;
            field<s32>(units, wordIndex * 4) = units + (unitWords + wordIndex) * 4;
            wordIndex += unitWords;
        } while (leftNum != 0);
    }
    field<s32>(units, unitWords * lastUnit * 4) = 0;
    mFirstUnit = (void*)units;
    if (!criticalSection) return;
    criticalSection->unlock();
}

void* sead::UnitHeap::tryAlloc(u32 size, s32 alignment)
{
    s32 b30[5];
    sead::HeapMgr* sHeapMgr2 = sHeapMgr;
    if (alignment >= 0) {
        u32 unitSize = mUnitSize;
        if ((s32)(alignment - 1 & unitSize) == 0 && size <= unitSize) {
            sead::CriticalSection* criticalSection = NULL;
            s32 v = mFlags & 1;
            if (v != 0) v = 1;
            if (v != 0) {
                criticalSection = &mCriticalSection;
                mCriticalSection.lock();
            }
            void* freeList = mFreeList;
            if (freeList) {
                mFreeList = (void*)field<s32>(freeList, 0x0);
                mFreeSize -= mUnitSize;
                if (criticalSection) criticalSection->unlock();
                return freeList;
            }
            if (sHeapMgr2) {
                S_0010983C_4* allocFailedCallback = sHeapMgr2->mAllocFailedCallback;
                if (allocFailedCallback) {
                    field<s32>(b30, 0x8) = alignment;
                    field<s32>(b30, 0x0) = (s32)this;
                    field<s32>(b30, 0x4) = size;
                    field<s32>(b30, 0xC) = mUnitSize;
                    field<s32>(b30, 0x10) = alignment;
                    vcall<void>(allocFailedCallback, 0x0, (s32)b30);
                }
            }
            if (!criticalSection) return NULL;
            criticalSection->unlock();
            return NULL;
        }
    }
    if (sHeapMgr2) {
        S_0010983C_4* allocFailedCallback2 = sHeapMgr2->mAllocFailedCallback;
        if (allocFailedCallback2) {
            field<s32>(b30, 0x0) = (s32)this;
            field<s32>(b30, 0x4) = size;
            field<s32>(b30, 0x8) = alignment;
            field<s32>(b30, 0xC) = size;
            field<s32>(b30, 0x10) = alignment;
            vcall<void>(allocFailedCallback2, 0x0, (s32)b30);
        }
    }
    return NULL;
}

sead::UnitHeap::~UnitHeap()
{
    unk18 = (s32)data_006F7A14;
    destruct();
}

bool sead::UnitHeap::isFreeable()
{
    return true;
}

u32 sead::UnitHeap::getFreeSize()
{
    return mFreeSize;
}

void* sead::UnitHeap::getStartAddress()
{
    return mStart;
}

u32 sead::UnitHeap::getMaxAllocatableSize(s32 alignment)
{
    return mFreeList ? (s32)mUnitSize : 0;
}

u32 sead::UnitHeap::getSize()
{
    return mSize;
}

bool sead::UnitHeap::isInclude(void* address)
{
    void* unitStart = mUnitStart;
    return address < unitStart || (u32)(s32)((u8*)unitStart + mUnitAreaSize) <= (u32)(s32)address ? 0 : 1;
}
