#include "System/TaskBase.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/DelegateThread.hpp"
#include "System/Framework.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/MethodType.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 data_006A8B18[];

sead::TaskBase::TaskBase(sead::TaskConstructArg* a1, const char* a2)
{
    ((sead::TreeNode*)&mParentNode)->clearLinks();
    mNodeObject = this;
    mName.mStringTop = (const char*)data_006A8B18;
    mParameter = a1->mParameter;
    field<s32>(this, 0x30) = 0;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListObject = this;
    mList = NULL;
    sead::HeapArray* heapArray = a1->mHeapArray;
    f32 heaps = flt((s32)heapArray->mHeaps[1]);
    f32 heaps2 = flt((s32)heapArray->mHeaps[2]);
    f32 heaps3 = flt((s32)heapArray->mHeaps[3]);
    f32 x5 = field<f32>(heapArray, 0x10);
    f32 primaryIndex = flt(heapArray->mPrimaryIndex);
    (f32&)mHeapArray.mHeaps[0] = flt((s32)heapArray->mHeaps[0]);
    (f32&)mHeapArray.mHeaps[1] = heaps;
    (f32&)mHeapArray.mHeaps[2] = heaps2;
    (f32&)mHeapArray.mHeaps[3] = heaps3;
    field<f32>(this, 0x54) = x5;
    (f32&)mHeapArray.mPrimaryIndex = primaryIndex;
    mTaskMgr = a1->mTaskMgr;
    unk64 = 0;
    unk68 = 0;
    mState = 0;
    mTag = 1;
    mName.mStringTop = a2;
}

// Destroys the children first.
void sead::TaskMgr::doDestroyTask(sead::TaskBase* task)
{
    s32 b30[7];
    mCriticalSection.lock();
    for (;;) {
        sead::TreeNode* childNode = task->mChildNode;
        if (!childNode) break;
        doDestroyTask(childNode->mObject);
    }
    if (changeTaskState(task, 7)) {
        ((sead::TreeNode*)&task->mParentNode)->detachAll();
        sead::Heap* heaps = task->mHeapArray.mHeaps[0];
        sead::Heap* heaps2 = task->mHeapArray.mHeaps[1];
        sead::Heap* heaps3 = task->mHeapArray.mHeaps[2];
        sead::Heap* heaps4 = task->mHeapArray.mHeaps[3];
        s32 v6 = field<s32>(task, 0x54);
        b30[5] = task->mHeapArray.mPrimaryIndex;
        s32 i = 0;
        b30[0] = (s32)heaps;
        b30[1] = (s32)heaps2;
        b30[2] = (s32)heaps3;
        b30[3] = (s32)heaps4;
        b30[4] = v6;
        s32 sRootHeapNum2 = sRootHeapNum;
        if (sRootHeapNum2 > 0) {
            do {
                s32 v7 = b30[i];
                if (v7 != 0) vcall<void>(v7, 0x10);
                i++;
            } while (i < sRootHeapNum2);
        }
    }
    mCriticalSection.unlock();
}

void sead::TaskMgr::destroyTaskSync(sead::TaskBase* task)
{
    if (!mFramework->mMethodTreeMgr->mCriticalSection.tryLock()) return;
    doDestroyTask(task);
    mFramework->mMethodTreeMgr->mCriticalSection.unlock();
}

void sead::TaskBase::enterCommon()
{
    attachCalcImpl();
    attachDrawImpl();
    pauseCalc(false);
    pauseDraw(false);
    enter();
}

void sead::TaskBase::attachMethod(s32 methodType, sead::MethodTreeNode* node)
{
    sead::MethodTreeMgr* methodTreeMgr = mTaskMgr->mFramework->mMethodTreeMgr;
    methodTreeMgr->attachMethod((MethodType)methodType, node);
}

void sead::TaskBase::exit()
{

}

void sead::TaskBase::enter()
{

}

void sead::TaskBase::onEvent()
{

}

void sead::TaskBase::prepare()
{

}

sead::TaskCreateArg::TaskCreateArg()
{
    mClassId.mType = 0;
    mClassId.mFactory = 0;
    mPrimaryHeapIndex = 0;
    mParent = NULL;
    mParameter = 0;
    mFader = NULL;
    field<s32>(this, 0x68) = 0;
    mOutTask = NULL;
    mSlot = NULL;
    field<s32>(this, 0x74) = -1;
    mTag = 1;
    mConstructCallback = 0;
}

sead::TaskBase::~TaskBase()
{
    sead::TaskMgr* taskMgr = mTaskMgr;
    if (taskMgr) {
        for (;;) {
            sead::TreeNode* childNode = mChildNode;
            if (!childNode) break;
            mTaskMgr->destroyTaskSync(childNode->mObject);
        }
    }
    mState = 7;
    ((sead::TreeNode*)&mParentNode)->detachAll();
    sead::ListImpl* list = mList;
    if (list) {
        mList = NULL;
        mListNode.erase();
        list->mCount--;
    }
}

sead::MethodTreeMgr* sead::TaskBase::getMethodTreeMgr()
{
    return mTaskMgr->mFramework->mMethodTreeMgr;
}
