#include "System/Task.hpp"

#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/PauseEventDelegate.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern f32 data_006A8B00;
extern f32 data_006A8B04;
extern f32 data_006A8B08;
extern f32 data_006A8B0C;
extern u8 data_006F7840[];

sead::Task::Task(sead::TaskConstructArg* a1, const char* a2)
    : sead::TaskBase(a1, a2), mCalcNode(NULL), mDrawNode(NULL)
{
    mCalcNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mCalcNode.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, 3);
    mCalcNode.mPauseFlag = 3;
    mCalcNode.unlock();
    mDrawNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate2 = mDrawNode.mPauseEventDelegate;
    if (pauseEventDelegate2) vcall<void>(pauseEventDelegate2, 0x0, (s32)&mDrawNode, 3);
    mDrawNode.mPauseFlag = 3;
    mDrawNode.unlock();
    f32 x21 = data_006A8B00;
    f32 x22 = data_006A8B04;
    mCalcNode.lock();
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = this;
        (f32&)mCalcNode.mDelegateFunction[0] = x21;
        (f32&)mCalcNode.mDelegateFunction[1] = x22;
        field<s32>(this, 0x98) = (s32)data_006F7840;
    }
    mCalcNode.unlock();
    if (a2) mCalcNode.mName.mStringTop = a2;
    f32 x23 = data_006A8B08;
    f32 x24 = data_006A8B0C;
    mDrawNode.lock();
    if (&mDrawNode.mDelegate) {
        mDrawNode.mDelegate.mObject = this;
        (f32&)mDrawNode.mDelegateFunction[0] = x23;
        (f32&)mDrawNode.mDelegateFunction[1] = x24;
        field<s32>(this, 0xE8) = (s32)data_006F7840;
    }
    mDrawNode.unlock();
    if (a2) mDrawNode.mName.mStringTop = a2;
}

void sead::Task::pauseCalcRec(bool isPaused)
{
    s32 flags;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        flags = 0;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        flags = 3;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, flags);
L16:;
    mCalcNode.mPauseFlag = flags;
    mCalcNode.unlock();
}

void sead::Task::attachCalcImpl()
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

void sead::Task::attachDrawImpl()
{
    sead::CriticalSection* criticalSection = &getMethodTreeMgr()->mCriticalSection;
    criticalSection->lock();
    sead::TreeNode* parentNode = mParentNode;
    u8 tag = mTag;
    if (parentNode) parentNode = (sead::TreeNode*)parentNode->mObject;
    if (tag == 0) {
        attachMethod(2, &mDrawNode);
    } else if (!parentNode) {
        attachMethod(3, &mDrawNode);
    } else {
        ((sead::MethodTreeNode*)vcall<s32>(parentNode, 0x50, 3))->pushFrontChild(&mDrawNode);
    }
    criticalSection->unlock();
}

void sead::Task::detachCalcImpl()
{
    mCalcNode.detachAll();
}

void sead::Task::detachDrawImpl()
{
    mDrawNode.detachAll();
}

// Types 0 and 1 are calculated, 2 to 4 drawn.
sead::MethodTreeNode* sead::Task::getMethodTreeNode(s32 methodType)
{
    switch (methodType) {
    case 0: case 1:
        return &mCalcNode;
    case 2: case 3: case 4:
        return &mDrawNode;
    default:
        return NULL;
    }
}

void sead::Task::calc()
{

}

void sead::Task::draw()
{

}

void sead::Task::pauseCalc(bool isPaused)
{
    s32 flags;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        flags = 0;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        flags = 1;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, flags);
L16:;
    mCalcNode.mPauseFlag = flags;
    mCalcNode.unlock();
}

void sead::Task::pauseDraw(bool isPaused)
{
    s32 flags;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        flags = 0;
        mDrawNode.lock();
        pauseEventDelegate = mDrawNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        flags = 1;
        mDrawNode.lock();
        pauseEventDelegate = mDrawNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mDrawNode, flags);
L16:;
    mDrawNode.mPauseFlag = flags;
    mDrawNode.unlock();
}

sead::Task::~Task()
{

}
