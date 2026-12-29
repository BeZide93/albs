#include "System/TaskMgr.hpp"

#include "Actor/Object/MapLoruleCastle.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Heap/S_0079E050.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/NullFaderTaskTypes.hpp"
#include "Library/Svc.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/DelegateThread.hpp"
#include "System/Heap.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskCreateContext.hpp"
#include "System/TaskCreateContextList.hpp"
#include "System/TaskDelegateSlot.hpp"
#include "System/TaskMgrCreation.hpp"
#include "System/TaskMgrInitializeArg.hpp"
#include "System/TaskMgrThreadDelegate.hpp"
#include "System/TaskRoot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006A8B24[];

void sead::ResourceMgr::postCreateResources()
{
    sead::ListNode* next = mPostCreateResources.mStartEnd.mNext;
    while ((s32)next != (s32)&mPostCreateResources) {
        ((sead::Resource*)field<s32>(next, 0x8))->postCreate();
        next = mPostCreateResources.mStartEnd.mNext;
    }
}

void sead::ResourceMgr::removeFromPostCreateList(sead::Resource* resource)
{
    sead::ListNode* listNode = resource ? &resource->mListNode : NULL;
    if (field<s32>(listNode, 0xC) != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        mPostCreateResources.mCount--;
    }
}

void sead::TaskMgr::appendToList(sead::ListImpl* list, sead::TaskBase* task)
{
    mCriticalSection.lock();
    sead::ListImpl* list2 = task->mList;
    if (list2) {
        task->mList = NULL;
        task->mListNode.erase();
        list2->mCount--;
    }
    sead::ListNode* next = list->mStartEnd.mNext;
    while ((s32)next != (s32)list) {
        s32 other = field<s32>(next, 0x8);
        if (field<u8>(other, 0x61) < task->mTag) {
            sead::ListImpl* list4 = task->mList;
            s32 otherList = field<s32>(other, 0x40);
            if (list4) {
                task->mList = NULL;
                task->mListNode.erase();
                list4->mCount--;
            }
            task->mList = (sead::ListImpl*)otherList;
            ((sead::ListNode*)(other + 0x34))->insertFront(&task->mListNode);
            field<s32>(otherList, 0x8)++;
            mCriticalSection.unlock();
            return;
        }
        next = next->mNext;
    }
    sead::ListImpl* list3 = task->mList;
    if (list3) {
        task->mList = NULL;
        task->mListNode.erase();
        list3->mCount--;
    }
    task->mList = list;
    list->mStartEnd.insertFront(&task->mListNode);
    list->mCount++;
    mCriticalSection.unlock();
}

// 1 preparing, 2 prepared, 4 running, 6 about to be destroyed, 7 destroyed.
bool sead::TaskMgr::changeTaskState(sead::TaskBase* task, s32 state)
{
    sead::ListNode* listNode;
    sead::ListImpl* list;
    sead::DelegateThread* prepareThread;
    sead::ListImpl* list2;
    sead::ResourceMgr* sResourceMgr2;
    mCriticalSection.lock();
    u8 state2 = task->mState;
    if (state2 != state) {
        switch (state) {
        case 1:
            if (state2 != 0) goto L52;
            task->mState = 1;
            appendToList(&mPrepareList, task);
            prepareThread = mPrepareThread;
            if (prepareThread && !prepareThread->sendMessage(1, 1)) goto L52;
            goto L71;
        case 2:
            task->mState = 2;
            listNode = &task->mListNode;
            list = task->mList;
            if (!list) goto L71;
            break;
        case 4:
            task->mState = 4;
            list2 = task->mList;
            if (list2) {
                task->mList = NULL;
                task->mListNode.erase();
                list2->mCount--;
            }
            appendToList(&mActiveList, task);
            sResourceMgr2 = sResourceMgr;
            if (sResourceMgr2) sResourceMgr2->postCreateResources();
            task->enterCommon();
            goto L71;
        case 5:
            task->mState = 5;
            goto L71;
        case 6:
            if (state2 != 4) goto L52;
            task->mState = 6;
            task->detachCalcImpl();
            task->detachDrawImpl();
            appendToList(&mDestroyableList, task);
            goto L71;
        case 7:
            task->exit();
            task->mState = 7;
            listNode = &task->mListNode;
            list = task->mList;
            if (!list) goto L71;
            break;
        case 0: case 3: default:
            goto L52;
        }
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        list->mCount--;
    L71:;
        mCriticalSection.unlock();
        return true;
    }
L52:;
    mCriticalSection.unlock();
    return false;
}

