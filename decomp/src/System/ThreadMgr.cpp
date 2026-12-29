#include "Library/OsLightEvent.hpp"
#include "Library/Svc.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/HeapFunctions.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "System/ThreadMgr.hpp"
#include "Types.hpp"

extern u16 sUsedThreadLocalSlots;

sead::ThreadMgr::ThreadMgr()
{
    mThreads.mStartEnd.mNext = &mThreads.mStartEnd;
    mThreads.mCount = 0;
    mThreads.mStartEnd.mPrev = &mThreads.mStartEnd;
    mMainThread = NULL;
    mCurrentThread.setValue(0);
}

void sead::ThreadLocalStorage::setValue(s32 value)
{
    field<s32>(tls(), mSlot * 4) = value;
}

// The system has 16 slots for each thread; takes the first that is free.
sead::ThreadLocalStorage::ThreadLocalStorage()
{
    s32 v;
    s32 i = 0;
    u16 sUsedThreadLocalSlots2 = sUsedThreadLocalSlots;
    while ((lsr(sUsedThreadLocalSlots2, i) & 1) != 0) {
        i++;
        v = i;
        if (v < 16) {
            if ((u32)v >= 16) break;
            continue;
        }
        i = -1;
    L15:;
        mSlot = i;
        if (i < 0) nn::err::handleFailure((s32)(s32)0xD8601838);
        return;
    }
    if ((u32)i >= 16) goto L15;
    sUsedThreadLocalSlots = sUsedThreadLocalSlots2 | lsl(1, i);
    goto L15;
}

void sead::ThreadLocalStorage::free()
{
    s32 slot = mSlot;
    if ((u32)slot < 16) {
        u16 sUsedThreadLocalSlots2 = sUsedThreadLocalSlots;
        if ((lsr(sUsedThreadLocalSlots2, slot) & 1) != 0) sUsedThreadLocalSlots = sUsedThreadLocalSlots2 & ~lsl(1, slot);
    }
}

sead::ThreadMgr::~ThreadMgr()
{
    s32 isAllDone;
    sead::ListNode* next = mThreads.mStartEnd.mNext;
    while ((s32)next != (s32)&mThreads) {
        s32 thread = field<s32>(next, 0x8);
        vcall<void>(thread, 0x18, 0);
        next = next->mNext;
    }
    do {
        sead::ListNode* next2 = mThreads.mStartEnd.mNext;
        isAllDone = 1;
        while ((s32)next2 != (s32)&mThreads) {
            s32 thread2 = field<s32>(next2, 0x8);
            next2 = next2->mNext;
            s32 threadState = field<s32>(thread2, 0x78);
            isAllDone = isAllDone & (threadState == 3 || threadState == 4 ? 1 : 0);
        }
        nn::os::yieldThread();
    } while (isAllDone == 0);
    sead::ListNode* next3 = mThreads.mStartEnd.mNext;
    while ((s32)next3 != (s32)&mThreads) {
        s32 thread3 = field<s32>(next3, 0x8);
        vcall<void>(thread3, 0x1C);
        next3 = next3->mNext;
    }
    sThreadMgr = NULL;
    mCurrentThread.free();
}
