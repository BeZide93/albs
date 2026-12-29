#include "System/TaskMgrHeap.hpp"

#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/DelegateThread.hpp"
#include "System/FrameworkArg.hpp"
#include "System/SafeString.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void sead::TaskMgr::createHeap(sead::HeapArray* out, sead::TaskCreateArg* arg)
{
    out->mPrimaryIndex = arg->mPrimaryHeapIndex;
    s32 sRootHeapNum2 = sRootHeapNum;
    mCriticalSection.lock();
    for (s32 i = 0; i < sRootHeapNum2; i++) {
        sead::HeapPolicy* heapPolicy = &arg->mHeapPolicies[0];
        if ((u32)sRootHeapNum > (u32)i) heapPolicy = &heapPolicy[i];
        if (!heapPolicy->mIsOmitted) {
            sead::Heap* parent = heapPolicy->mParent;
            if (!parent) {
                sead::TaskBase* parentTask = arg->mParent;
                parent = !parentTask ? mHeapArray.mHeaps[i] : parentTask->mHeapArray.mHeaps[i];
            }
            if (parent) {
                sead::ExpHeap* newHeap = NULL;
                s32 freeSizeLeft = heapPolicy->mFreeSizeLeft;
                s32 direction = !heapPolicy->mIsReversed ? 1 : -1;
                if (freeSizeLeft != 0 && heapPolicy->mSize == 0) {
                    u32 maxAllocatableSize = parent->getMaxAllocatableSize(4);
                    s32 keptSize = heapPolicy->mFreeSizeLeft;
                    if ((u32)keptSize < maxAllocatableSize) newHeap = sead::ExpHeap::tryCreate(maxAllocatableSize - keptSize, sead::SafeString("TaskHeap"), parent, direction, false);
                } else {
                    newHeap = sead::ExpHeap::tryCreate(heapPolicy->mSize, sead::SafeString("TaskHeap"), parent, direction, false);
                }
                out->mHeaps[i] = newHeap;
                goto L5A;
            }
        }
        out->mHeaps[i] = NULL;
    L5A:;
    }
    mCriticalSection.unlock();
}

// Whether the task and everything below it waits for its end.
bool sead::TaskMgr::isDestroyable(sead::TaskBase* task)
{
    mCriticalSection.lock();
    s32 v3 = field<s32>(task, 0x30);
    if ((v3 & 2) != 0 && (v3 & 4) != 0 && task->mState == 4) {
        for (;;) {
            sead::TreeNode* childNode = task->mChildNode;
            if (!childNode) break;
            if (!isDestroyable(childNode->mObject)) goto L16;
        }
        mCriticalSection.unlock();
        return true;
    }
L16:;
    mCriticalSection.unlock();
    return false;
}
