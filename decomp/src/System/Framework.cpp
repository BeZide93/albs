#include "System/TaskMgrInitializeArg.hpp"

#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Framework.hpp"
#include "System/Heap.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/SafeString.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

sead::Framework::Framework()
{
    mIsResetReserved = false;
    mResetParameter = 0;
    mResetSlots.mStartEnd.mNext = &mResetSlots.mStartEnd;
    mResetSlots.mCount = 0;
    mResetSlots.mStartEnd.mPrev = &mResetSlots.mStartEnd;
    mTaskMgr = NULL;
    mMethodTreeMgr = NULL;
    mMethodTreeMgrHeap = NULL;
}

sead::TaskMgr* sead::TaskMgr::createInstance(sead::TaskMgrInitializeArg* arg)
{
    return (sead::TaskMgr*)new (arg->mHeap, 4) sead::TaskMgr(arg);
}

void sead::TaskMgr::destroyAllAndCreateRoot()
{
    mCriticalSection.lock();
    sead::TaskBase* rootTask = mRootTask;
    if (rootTask && mFramework->mMethodTreeMgr->mCriticalSection.tryLock()) {
        doDestroyTask(rootTask);
        mFramework->mMethodTreeMgr->mCriticalSection.unlock();
    }
    sead::ListNode* next = mPrepareList.mStartEnd.mNext;
    while ((s32)next != (s32)&mPrepareList) {
        s32 list = field<s32>(next, 0xC);
        sead::ListNode* listNode = next;
        next = next->mNext;
        if (list != 0) {
            field<s32>(listNode, 0xC) = 0;
            listNode->erase();
            mPrepareList.mCount--;
        }
    }
    sead::ListNode* next2 = mActiveList.mStartEnd.mNext;
    while ((s32)next2 != (s32)&mActiveList) {
        s32 list2 = field<s32>(next2, 0xC);
        sead::ListNode* listNode2 = next2;
        next2 = next2->mNext;
        if (list2 != 0) {
            field<s32>(listNode2, 0xC) = 0;
            listNode2->erase();
            mActiveList.mCount--;
        }
    }
    s32 v12 = field<s32>(this, 0x60);
    while (v12 != (s32)((u8*)this + 0x5C)) {
        s32 list3 = field<s32>(v12, 0xC);
        sead::ListNode* listNode3 = (sead::ListNode*)v12;
        v12 = field<s32>(v12, 0x4);
        if (list3 != 0) {
            field<s32>(listNode3, 0xC) = 0;
            listNode3->erase();
            field<s32>(this, 0x64)--;
        }
    }
    sead::ListNode* next3 = mDestroyableList.mStartEnd.mNext;
    while ((s32)next3 != (s32)&mDestroyableList) {
        s32 list4 = field<s32>(next3, 0xC);
        sead::ListNode* listNode4 = next3;
        next3 = next3->mNext;
        if (list4 != 0) {
            field<s32>(listNode4, 0xC) = 0;
            listNode4->erase();
            mDestroyableList.mCount--;
        }
    }
    for (s32 i = 0; sRootHeapNum > i; i++) {
        sead::Heap* rootHeap = mHeapArray.mHeaps[i];
        if (rootHeap) rootHeap->freeAll();
    }
    initialize();
    mRootTask = NULL;
    mRootTaskArg.mTag = 1;
    mRootTaskArg.mOutTask = &mRootTask;
    mRootTaskArg.mFader = NULL;
    mCriticalSection.lock();
    sead::FaderTaskBase* fader = mRootTaskArg.mFader;
    if (!fader) {
        pushCreateRequest(&mRootTaskArg, NULL);
        mCriticalSection.unlock();
    } else {
        fader->createTask(&mRootTaskArg);
        mCriticalSection.unlock();
    }
    mCriticalSection.unlock();
}

// Tells everybody on the list, then starts the task tree anew.
void sead::Framework::procReset()
{
    if (mIsResetReserved) {
        sead::ListNode* next = mResetSlots.mStartEnd.mNext;
        s32 resetParameter = mResetParameter;
        for (;;) {
            sead::ListNode* next2 = next->mNext;
            if ((s32)next == (s32)&mResetSlots) break;
            s32 callback = field<s32>(field<s32>(next, 0x8), 0x20);
            if (callback != 0) vcall<void>(callback, 0x0, resetParameter);
            next = next2;
        }
        mTaskMgr->destroyAllAndCreateRoot();
        mIsResetReserved = false;
        mResetParameter = 0;
    }
}

// Nintendo's sead::Framework::run: makes the managers of methods and tasks, and then calls run(), which has the main loop.
void sead::Framework::runWithHeap(sead::Heap* heap, sead::SafeString* rootTaskArg, void* arg)
{
    sead::TaskMgrInitializeArg initArg;
    initRun();
    sead::ExpHeap* methodTreeHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("sead::MethodTreeMgr"), heap, 1, false);
    mMethodTreeMgr = (sead::MethodTreeMgr*)vcall<s32>(this, 0x30, (s32)methodTreeHeap);
    methodTreeHeap->adjust();
    mMethodTreeMgrHeap = methodTreeHeap;
    initArg.mFramework = this;
    initArg.mMaxCreateNum = 32;
    initArg.mStackSize = 0x8000;
    initArg.mPriority = -1;
    initArg.mRootTaskArg = rootTaskArg;
    initArg.mHeap = heap;
    s32 v7 = field<s32>(arg, 0x0);
    if (v7 != 0) initArg.mStackSize = v7;
    s32 priority = field<s32>(arg, 0x4);
    if (priority != -1) initArg.mPriority = priority;
    mTaskMgr = sead::TaskMgr::createInstance(&initArg);
    run();
}

void sead::Framework::initRun()
{

}

void sead::Framework::run()
{

}
