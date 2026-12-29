#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

s32 SleepMgr::removeBusyThread(sead::Thread* thread)
{
    s32 i;
    void** ptrs2;
    s32 ptrNum = (s32)thread;
    s32 ptrNum2 = mBusyThreads.mPtrNum;
    if (ptrNum2 <= 0) {
        i = 0;
    } else {
        i = ptrNum2 & 1;
        s32 j = 0;
        if (i > 0) {
            void** ptrs = mBusyThreads.mPtrs;
            while ((u32)(s32)ptrs[j] != (u32)ptrNum) {
                j++;
                if (i <= j) goto L14;
            }
            i = j;
            goto L20;
        }
    }
L14:;
    if (i >= ptrNum2) return ptrNum;
    ptrs2 = mBusyThreads.mPtrs;
    do {
        if ((u32)(s32)ptrs2[i] == (u32)ptrNum) goto L20;
        if ((u32)(s32)ptrs2[i + 1] == (u32)ptrNum) {
            i++;
            goto L20;
        }
        i += 2;
    } while (ptrNum2 > i);
    return ptrNum;
L20:;
    if (i >= 0) {
        mBusyThreads.erase(i, 1);
        ptrNum = mBusyThreads.mPtrNum;
        if (ptrNum != 0) ptrNum = 1;
        mIsAnyThreadBusy = ptrNum;
    }
    return ptrNum;
}

void SleepMgr::addBusyThread(sead::Thread* thread)
{
    s32 i;
    void** ptrs2;
    s32 ptrNum = mBusyThreads.mPtrNum;
    if (ptrNum <= 0) {
        i = 0;
    } else {
        i = ptrNum & 1;
        s32 j = 0;
        if (i > 0) {
            void** ptrs = mBusyThreads.mPtrs;
            while ((s32)ptrs[j] != (s32)thread) {
                j++;
                if (i <= j) goto L12;
            }
            i = j;
            goto L1E;
        }
    }
L12:;
    if (i >= ptrNum) goto L20;
    ptrs2 = mBusyThreads.mPtrs;
    for (;;) {
        if ((s32)ptrs2[i] == (s32)thread) goto L1E;
        if ((s32)ptrs2[i + 1] == (s32)thread) break;
        i += 2;
        if (ptrNum <= i) goto L20;
    }
    i++;
L1E:;
    if (i >= 0) return;
L20:;
    if (ptrNum < mBusyThreads.mPtrNumMax) {
        mBusyThreads.mPtrs[ptrNum] = thread;
        mBusyThreads.mPtrNum++;
    }
    mIsAnyThreadBusy = true;
}

void SleepMgr::endScenePreparation()
{
    if (mIsScenePreparing) mIsScenePreparing = false;
}
