#include "System/MethodTreeMgrCtr.hpp"

#include "Raw.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/MethodType.hpp"
#include "System/PauseEventDelegate.hpp"
#include "Types.hpp"

void sead::MethodTreeMgrCtr::attachMethod(MethodType methodType, sead::MethodTreeNode* node)
{
    u8 sysDrawScreen;
    u8 appDrawScreen;
    u8 appDrawScreen2;
    switch (methodType) {
    case cMethodType_SysCalc:
        mSysCalc.pushBackChild(node);
        return;
    case cMethodType_AppCalc:
        mAppCalc.pushBackChild(node);
        return;
    case cMethodType_SysDraw:
        sysDrawScreen = mSysDrawScreen;
        if (sysDrawScreen == 0) {
            mTopSysDraw.pushFrontChild(node);
            return;
        }
        if (sysDrawScreen == 1) {
            mBtmSysDraw.pushFrontChild(node);
            return;
        }
        break;
    case cMethodType_AppDraw:
        appDrawScreen = mAppDrawScreen;
        if (appDrawScreen == 0) {
            mTopAppDraw.pushFrontChild(node);
            return;
        }
        if (appDrawScreen == 1) {
            mBtmAppDraw.pushFrontChild(node);
            return;
        }
        break;
    case cMethodType_AppDrawFinal:
        appDrawScreen2 = mAppDrawScreen;
        if (appDrawScreen2 == 0) {
            mTopAppDrawFinal.pushFrontChild(node);
            return;
        }
        if (appDrawScreen2 == 1) {
            mBtmAppDrawFinal.pushFrontChild(node);
            return;
        }
        break;
    case cMethodType_TopSysDraw:
        mTopSysDraw.pushBackChild(node);
        return;
    case cMethodType_TopAppDraw:
        mTopAppDraw.pushBackChild(node);
        return;
    case cMethodType_TopAppDrawFinal:
        mTopAppDrawFinal.pushBackChild(node);
        return;
    case cMethodType_BtmSysDraw:
        mBtmSysDraw.pushBackChild(node);
        return;
    case cMethodType_BtmAppDraw:
        mBtmAppDraw.pushBackChild(node);
        return;
    case cMethodType_BtmAppDrawFinal:
        mBtmAppDrawFinal.pushBackChild(node);
        return;
    default:
        break;
    }
}

void sead::MethodTreeMgrCtr::drawBottom()
{
    mBtmRootDraw.call();
}

void sead::MethodTreeMgrCtr::callDrawTop(sead::MethodTreeMgrCtr* mgr)
{
    mgr->drawTop();
}

void sead::MethodTreeMgrCtr::pauseAll(bool isPaused)
{
    sead::MethodTreeNode* methodTreeNode;
    s32 v13;
    sead::PauseEventDelegate* pauseEventDelegate3;
    if (!isPaused) {
        mRootCalc.lock();
        sead::PauseEventDelegate* pauseEventDelegate = mRootCalc.mPauseEventDelegate;
        if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mRootCalc, 0);
        mRootCalc.mPauseFlag = 0;
        mRootCalc.unlock();
        mTopRootDraw.lock();
        sead::PauseEventDelegate* pauseEventDelegate2 = mTopRootDraw.mPauseEventDelegate;
        if (pauseEventDelegate2) vcall<void>(pauseEventDelegate2, 0x0, (s32)&mTopRootDraw, 0);
        mTopRootDraw.mPauseFlag = 0;
        mTopRootDraw.unlock();
        methodTreeNode = &mBtmRootDraw;
        v13 = 0;
        methodTreeNode->lock();
        pauseEventDelegate3 = methodTreeNode->mPauseEventDelegate;
        if (!pauseEventDelegate3) goto L53;
    } else {
        mRootCalc.lock();
        sead::PauseEventDelegate* pauseEventDelegate4 = mRootCalc.mPauseEventDelegate;
        if (pauseEventDelegate4) vcall<void>(pauseEventDelegate4, 0x0, (s32)&mRootCalc, 3);
        mRootCalc.mPauseFlag = 3;
        mRootCalc.unlock();
        mTopRootDraw.lock();
        sead::PauseEventDelegate* pauseEventDelegate5 = mTopRootDraw.mPauseEventDelegate;
        if (pauseEventDelegate5) vcall<void>(pauseEventDelegate5, 0x0, (s32)&mTopRootDraw, 3);
        mTopRootDraw.mPauseFlag = 3;
        mTopRootDraw.unlock();
        methodTreeNode = &mBtmRootDraw;
        v13 = 3;
        methodTreeNode->lock();
        pauseEventDelegate3 = methodTreeNode->mPauseEventDelegate;
        if (!pauseEventDelegate3) goto L53;
    }
    vcall<void>(pauseEventDelegate3, 0x0, (s32)methodTreeNode, v13);
L53:;
    methodTreeNode->mPauseFlag = v13;
    methodTreeNode->unlock();
}

