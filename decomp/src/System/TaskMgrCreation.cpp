#include "System/TaskMgrCreation.hpp"

#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/DelegateThread.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskCreateContext.hpp"
#include "System/TaskCreateContextList.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void sead::TaskMgr::beforeCalc()
{
    calcCreation();
}

void sead::TaskMgr::calcCreation()
{
    sead::HeapArray heapArray;
    s32 context;
    if (!mCriticalSection.tryLock()) return;
    sead::TaskCreateContextList* createContexts = mCreateContexts;
    s32 contextNum = createContexts->mList.mCount;
    if (contextNum != 0) {
        if (contextNum > 0) {
            sead::ListNode* next = createContexts->mList.mStartEnd.mNext;
            if (next) {
                context = (s32)((u8*)next + -0x94);
                goto L11;
            }
        }
        context = 0;
    L11:;
        if (context != 0) {
            sead::TaskBase* task = (sead::TaskBase*)field<s32>(context, 0x0);
            if (!task) {
                heapArray.mPrimaryIndex = 0;
                field<s32>(&heapArray, 0x10) = 0;
                createHeap(&heapArray, (sead::TaskCreateArg*)(context + 4));
                sead::TaskBase* newTask = doCreateTask((sead::TaskCreateArg*)(context + 4), &heapArray);
                s32 sRootHeapNum2 = sRootHeapNum;
                for (s32 i = 0; i < sRootHeapNum2; i++) {
                    sead::Heap* taskHeap = newTask->mHeapArray.mHeaps[i];
                    if (taskHeap) taskHeap->mName.mStringTop = newTask->mName.mStringTop;
                }
                field<s32>(context, 0x0) = (s32)newTask;
                changeTaskState(newTask, 1);
            } else if (task->mState == 2) {
                changeTaskState(task, 4);
                s32 outTask = field<s32>(context, 0x70);
                s32 createEvent = context + 0x84;
                if (outTask != 0) field<s32>(outTask, 0x0) = (s32)task;
                s32 node = field<s32>(context, 0x8C);
                for (;;) {
                    s32 nextNode = field<s32>(node, 0x4);
                    if (node == createEvent + 4) break;
                    s32 delegate = field<s32>(field<s32>(node, 0x8), 0x20);
                    if (delegate != 0) vcall<void>(delegate, 0x0, (s32)task);
                    node = nextNode;
                }
                sead::TaskCreateContextList* createContexts2 = mCreateContexts;
                ((sead::ListNode*)(context + 0x94))->erase();
                s32 event = context + 0x84;
                createContexts2->mList.mCount--;
                field<s32>(context, 0x84) = (s32)data_006F550C;
                s32 slotNode = field<s32>(context, 0x8C);
                while (slotNode != event + 4) {
                    s32 slot = field<s32>(slotNode, 0x8);
                    slotNode = field<s32>(slotNode, 0x4);
                    if (field<u8>(slot, 0x38) != 0) {
                        s32 slotList = field<s32>(slot, 0x1C);
                        if (slotList != 0) {
                            field<s32>(slot, 0x1C) = 0;
                            ((sead::ListNode*)(slot + 16))->erase();
                            field<s32>(slotList, 0x8)--;
                        }
                        field<u8>(slot, 0x38) = 0;
                    }
                }
                field<s32>(context, 0x0) = (s32)createContexts2->mFreeHead;
                createContexts2->mFreeHead = (sead::TaskCreateContext*)context;
            }
        }
    }
    mCriticalSection.unlock();
}

sead::TaskBase* sead::TaskMgr::doCreateTask(sead::TaskCreateArg* arg, sead::HeapArray* heaps)
{
    sead::TaskClassId classId;
    sead::TaskConstructArg constructArg;
    s32 prevHeap;
    mCriticalSection.lock();
    classId = arg->mClassId;
    u8 tag = arg->mTag;
    sead::Heap* primaryHeap = heaps->mHeaps[heaps->mPrimaryIndex];
    if (!primaryHeap) {
        prevHeap = 1;
    } else {
        prevHeap = (s32)sHeapMgr->setCurrentHeap(primaryHeap);
    }
    constructArg.mHeapArray = heaps;
    constructArg.mTaskMgr = this;
    constructArg.mParameter = 0;
    constructArg.mParameter = arg->mParameter;
    sead::TaskBase* task = classId.create(&constructArg);
    sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
    if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    copy<2>(&task->unk64, &classId);
    task->mTag = tag;
    sead::TaskBase* parent = arg->mParent;
    if (parent) ((sead::TreeNode*)&parent->mParentNode)->pushBackChild(task ? (sead::TreeNode*)&task->mParentNode : NULL);
    mCriticalSection.unlock();
    return task;
}
