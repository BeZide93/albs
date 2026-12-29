#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/DelegateThread.hpp"
#include "System/FrameworkArg.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskDelegateSlot.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskMgrCreation.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

sead::TaskBase* sead::TaskMgr::createTaskSync(sead::TaskCreateArg* arg)
{
    s32 b50[11];
    s32 prevHeap;
    mCriticalSection.lock();
    b50[9] = 0;
    b50[8] = 0;
    createHeap((sead::HeapArray*)&b50[4], arg);
    sead::TaskBase* task = doCreateTask(arg, (sead::HeapArray*)&b50[4]);
    s32 sRootHeapNum2 = sRootHeapNum;
    for (s32 i = 0; i < sRootHeapNum2; i++) {
        sead::Heap* taskHeap = task->mHeapArray.mHeaps[i];
        if (taskHeap) taskHeap->mName.mStringTop = task->mName.mStringTop;
    }
    s32 constructCallback = arg->mConstructCallback;
    if (constructCallback != 0) ((void (*)(s32))constructCallback)((s32)task);
    task->mState = 1;
    sead::Heap* primaryHeap = (sead::Heap*)b50[b50[9] + 4];
    if (!primaryHeap) {
        prevHeap = 1;
    } else {
        prevHeap = (s32)sHeapMgr->setCurrentHeap(primaryHeap);
    }
    task->prepare();
    sead::Heap* restoredHeap = (sead::Heap*)prevHeap;
    if (prevHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    s32 sRootHeapNum3 = sRootHeapNum;
    for (s32 j = 0; sRootHeapNum3 > j; j++) {
        sead::HeapPolicy* heapPolicy = &arg->mHeapPolicies[0];
        if ((u32)sRootHeapNum3 > (u32)j) heapPolicy = &heapPolicy[j];
        if (heapPolicy->mIsAdjusted) task->adjustHeapImpl(j, heapPolicy->mAdjustMargin);
        sRootHeapNum3 = sRootHeapNum;
    }
    changeTaskState(task, 2);
    changeTaskState(task, 4);
    if (arg->mSlot) {
        b50[0] = (s32)data_006F550C;
        b50[2] = (s32)&b50[1];
        b50[3] = 0;
        b50[1] = (s32)&b50[1];
        sead::TaskDelegateSlot* slot = arg->mSlot;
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
        slot->mList = (sead::ListImpl*)&b50[1];
        ((sead::ListNode*)&b50[1])->insertFront(&slot->mListNode);
        b50[3]++;
        slot->mIsConnected = true;
        s32 node = b50[2];
        for (;;) {
            s32 nextNode = field<s32>(node, 0x4);
            if ((u32)node == (u32)(s32)&b50[1]) break;
            s32 delegate = field<s32>(field<s32>(node, 0x8), 0x20);
            if (delegate != 0) vcall<void>(delegate, 0x0, (s32)task);
            node = nextNode;
        }
        s32 slotNode = b50[2];
        b50[0] = (s32)data_006F550C;
        while ((u32)slotNode != (u32)(s32)&b50[1]) {
            s32 connectedSlot = field<s32>(slotNode, 0x8);
            slotNode = field<s32>(slotNode, 0x4);
            if (field<u8>(connectedSlot, 0x38) != 0) {
                s32 slotList = field<s32>(connectedSlot, 0x1C);
                if (slotList != 0) {
                    field<s32>(connectedSlot, 0x1C) = 0;
                    ((sead::ListNode*)(connectedSlot + 16))->erase();
                    field<s32>(slotList, 0x8)--;
                }
                field<u8>(connectedSlot, 0x38) = 0;
            }
        }
    }
    sead::TaskBase** outTask = arg->mOutTask;
    if (outTask) *outTask = task;
    mCriticalSection.unlock();
    return task;
}
