#include "Heap/HeapParts.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006F747C[];

sead::Heap::Heap(const sead::SafeString& name, sead::Heap* parent, void* start, u32 size, s8 direction, bool isLockEnabled)
    : sead::IDisposer(parent, sead::HeapNullOption_FindContainHeap), mCriticalSection(parent)
{
    mName.mStringTop = name.mStringTop;
    unk18 = (s32)data_006F747C;
    mStart = start;
    mSize = size;
    mParent = parent;
    mChildren.mStartEnd.mNext = &mChildren.mStartEnd;
    mChildren.mCount = 0;
    mChildren.mStartEnd.mPrev = &mChildren.mStartEnd;
    mChildrenOffset = -1;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mDisposers.mStartEnd.mNext = &mDisposers.mStartEnd;
    mDisposers.mCount = 0;
    mDisposers.mStartEnd.mPrev = &mDisposers.mStartEnd;
    mDisposersOffset = -1;
    mDirection = direction;
    mFlags = 4;
    if (isLockEnabled) mFlags = 5;
    sead::CriticalSection* criticalSection = NULL;
    s32 isLockNeeded = mFlags & 1;
    if (isLockNeeded != 0) isLockNeeded = 1;
    if (isLockNeeded != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    mChildrenOffset = 0x38;
    mDisposersOffset = 8;
    if (parent) {
        sead::CriticalSection* criticalSection2 = NULL;
        s32 isParentLockNeeded = parent->mFlags & 1;
        if (isParentLockNeeded != 0) isParentLockNeeded = 1;
        if (isParentLockNeeded != 0) {
            criticalSection2 = &parent->mCriticalSection;
            parent->mCriticalSection.lock();
        }
        parent->mChildren.mStartEnd.insertFront((sead::ListNode*)((u8*)this + parent->mChildrenOffset));
        parent->mChildren.mCount++;
        if (criticalSection2) criticalSection2->unlock();
    }
    if (criticalSection) criticalSection->unlock();
}

void sead::Heap::dispose(void* begin, void* end)
{
    mFlags |= 2;
    s32 disposersOffset = mDisposersOffset;
    s32 disposer = (s32)((u8*)mDisposers.mStartEnd.mNext + -disposersOffset);
    while (disposer != (s32)((u8*)this + -mDisposersOffset + 0x40)) {
        if (field<s32>(disposer, 0x4) == 0 || (((s32)begin | (s32)end) != 0 && ((u32)(s32)begin > (u32)disposer || (u32)disposer >= (u32)(s32)end))) {
            disposer = field<s32>(disposer, disposersOffset + 0x4) - disposersOffset;
        } else {
            vcall<void>(disposer, 0x0);
            disposersOffset = mDisposersOffset;
            disposer = (s32)((u8*)mDisposers.mStartEnd.mNext + -disposersOffset);
        }
    }
    mFlags &= ~2;
}

void sead::Heap::destruct()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 isLockNeeded = mFlags & 1;
    if (isLockNeeded != 0) isLockNeeded = 1;
    if (isLockNeeded != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    dispose(NULL, NULL);
    sead::Heap* parent = mParent;
    if (parent) {
        s32 isParentLockNeeded = parent->mFlags & 1;
        if (isParentLockNeeded != 0) isParentLockNeeded = 1;
        sead::CriticalSection* criticalSection2 = NULL;
        if (isParentLockNeeded != 0) {
            criticalSection2 = &parent->mCriticalSection;
            parent->mCriticalSection.lock();
        }
        ((sead::ListNode*)((u8*)this + parent->mChildrenOffset))->erase();
        parent->mChildren.mCount--;
        if (criticalSection2) criticalSection2->unlock();
    }
    if (!criticalSection) return;
    criticalSection->unlock();
}

sead::Heap::~Heap()
{
    unk18 = (s32)data_006F747C;
}
