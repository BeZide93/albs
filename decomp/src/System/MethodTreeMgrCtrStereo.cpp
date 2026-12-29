#include "System/MethodTreeMgrCtrStereo.hpp"

#include "Raw.hpp"
#include "System/MethodTreeMgrCtr.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/MethodType.hpp"
#include "System/PauseEventDelegate.hpp"
#include "Types.hpp"

void sead::MethodTreeMgrCtrStereo::pauseAll(bool isPaused)
{
    s32 pauseFlag;
    sead::PauseEventDelegate* pauseEventDelegate;
    sead::MethodTreeMgrCtr::pauseAll(isPaused);
    if (!isPaused) {
        pauseFlag = 0;
        mRightRootDrawNode.lock();
        pauseEventDelegate = mRightRootDrawNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L19;
    } else {
        pauseFlag = 3;
        mRightRootDrawNode.lock();
        pauseEventDelegate = mRightRootDrawNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L19;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mRightRootDrawNode, pauseFlag);
L19:;
    mRightRootDrawNode.mPauseFlag = pauseFlag;
    mRightRootDrawNode.unlock();
}

sead::MethodTreeMgrCtrStereo::MethodTreeMgrCtrStereo()
    : mRightRootDrawNode(&mCriticalSection), mRightSysDrawNode(&mCriticalSection), mRightAppDrawNode(&mCriticalSection), mRightAppDrawFinalNode(&mCriticalSection)
{
    mRightRootDrawNode.mName.mStringTop = "sead::RightRootDraw";
    mRightSysDrawNode.mName.mStringTop = "sead::RightSysDraw";
    mRightAppDrawNode.mName.mStringTop = "sead::RightAppDraw";
    mRightAppDrawFinalNode.mName.mStringTop = "sead::RightAppDrawFinal";
    mRightRootDrawNode.pushBackChild(&mRightAppDrawNode);
    mRightRootDrawNode.pushBackChild(&mRightAppDrawFinalNode);
    mRightRootDrawNode.pushBackChild(&mRightSysDrawNode);
    mRightSysDrawNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mRightSysDrawNode.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mRightSysDrawNode, 0);
    mRightSysDrawNode.mPauseFlag = 0;
    mRightSysDrawNode.unlock();
    mRightAppDrawNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate2 = mRightAppDrawNode.mPauseEventDelegate;
    if (pauseEventDelegate2) vcall<void>(pauseEventDelegate2, 0x0, (s32)&mRightAppDrawNode, 0);
    mRightAppDrawNode.mPauseFlag = 0;
    mRightAppDrawNode.unlock();
    mRightAppDrawFinalNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate3 = mRightAppDrawFinalNode.mPauseEventDelegate;
    if (pauseEventDelegate3) vcall<void>(pauseEventDelegate3, 0x0, (s32)&mRightAppDrawFinalNode, 0);
    mRightAppDrawFinalNode.mPauseFlag = 0;
    mRightAppDrawFinalNode.unlock();
    mRightRootDrawNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate4 = mRightRootDrawNode.mPauseEventDelegate;
    if (pauseEventDelegate4) vcall<void>(pauseEventDelegate4, 0x0, (s32)&mRightRootDrawNode, 3);
    mRightRootDrawNode.mPauseFlag = 3;
    mRightRootDrawNode.unlock();
}

void sead::MethodTreeMgrCtrStereo::attachMethod(MethodType methodType, sead::MethodTreeNode* node)
{
    switch (methodType - 0xB) {
    case 0:
        sead::MethodTreeMgrCtr::attachMethod(cMethodType_TopSysDraw, node);
        return;
    case 1:
        sead::MethodTreeMgrCtr::attachMethod(cMethodType_TopAppDraw, node);
        return;
    case 2:
        sead::MethodTreeMgrCtr::attachMethod(cMethodType_TopAppDrawFinal, node);
        return;
    case 3:
        mRightSysDrawNode.pushBackChild(node);
        return;
    case 4:
        mRightAppDrawNode.pushBackChild(node);
        return;
    case 5:
        mRightAppDrawFinalNode.pushBackChild(node);
        return;
    default:
        sead::MethodTreeMgrCtr::attachMethod(methodType, node);
        return;
    }
}
