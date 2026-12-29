#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/PauseEventDelegate.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern f32 data_006A8A94;
extern f32 data_006A8A98;
extern u8 data_006A8A9C[];
extern u8 data_006A8AA4[];
extern u8 data_006F7800[];

void sead::MethodTreeNode::lock()
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (!criticalSection) return;
    criticalSection->lock();
}

// Stops the children, too.
void sead::CalculateTask::pauseCalcRec(bool isPaused)
{
    s32 v;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        v = 0;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        v = 3;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, v);
L16:;
    mCalcNode.mPauseFlag = v;
    mCalcNode.unlock();
}

void sead::MethodTreeNode::unlock()
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (!criticalSection) return;
    criticalSection->unlock();
}

// Puts the task's function under that of its parent, or right under the root.
void sead::CalculateTask::attachCalcImpl()
{
    sead::CriticalSection* criticalSection = &getMethodTreeMgr()->mCriticalSection;
    criticalSection->lock();
    sead::TreeNode* parentNode = mParentNode;
    u8 tag = mTag;
    if (parentNode) parentNode = (sead::TreeNode*)parentNode->mObject;
    if (tag == 0) {
        attachMethod(0, &mCalcNode);
    } else if (!parentNode) {
        attachMethod(1, &mCalcNode);
    } else {
        ((sead::MethodTreeNode*)vcall<s32>(parentNode, 0x50, 1))->pushBackChild(&mCalcNode);
    }
    criticalSection->unlock();
}

void sead::CalculateTask::attachDrawImpl()
{

}

void sead::CalculateTask::detachDrawImpl()
{

}

sead::MethodTreeNode* sead::CalculateTask::getMethodTreeNode(s32 methodType)
{
    return (u32)methodType > 1 ? NULL : &mCalcNode;
}

void sead::CalculateTask::calc()
{

}

void sead::CalculateTask::pauseCalc(bool isPaused)
{
    s32 v;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        v = 0;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        v = 1;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, v);
L16:;
    mCalcNode.mPauseFlag = v;
    mCalcNode.unlock();
}

void sead::CalculateTask::pauseDraw(bool isPaused)
{

}

sead::CalculateTask::CalculateTask(sead::TaskConstructArg* a1, const char* a2)
    : sead::TaskBase(a1, a2)
{
    ((sead::TreeNode*)((u8*)this + 0x7C))->clearLinks();
    mCalcNode.mName.mStringTop = (const char*)data_006A8AA4;
    field<s32>(this, 0x90) = (s32)data_006F5988;
    mCalcNode.mNodeObject = &mCalcNode;
    mCalcNode.mPauseFlag = 0;
    mCalcNode.mCriticalSection = NULL;
    mCalcNode.mPauseEventDelegate = NULL;
    mCalcNode.unk4C = 0;
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = NULL;
        copy<2>((void*)mCalcNode.mDelegateFunction, (void*)data_006A8A9C);
        field<s32>(this, 0x98) = (s32)data_006F7830;
    }
    mCalcNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mCalcNode.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, 3);
    mCalcNode.mPauseFlag = 3;
    mCalcNode.unlock();
    f32 x13 = data_006A8A94;
    f32 x14 = data_006A8A98;
    mCalcNode.lock();
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = this;
        (f32&)mCalcNode.mDelegateFunction[0] = x13;
        (f32&)mCalcNode.mDelegateFunction[1] = x14;
        field<s32>(this, 0x98) = (s32)data_006F7800;
    }
    mCalcNode.unlock();
    if (a2) mCalcNode.mName.mStringTop = a2;
}

sead::CalculateTask::~CalculateTask()
{

}

void sead::CalculateTask::detachCalcImpl()
{
    mCalcNode.detachAll();
}