sead::MethodTreeMgrCtr::MethodTreeMgrCtr()
    : mRootCalc(&mCriticalSection), mSysCalc(&mCriticalSection), mAppCalc(&mCriticalSection), mTopRootDraw(&mCriticalSection), mTopSysDraw(&mCriticalSection), mTopAppDraw(&mCriticalSection), mTopAppDrawFinal(&mCriticalSection), mBtmRootDraw(&mCriticalSection), mBtmSysDraw(&mCriticalSection), mBtmAppDraw(&mCriticalSection), mBtmAppDrawFinal(&mCriticalSection)
{
    mSysDrawScreen = 1;
    mAppDrawScreen = 0;
    mRootCalc.mName.mStringTop = "sead::RootCalc";
    mSysCalc.mName.mStringTop = "sead::SysCalc";
    mAppCalc.mName.mStringTop = "sead::AppCalc";
    mTopRootDraw.mName.mStringTop = "sead::TopRootDraw";
    mTopSysDraw.mName.mStringTop = "sead::TopSysDraw";
    mTopAppDraw.mName.mStringTop = "sead::TopAppDraw";
    mTopAppDrawFinal.mName.mStringTop = "sead::TopAppDrawFinal";
    mBtmRootDraw.mName.mStringTop = "sead::BtmRootDraw";
    mBtmSysDraw.mName.mStringTop = "sead::BtmSysDraw";
    mBtmAppDraw.mName.mStringTop = "sead::BtmAppDraw";
    mBtmAppDrawFinal.mName.mStringTop = "sead::BtmAppDrawFinal";
    mRootCalc.pushBackChild(&mSysCalc);
    mRootCalc.pushBackChild(&mAppCalc);
    mTopRootDraw.pushBackChild(&mTopAppDraw);
    mTopRootDraw.pushBackChild(&mTopAppDrawFinal);
    mTopRootDraw.pushBackChild(&mTopSysDraw);
    mBtmRootDraw.pushBackChild(&mBtmAppDraw);
    mBtmRootDraw.pushBackChild(&mBtmAppDrawFinal);
    mBtmRootDraw.pushBackChild(&mBtmSysDraw);
    mSysCalc.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mSysCalc.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mSysCalc, 0);
    mSysCalc.mPauseFlag = 0;
    mSysCalc.unlock();
    mAppCalc.lock();
    sead::PauseEventDelegate* pauseEventDelegate2 = mAppCalc.mPauseEventDelegate;
    if (pauseEventDelegate2) vcall<void>(pauseEventDelegate2, 0x0, (s32)&mAppCalc, 0);
    mAppCalc.mPauseFlag = 0;
    mAppCalc.unlock();
    mTopSysDraw.lock();
    sead::PauseEventDelegate* pauseEventDelegate3 = mTopSysDraw.mPauseEventDelegate;
    if (pauseEventDelegate3) vcall<void>(pauseEventDelegate3, 0x0, (s32)&mTopSysDraw, 0);
    mTopSysDraw.mPauseFlag = 0;
    mTopSysDraw.unlock();
    mTopAppDraw.lock();
    sead::PauseEventDelegate* pauseEventDelegate4 = mTopAppDraw.mPauseEventDelegate;
    if (pauseEventDelegate4) vcall<void>(pauseEventDelegate4, 0x0, (s32)&mTopAppDraw, 0);
    mTopAppDraw.mPauseFlag = 0;
    mTopAppDraw.unlock();
    mTopAppDrawFinal.lock();
    sead::PauseEventDelegate* pauseEventDelegate5 = mTopAppDrawFinal.mPauseEventDelegate;
    if (pauseEventDelegate5) vcall<void>(pauseEventDelegate5, 0x0, (s32)&mTopAppDrawFinal, 0);
    mTopAppDrawFinal.mPauseFlag = 0;
    mTopAppDrawFinal.unlock();
    mBtmSysDraw.lock();
    sead::PauseEventDelegate* pauseEventDelegate6 = mBtmSysDraw.mPauseEventDelegate;
    if (pauseEventDelegate6) vcall<void>(pauseEventDelegate6, 0x0, (s32)&mBtmSysDraw, 0);
    mBtmSysDraw.mPauseFlag = 0;
    mBtmSysDraw.unlock();
    mBtmAppDraw.lock();
    sead::PauseEventDelegate* pauseEventDelegate7 = mBtmAppDraw.mPauseEventDelegate;
    if (pauseEventDelegate7) vcall<void>(pauseEventDelegate7, 0x0, (s32)&mBtmAppDraw, 0);
    mBtmAppDraw.mPauseFlag = 0;
    mBtmAppDraw.unlock();
    mBtmAppDrawFinal.lock();
    sead::PauseEventDelegate* pauseEventDelegate8 = mBtmAppDrawFinal.mPauseEventDelegate;
    if (pauseEventDelegate8) vcall<void>(pauseEventDelegate8, 0x0, (s32)&mBtmAppDrawFinal, 0);
    mBtmAppDrawFinal.mPauseFlag = 0;
    mBtmAppDrawFinal.unlock();
    mRootCalc.lock();
    sead::PauseEventDelegate* pauseEventDelegate9 = mRootCalc.mPauseEventDelegate;
    if (pauseEventDelegate9) vcall<void>(pauseEventDelegate9, 0x0, (s32)&mRootCalc, 3);
    mRootCalc.mPauseFlag = 3;
    mRootCalc.unlock();
    mTopRootDraw.lock();
    sead::PauseEventDelegate* pauseEventDelegate10 = mTopRootDraw.mPauseEventDelegate;
    if (pauseEventDelegate10) vcall<void>(pauseEventDelegate10, 0x0, (s32)&mTopRootDraw, 3);
    mTopRootDraw.mPauseFlag = 3;
    mTopRootDraw.unlock();
    mBtmRootDraw.lock();
    sead::PauseEventDelegate* pauseEventDelegate11 = mBtmRootDraw.mPauseEventDelegate;
    if (pauseEventDelegate11) vcall<void>(pauseEventDelegate11, 0x0, (s32)&mBtmRootDraw, 3);
    mBtmRootDraw.mPauseFlag = 3;
    mBtmRootDraw.unlock();
}
