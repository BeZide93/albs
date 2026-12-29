#include "Resource/BackgroundLoadRequest.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Library/Applet.hpp"
#include "Raw.hpp"
#include "Resource/BackgroundLoadCallback.hpp"
#include "Resource/BackgroundLoadState.hpp"
#include "Resource/BackgroundLoadThread.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/TaskStage.hpp"
#include "System/BackgroundThread.hpp"
#include "System/Container.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006E9004[];

void BackgroundThreadMgr::sleep(s32 milliseconds, bool isFrameSignaled)
{
    if (isFrameSignaled) {
        BackgroundThreadMgr* sBackgroundThreadMgr2 = sBackgroundThreadMgr;
        sBackgroundThreadMgr2->mCriticalSection.lock();
        for (;;) {
            sead::ListNode* waitingNode = sBackgroundThreadMgr2->mWaitingThreads.popFront();
            if (!waitingNode) break;
            s32 waitingOffset = sBackgroundThreadMgr2->mWaitingOffset;
            if ((u32)(s32)waitingNode == (u32)waitingOffset) break;
            ((nn::os::LightEvent*)((u8*)waitingNode + -waitingOffset + 0xA0))->signal();
        }
        sBackgroundThreadMgr2->mCriticalSection.unlock();
    }
    s32 ticksPerSecond = (s32&)sTicksPerSecond;
    s32 v7 = (s32)((s64)((u64)(u32)milliseconds * (u32)ticksPerSecond));
    s32 v8 = milliseconds * data_0071545C + ((milliseconds >> 0x1F) * ticksPerSecond + (s32)(((s64)((u64)(u32)milliseconds * (u32)ticksPerSecond)) >> 32));
    s32 v9 = (s32)(join(v7, v8) / join(0x3E8, 0));
    s32 v10 = (s32)((join(v7, v8) / join(0x3E8, 0)) >> 32);
    sead::Thread::sleep((s32)(join(v9, v10) / join(0x3E8, 0)), (s32)((join(v9, v10) / join(0x3E8, 0)) >> 32));
}

void BackgroundThreadMgr::waitForFrame(BackgroundThread* thread)
{
    mCriticalSection.lock();
    thread->mFrameEvent.clearSignal();
    mWaitingThreads.mStartEnd.insertFront((sead::ListNode*)((u8*)thread + mWaitingOffset));
    mWaitingThreads.mCount++;
    mCriticalSection.unlock();
    if (thread->mFrameEvent.tryWait()) return;
    thread->mFrameEvent.wait();
}

void BackgroundLoadThread::waitForFrame()
{
    if (!mIsStarted || mIsQuitRequested) return;
    sBackgroundThreadMgr->waitForFrame(this);
}

void BackgroundLoadThread::execute()
{
    if (mLoadState == cBackgroundLoadState_Requested) {
        s32 core = mCore;
        mLoadState = cBackgroundLoadState_Loading;
        if (core == 1) nn::applet::setApplicationCpuTimeLimit(0x1E);
        BackgroundLoadCallback* callback = mCallback;
        callback->invoke(&mLoadArg);
        if (mCore == 1) nn::applet::setApplicationCpuTimeLimit(0x14);
        mLoadState = cBackgroundLoadState_Idle;
        sSleepMgr->removeBusyThread(this);
        mIsSleepRequested = true;
    }
    waitForFrame();
}

void BackgroundLoadThread::waitUntilIdle()
{
    while (mLoadState != cBackgroundLoadState_Idle) {
        BackgroundThreadMgr::sleep(0xFA0, false);
    }
}