bool sead::TaskMgr::pushCreateRequest(sead::TaskCreateArg* arg, sead::TaskDelegateSlot* slot)
{
    sead::TaskCreateContext* context;
    mCriticalSection.lock();
    sead::TaskCreateContextList* createContexts = mCreateContexts;
    if (createContexts->mList.mCount < createContexts->mMaxNum) {
        sead::TaskCreateContext* freeHead = createContexts->mFreeHead;
        if (freeHead) {
            createContexts->mFreeHead = (sead::TaskCreateContext*)freeHead->mTask;
            freeHead->mTask = NULL;
            new (&freeHead->mArg) sead::TaskCreateArg();
            freeHead->mCreateEvent = (s32)data_006F550C;
            freeHead->mSlots.mStartEnd.mNext = &freeHead->mSlots.mStartEnd;
            freeHead->mSlots.mCount = 0;
            freeHead->mSlots.mStartEnd.mPrev = &freeHead->mSlots.mStartEnd;
            freeHead->mListNode.mPrev = NULL;
            context = freeHead;
            freeHead->mListNode.mNext = NULL;
        } else {
            context = NULL;
        }
        createContexts->mList.mStartEnd.insertFront(&context->mListNode);
        createContexts->mList.mCount++;
        if (context) {
            memcpy(&context->mArg, arg, 128);
            sead::TaskDelegateSlot* slot2 = arg->mSlot;
            if (slot) {
                s32* slotEvent = &context->mCreateEvent;
                if (slot->mIsConnected) {
                    sead::ListImpl* list = slot->mList;
                    if (list) {
                        slot->mList = NULL;
                        slot->mListNode.erase();
                        list->mCount--;
                    }
                    slot->mIsConnected = false;
                }
                sead::ListImpl* list2 = slot->mList;
                if (list2) {
                    slot->mList = NULL;
                    slot->mListNode.erase();
                    list2->mCount--;
                }
                slot->mList = (sead::ListImpl*)&slotEvent[1];
                ((sead::ListNode*)&slotEvent[1])->insertFront(&slot->mListNode);
                slotEvent[3]++;
                slot->mIsConnected = true;
            }
            if (slot2) {
                s32* slotEvent2 = &context->mCreateEvent;
                if (slot2->mIsConnected) {
                    sead::ListImpl* list3 = slot2->mList;
                    if (list3) {
                        slot2->mList = NULL;
                        slot2->mListNode.erase();
                        list3->mCount--;
                    }
                    slot2->mIsConnected = false;
                }
                sead::ListImpl* list4 = slot2->mList;
                if (list4) {
                    slot2->mList = NULL;
                    slot2->mListNode.erase();
                    list4->mCount--;
                }
                slot2->mList = (sead::ListImpl*)&slotEvent2[1];
                ((sead::ListNode*)&slotEvent2[1])->insertFront(&slot2->mListNode);
                slotEvent2[3]++;
                slot2->mIsConnected = true;
            }
            mCriticalSection.unlock();
            return true;
        }
    }
    mCriticalSection.unlock();
    return false;
}

static sead::TaskMgrThreadDelegate* createPrepareDelegate(sead::TaskMgr* mgr, sead::Heap* heap)
{
    sead::TaskMgrThreadDelegate* delegate = new (heap, 4) sead::TaskMgrThreadDelegate;
    if (delegate == NULL) return NULL;
    delegate->mOwner = mgr;
    (void (sead::TaskMgr::*&)(sead::Thread*, s32))delegate->mFunction = &sead::TaskMgr::prepareTask;
    return delegate;
}

static sead::DelegateThread* createPrepareThread(sead::TaskMgr* mgr, sead::Heap* heap)
{
    enum { cDefaultPriority = 17, cQuitMessage = 0x7FFFFFFF };

    s32 priority = mgr->mInitializeArg.mPriority;
    if (priority == -1) priority = cDefaultPriority;
    return new (heap, 4) sead::DelegateThread("Prepare Thread", (sead::ThreadDelegate*)createPrepareDelegate(mgr, heap), heap, priority, 0, cQuitMessage, mgr->mInitializeArg.mStackSize, 32);
}

// While a context is free, its first word leads to the next free one.
static void allocContexts(sead::TaskCreateContextList* list, s32 num, sead::Heap* heap)
{
    if (num <= 0) return;
    sead::TaskCreateContext* contexts = (sead::TaskCreateContext*)new (heap, 4) u8[num * sizeof(sead::TaskCreateContext)];
    if (contexts == NULL) return;
    list->mFreeHead = contexts;
    for (s32 i = 0; i < num - 1; i++) *(sead::TaskCreateContext**)&contexts[i] = &contexts[i + 1];
    *(sead::TaskCreateContext**)&contexts[num - 1] = NULL;
    list->mWork = contexts;
    list->mMaxNum = num;
}

