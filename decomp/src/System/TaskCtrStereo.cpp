#include "System/TaskCtrStereo.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/PauseEventDelegate.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskCtr.hpp"
#include "Types.hpp"

extern f32 data_006A8B2C;
extern f32 data_006A8B30;
extern u8 data_006A8B34[];
extern u8 data_006A8B3C[];
extern u8 data_006F7850[];

sead::MethodTreeNode* sead::TaskCtrStereo::getMethodTreeNode(s32 methodType)
{
    switch (methodType - 0xB) {
    case 0: case 1: case 2:
        return sead::TaskCtr::getMethodTreeNode(6);
    case 3: case 4: case 5:
        return &mRightDrawNode;
    default:
        return sead::TaskCtr::getMethodTreeNode(methodType);
    }
}

void sead::TaskCtrStereo::attachDrawImpl()
{
    sead::TaskCtr::attachDrawImpl();
    sead::CriticalSection* criticalSection = &getMethodTreeMgr()->mCriticalSection;
    criticalSection->lock();
    sead::TreeNode* parentNode = mParentNode;
    u8 tag = mTag;
    if (parentNode) parentNode = (sead::TreeNode*)parentNode->mObject;
    if (tag == 0) {
        attachMethod(0xE, &mRightDrawNode);
    } else if (!parentNode) {
        attachMethod(0xF, &mRightDrawNode);
    } else {
        ((sead::MethodTreeNode*)vcall<s32>(parentNode, 0x50, 0xF))->pushFrontChild(&mRightDrawNode);
    }
    criticalSection->unlock();
}

void sead::TaskCtrStereo::detachDrawImpl()
{
    sead::TaskCtr::detachDrawImpl();
    mRightDrawNode.detachAll();
}

void sead::TaskCtrStereo::drawTop()
{
    drawTopLeft();
}

void sead::TaskCtrStereo::drawTopLeft()
{

}

void sead::TaskCtrStereo::drawTopRight(s32 a1, s32 a2, s32 a3)
{

}

void sead::TaskCtrStereo::pauseDraw(bool isPaused)
{
    s32 pauseFlag;
    sead::PauseEventDelegate* pauseEventDelegate;
    sead::TaskCtr::pauseDraw(isPaused);
    if (!isPaused) {
        pauseFlag = 0;
        mRightDrawNode.lock();
        pauseEventDelegate = mRightDrawNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L19;
    } else {
        pauseFlag = 1;
        mRightDrawNode.lock();
        pauseEventDelegate = mRightDrawNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L19;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mRightDrawNode, pauseFlag);
L19:;
    mRightDrawNode.mPauseFlag = pauseFlag;
    mRightDrawNode.unlock();
}

sead::TaskCtrStereo::TaskCtrStereo(sead::TaskConstructArg* arg, const char* name)
    : sead::TaskCtr(arg, name)
{
    ((sead::TreeNode*)((u8*)this + 0x16C))->clearLinks();
    mRightDrawNode.mName.mStringTop = (const char*)data_006A8B3C;
    field<s32>(this, 0x180) = (s32)data_006F5988;
    mRightDrawNode.mNodeObject = &mRightDrawNode;
    mRightDrawNode.mPauseFlag = 0;
    mRightDrawNode.mCriticalSection = NULL;
    mRightDrawNode.mPauseEventDelegate = NULL;
    mRightDrawNode.unk4C = 0;
    if (&mRightDrawNode.mDelegate) {
        mRightDrawNode.mDelegate.mObject = NULL;
        copy<2>((void*)mRightDrawNode.mDelegateFunction, (void*)data_006A8B34);
        field<s32>(this, 0x188) = (s32)data_006F7830;
    }
    mRightDrawNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mRightDrawNode.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mRightDrawNode, 3);
    mRightDrawNode.mPauseFlag = 3;
    mRightDrawNode.unlock();
    f32 x13 = data_006A8B2C;
    f32 x14 = data_006A8B30;
    mRightDrawNode.lock();
    if (&mRightDrawNode.mDelegate) {
        mRightDrawNode.mDelegate.mObject = this;
        (f32&)mRightDrawNode.mDelegateFunction[0] = x13;
        (f32&)mRightDrawNode.mDelegateFunction[1] = x14;
        field<s32>(this, 0x188) = (s32)data_006F7850;
    }
    mRightDrawNode.unlock();
    if (name) mRightDrawNode.mName.mStringTop = name;
}

sead::TaskCtrStereo::~TaskCtrStereo()
{

}