void BackgroundLoadThread::request(BackgroundLoadRequest* request)
{
    mLoadArg.mPath.mStringTop = request->mLoadArg.mPath.mStringTop;
    mLoadArg.mInstanceHeap = request->mLoadArg.mInstanceHeap;
    mLoadArg.mLoadDataHeap = request->mLoadArg.mLoadDataHeap;
    mLoadArg.mInstanceAlignment = request->mLoadArg.mInstanceAlignment;
    mLoadArg.mLoadDataAlignment = request->mLoadArg.mLoadDataAlignment;
    mLoadArg.mLoadDataBuffer = request->mLoadArg.mLoadDataBuffer;
    mLoadArg.mLoadDataBufferSize = request->mLoadArg.mLoadDataBufferSize;
    mLoadArg.mFactory = request->mLoadArg.mFactory;
    mLoadArg.mDevice = request->mLoadArg.mDevice;
    mLoadArg.mDivSize = request->mLoadArg.mDivSize;
    mLoadArg.mFolder.mStringTop = request->mLoadArg.mFolder.mStringTop;
    mLoadArg.mLevel = (u8)request->mLoadArg.mLevel;
    mLoadArg.mArchive = (u8)request->mLoadArg.mArchive;
    mLoadArg.unk36 = request->mLoadArg.unk36;
    mLoadArg.mCopiesData = request->mLoadArg.mCopiesData;
    mLoadArg.mIsUnlisted = request->mLoadArg.mIsUnlisted;
    mCallback = request->mCallback;
    wakeUp();
    mLoadState = cBackgroundLoadState_Requested;
    sSleepMgr->addBusyThread(this);
}

BackgroundLoadThread::BackgroundLoadThread(sead::Heap* heap)
    : BackgroundThread("BackgroundLoad", heap, 0xF, 0x2800, 2, 0)
{
    unk18 = (s32)data_006E9004;
    field<s32>(this, 0xCC) = (s32)data_006F5988;
    mLoadArg.mPath.mStringTop = (const char*)data_006C57E0;
    mLoadArg.mInstanceHeap = NULL;
    mLoadArg.mLoadDataHeap = NULL;
    mLoadArg.mInstanceAlignment = 32;
    mLoadArg.mLoadDataAlignment = 0;
    mLoadArg.mLoadDataBuffer = NULL;
    mLoadArg.mLoadDataBufferSize = 0;
    mLoadArg.mFactory = NULL;
    mLoadArg.mDevice = NULL;
    new (&mLoadArg.mFolder) sead::SafeString("World");
    mLoadArg.mDivSize = 0;
    mLoadArg.mLevel = 7;
    mLoadArg.mArchive = 4;
    mLoadArg.unk36 = 0;
    mLoadArg.mCopiesData = false;
    mLoadArg.mIsUnlisted = false;
    mCallback = NULL;
    mLoadState = cBackgroundLoadState_Idle;
    setCore(1);
}

BackgroundLoadThread::BackgroundLoadThread(sead::Heap* heap, s32 priority, s32 core)
    : BackgroundThread("BackgrounLoad", heap, priority, 0x2800, 2, 0)
{
    unk18 = (s32)data_006E9004;
    field<s32>(this, 0xCC) = (s32)data_006F5988;
    mLoadArg.mPath.mStringTop = (const char*)data_006C57E0;
    mLoadArg.mInstanceHeap = NULL;
    mLoadArg.mLoadDataHeap = NULL;
    mLoadArg.mInstanceAlignment = 32;
    mLoadArg.mLoadDataAlignment = 0;
    mLoadArg.mLoadDataBuffer = NULL;
    mLoadArg.mLoadDataBufferSize = 0;
    mLoadArg.mFactory = NULL;
    mLoadArg.mDevice = NULL;
    new (&mLoadArg.mFolder) sead::SafeString("World");
    mLoadArg.mDivSize = 0;
    mLoadArg.mLevel = 7;
    mLoadArg.mArchive = 4;
    mLoadArg.unk36 = 0;
    mLoadArg.mCopiesData = false;
    mLoadArg.mIsUnlisted = false;
    mCallback = NULL;
    mLoadState = cBackgroundLoadState_Idle;
    setCore(core ^ 1);
}

BackgroundLoadThread::~BackgroundLoadThread()
{
    unk18 = (s32)data_006E9004;
}