static sead::TaskCreateContextList* createContextList(s32 num, sead::Heap* heap)
{
    sead::TaskCreateContextList* list = new (heap, 4) sead::TaskCreateContextList();
    if (list == NULL) return NULL;
    allocContexts(list, num, heap);
    return list;
}

void sead::TaskMgr::initialize()
{
    enum { cState_Running = 4 };

    sead::Heap* heap = mHeapArray.mHeaps[mHeapArray.mPrimaryIndex];

    mPrepareThread = createPrepareThread(this, heap);
    mPrepareThread->start();

    sead::HeapArray heaps;
    heaps.mPrimaryIndex = 0;
    heaps.mHeaps[0] = heap;
    for (s32 i = 0; i < 4; i++) heaps.mIsAdjusted[i] = false;
    sead::TaskConstructArg arg;
    arg.mHeapArray = &heaps;
    arg.mTaskMgr = this;
    arg.mParameter = 0;

    mDefaultFader = new (heap, 4) NullFaderTask(&arg);
    mDefaultFader->mName = "NullFader";
    mDefaultFader->mState = cState_Running;

    mCreateContexts = createContextList(mMaxCreateNum, heap);
}

sead::TaskBase* sead::TaskMgr::findTask(const sead::TaskClassId& id)
{
    s32 b40[3];
    s32 string[3];
    s32 task;
    s32 isSameName;
    mCriticalSection.lock();
    sead::ListNode* next = mActiveList.mStartEnd.mNext;
    for (;;) {
        if ((s32)next == (s32)&mActiveList) {
            mCriticalSection.unlock();
            return NULL;
        }
        task = field<s32>(next, 0x8);
        if (field<u8>(task, 0x60) == 4) {
            u8 classType = field<u8>(task, 0x64);
            if (classType == id.mType) {
                if (classType == 1) {
                    if (field<s32>(task, 0x68) == id.mFactory) break;
                } else if (classType == 2) {
                    if (field<s32>(task, 0x68) == id.mFactory) break;
                } else if (classType == 3) {
                    new (((sead::SafeString*)string)) sead::SafeString((const char*)field<s32>(task, 0x68));
                    s32 factory = id.mFactory;
                    field<s32>(b40, 0x8) = (s32)b40;
                    new (b40) sead::SafeString((const char*)factory);
                    ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)string));
                    const char* p = ((sead::SafeString*)string)->cstr();
                    s32 v7 = field<s32>(b40, 0x8);
                    const char* p2 = p;
                    ((void (*)(s32, s32))field<s32>(field<s32>(b40, 0x0), 0x8))(v7, v7);
                    if ((u32)(s32)p2 != (u32)field<s32>(b40, 0x4)) {
                        s32 v10 = field<s32>(b40, 0x4);
                        const char* stringTop = ((sead::SafeString*)string)->mStringTop;
                        for (s32 i = 0; i <= 0x40000; i++) {
                            s32 stringTop2 = (s8)stringTop[i];
                            if (stringTop2 != field<s8>(v10, i)) break;
                            if (stringTop2 == 0) goto L3C;
                        }
                        isSameName = 0;
                        goto L46;
                    }
                L3C:;
                    isSameName = 1;
                L46:;
                    if (isSameName != 0) break;
                }
            }
        }
        next = next->mNext;
    }
    mCriticalSection.unlock();
    return (sead::TaskBase*)task;
}

