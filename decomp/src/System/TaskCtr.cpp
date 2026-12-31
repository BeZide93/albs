#include "System/TaskCtr.hpp"

#include "Library/TreeNodeDetachAll.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeMgrCtr.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/PauseEventDelegate.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern f32 data_006A8AB0;
extern f32 data_006A8AB4;
extern f32 data_006A8AB8;
extern f32 data_006A8ABC;
extern f32 data_006A8AC0;
extern f32 data_006A8AC4;
extern u8 data_006F7820[];

void sead::TaskCtr::pauseCalcRec(bool isPaused)
{
    s32 pauseFlag;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        pauseFlag = 0;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        pauseFlag = 3;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, pauseFlag);
L16:;
    mCalcNode.mPauseFlag = pauseFlag;
    mCalcNode.unlock();
}

void sead::TaskCtr::attachCalcImpl()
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

void sead::TaskCtr::attachDrawImpl()
{
    sead::TaskBase* r5;
    sead::CriticalSection* criticalSection = &getMethodTreeMgr()->mCriticalSection;
    criticalSection->lock();
    sead::TreeNode* parentNode = mParentNode;
    if (parentNode) r5 = parentNode->mObject;
    u8 tag = mTag;
    if (!parentNode) r5 = NULL;
    if (tag == 0) {
        attachMethod(5, &mTopDrawNode);
        attachMethod(8, &mBottomDrawNode);
    } else if (!r5) {
        attachMethod(6, &mTopDrawNode);
        attachMethod(9, &mBottomDrawNode);
    } else {
        r5->getMethodTreeNode(6)->pushFrontChild(&mTopDrawNode);
        r5->getMethodTreeNode(9)->pushFrontChild(&mBottomDrawNode);
    }
    criticalSection->unlock();
}

void sead::TaskCtr::detachCalcImpl()
{
    mCalcNode.detachAll();
}

void sead::TaskCtr::detachDrawImpl()
{
    mTopDrawNode.detachAll();
    mBottomDrawNode.detachAll();
}

sead::MethodTreeNode* sead::TaskCtr::getMethodTreeNode(s32 methodType)
{
    sead::MethodTreeMgr* methodTreeMgr;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr;
    sead::MethodTreeMgr* methodTreeMgr2;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr2;
    switch (methodType) {
    case 0: case 1:
        return &mCalcNode;
    case 2:
        methodTreeMgr = getMethodTreeMgr();
        methodTreeMgrCtr = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr);
        if (methodTreeMgrCtr->mSysDrawScreen != 0) return &mBottomDrawNode;
        break;
    case 3: case 4:
        methodTreeMgr2 = getMethodTreeMgr();
        methodTreeMgrCtr2 = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr2);
        if (methodTreeMgrCtr2->mAppDrawScreen != 0) return &mBottomDrawNode;
        break;
    case 5: case 6: case 7:
        return &mTopDrawNode;
    case 8: case 9: case 10:
        return &mBottomDrawNode;
    default:
        return NULL;
    }
    return &mTopDrawNode;
}

void sead::TaskCtr::calc()
{

}

void sead::TaskCtr::drawBottom()
{

}

void sead::TaskCtr::drawTop()
{

}

void sead::TaskCtr::pauseCalc(bool isPaused)
{
    s32 pauseFlag;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        pauseFlag = 0;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        pauseFlag = 1;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, pauseFlag);
L16:;
    mCalcNode.mPauseFlag = pauseFlag;
    mCalcNode.unlock();
}