void sead::TaskMgr::prepareTask(sead::Thread* thread, s32 message)
{
    s32 previousHeap;
    s32 createContext;
    s32 nextNode;
    sead::TaskBase* taskBase = NULL;
    mCriticalSection.lock();
    sead::ListNode* next = mPrepareList.mStartEnd.mNext;
    if ((s32)next != (s32)&mPrepareList) taskBase = (sead::TaskBase*)field<s32>(next, 0x8);
    mCriticalSection.unlock();
    if (taskBase) {
        sead::Heap* primaryHeap = taskBase->mHeapArray.mHeaps[taskBase->mHeapArray.mPrimaryIndex];
        if (!primaryHeap) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(primaryHeap);
        }
        taskBase->prepare();
        sead::TaskCreateContextList* createContexts = mCreateContexts;
        if (createContexts->mList.mCount <= 0) {
            createContext = 0;
        } else {
            sead::ListNode* next2 = createContexts->mList.mStartEnd.mNext;
            if (!next2) goto L2E;
            createContext = (s32)((u8*)next2 + -0x94);
        }
        if (createContext != 0) {
            do {
                if ((u32)field<s32>(createContext, 0x0) == (u32)(s32)taskBase) goto L2F;
                nextNode = field<s32>(createContext, 0x98);
                if ((u32)nextNode == (u32)(s32)createContexts) break;
                createContext = nextNode - 0x94;
            } while (nextNode != 0x94);
        }
    L2E:;
        createContext = 0;
    L2F:;
        s32 sRootHeapNum2 = sRootHeapNum;
        for (s32 i = 0; sRootHeapNum2 > i; i++) {
            s32 heapPolicy = createContext + 0xC;
            if ((u32)sRootHeapNum2 > (u32)i) heapPolicy = heapPolicy + i * 0x14;
            if (field<u8>(heapPolicy, 0x10) != 0) taskBase->adjustHeapImpl(i, field<s32>(heapPolicy, 0xC));
            sRootHeapNum2 = sRootHeapNum;
        }
        changeTaskState(taskBase, 2);
        if (previousHeap != 1) sHeapMgr->setCurrentHeap((sead::Heap*)previousHeap);
    }
    nn::os::yieldThread();
}

sead::TaskMgr::TaskMgr(sead::TaskMgrInitializeArg* arg)
{
    mFramework = arg->mFramework;
    mPrepareThread = NULL;
    mDefaultFader = NULL;
    mPrepareList.mStartEnd.mNext = &mPrepareList.mStartEnd;
    mPrepareList.mCount = 0;
    mPrepareList.mStartEnd.mPrev = &mPrepareList.mStartEnd;
    mPrepareDoneList.mStartEnd.mNext = &mPrepareDoneList.mStartEnd;
    mPrepareDoneList.mCount = 0;
    mPrepareDoneList.mStartEnd.mPrev = &mPrepareDoneList.mStartEnd;
    mActiveList.mStartEnd.mNext = &mActiveList.mStartEnd;
    mActiveList.mCount = 0;
    mActiveList.mStartEnd.mPrev = &mActiveList.mStartEnd;
    unk54 = (s32)((u8*)this + 0x50);
    unk58 = 0;
    field<s32>(this, 0x50) = (s32)((u8*)this + 0x50);
    field<s32>(this, 0x60) = (s32)((u8*)this + 0x5C);
    field<s32>(this, 0x64) = 0;
    field<s32>(this, 0x5C) = (s32)((u8*)this + 0x5C);
    mDestroyableList.mStartEnd.mNext = &mDestroyableList.mStartEnd;
    mDestroyableList.mCount = 0;
    mDestroyableList.mStartEnd.mPrev = &mDestroyableList.mStartEnd;
    mHeapArray.mPrimaryIndex = 0;
    field<s32>(this, 0x84) = 0;
    mMaxCreateNum = arg->mMaxCreateNum;
    mInitializeArg = *arg;
    ((sead::TreeNode*)((u8*)this + 0x140))->clearLinks();
    mCalcNode.mName.mStringTop = "";
    mCalcNode.mNodeObject = &mCalcNode;
    field<s32>(this, 0x154) = (s32)data_006F5988;
    mCalcNode.mCriticalSection = NULL;
    mCalcNode.mPauseFlag = 0;
    mCalcNode.mPauseEventDelegate = NULL;
    mCalcNode.unk4C = 0;
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = NULL;
        copy<2>((void*)mCalcNode.mDelegateFunction, (void*)data_006A8B24);
        field<s32>(this, 0x15C) = (s32)data_006F7830;
    }
    mRootTask = NULL;
    s32 i = 0;
    s32 sRootHeapNum2 = sRootHeapNum;
    if (sRootHeapNum2 > 0) {
        do {
            sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("sead::TaskMgr"), (u32)sRootHeapNum > (u32)i ? sHeapMgrRootHeaps[i] : NULL, 1, false);
            s32 heapPlace = (s32)((u8*)this + i * 4);
            i++;
            field<s32>(heapPlace, 0x74) = (s32)expHeap;
        } while (i < sRootHeapNum2);
    }
    initialize();
    memcpy(&mRootTaskArg, arg->mRootTaskArg, 128);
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
}

void sead::Resource::postCreate()
{
    vcall<void>(this, 0x10);
    sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
    if (!sResourceMgr2) return;
    sResourceMgr2->removeFromPostCreateList(this);
}