void sead::TaskCtr::pauseDraw(bool isPaused)
{
    sead::MethodTreeNode* bottomNode;
    s32 pauseFlag;
    sead::PauseEventDelegate* pauseEventDelegate2;
    if (!isPaused) {
        mTopDrawNode.lock();
        sead::PauseEventDelegate* pauseEventDelegate = mTopDrawNode.mPauseEventDelegate;
        if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mTopDrawNode, 0);
        mTopDrawNode.mPauseFlag = 0;
        mTopDrawNode.unlock();
        bottomNode = &mBottomDrawNode;
        pauseFlag = 0;
        bottomNode->lock();
        pauseEventDelegate2 = bottomNode->mPauseEventDelegate;
        if (!pauseEventDelegate2) goto L35;
    } else {
        mTopDrawNode.lock();
        sead::PauseEventDelegate* pauseEventDelegate3 = mTopDrawNode.mPauseEventDelegate;
        if (pauseEventDelegate3) vcall<void>(pauseEventDelegate3, 0x0, (s32)&mTopDrawNode, 1);
        mTopDrawNode.mPauseFlag = 1;
        mTopDrawNode.unlock();
        bottomNode = &mBottomDrawNode;
        pauseFlag = 1;
        bottomNode->lock();
        pauseEventDelegate2 = bottomNode->mPauseEventDelegate;
        if (!pauseEventDelegate2) goto L35;
    }
    vcall<void>(pauseEventDelegate2, 0x0, (s32)bottomNode, pauseFlag);
L35:;
    bottomNode->mPauseFlag = pauseFlag;
    bottomNode->unlock();
}

sead::TaskCtr::TaskCtr(sead::TaskConstructArg* arg, const char* name)
    : sead::TaskBase(arg, name), mCalcNode(NULL), mTopDrawNode(NULL), mBottomDrawNode(NULL)
{
    mCalcNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mCalcNode.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, 3);
    mCalcNode.mPauseFlag = 3;
    mCalcNode.unlock();
    mTopDrawNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate2 = mTopDrawNode.mPauseEventDelegate;
    if (pauseEventDelegate2) vcall<void>(pauseEventDelegate2, 0x0, (s32)&mTopDrawNode, 3);
    mTopDrawNode.mPauseFlag = 3;
    mTopDrawNode.unlock();
    mBottomDrawNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate3 = mBottomDrawNode.mPauseEventDelegate;
    if (pauseEventDelegate3) vcall<void>(pauseEventDelegate3, 0x0, (s32)&mBottomDrawNode, 3);
    mBottomDrawNode.mPauseFlag = 3;
    mBottomDrawNode.unlock();
    f32 x29 = data_006A8AB0;
    f32 x30 = data_006A8AB4;
    mCalcNode.lock();
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = this;
        (f32&)mCalcNode.mDelegateFunction[0] = x29;
        (f32&)mCalcNode.mDelegateFunction[1] = x30;
        field<s32>(this, 0x98) = (s32)data_006F7820;
    }
    mCalcNode.unlock();
    if (name) mCalcNode.mName.mStringTop = name;
    f32 x31 = data_006A8AB8;
    f32 x32 = data_006A8ABC;
    mTopDrawNode.lock();
    if (&mTopDrawNode.mDelegate) {
        mTopDrawNode.mDelegate.mObject = this;
        (f32&)mTopDrawNode.mDelegateFunction[0] = x31;
        (f32&)mTopDrawNode.mDelegateFunction[1] = x32;
        field<s32>(this, 0xE8) = (s32)data_006F7820;
    }
    mTopDrawNode.unlock();
    if (name) mTopDrawNode.mName.mStringTop = name;
    f32 x33 = data_006A8AC0;
    f32 x34 = data_006A8AC4;
    mBottomDrawNode.lock();
    if (&mBottomDrawNode.mDelegate) {
        mBottomDrawNode.mDelegate.mObject = this;
        (f32&)mBottomDrawNode.mDelegateFunction[0] = x33;
        (f32&)mBottomDrawNode.mDelegateFunction[1] = x34;
        field<s32>(this, 0x138) = (s32)data_006F7820;
    }
    mBottomDrawNode.unlock();
    if (name) mBottomDrawNode.mName.mStringTop = name;
}
