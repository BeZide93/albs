#include "System/BackgroundThread.hpp"

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Scene/TaskStage.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006D69DC[];

void BackgroundThread::calc(s32 message)
{
    if (mIsQuitRequested) {
        sead::Thread::quit(true);
        return;
    }
    execute();
    if (mIsSleepRequested) {
        mIsAsleep = true;
        mWakeUpEvent.wait();
        mIsSleepRequested = false;
    }
}

void BackgroundThread::wakeUp()
{
    mWakeUpEvent.signal();
    mIsAsleep = false;
}

BackgroundThread::BackgroundThread(const sead::SafeString& name, sead::Heap* heap, s32 priority, s32 stackSize, s32 messageNum, s32 isBlocking)
    : sead::Thread(name, heap, priority, isBlocking ^ 1, 0x7FFFFFFF, stackSize, messageNum)
{
    unk18 = (s32)data_006D69DC;
    mIsStarted = false;
    mIsQuitRequested = false;
    mIsAsleep = false;
    mIsSleepRequested = false;
    unk90 = 0;
    unk94 = 0;
    unk98 = 0;
    unk9C = 0;
    mFrameEvent.unk0 = 0;
    field<s32>(this, 0xA4) = 0;
    mWakeUpEvent.unk0 = 0;
    field<s32>(this, 0xAC) = 0;
    mFrameEvent.initialize(false);
    mWakeUpEvent.initialize(false);
}

BackgroundThread::~BackgroundThread()
{
    bool wasStarted = mIsStarted;
    unk18 = (s32)data_006D69DC;
    if (wasStarted) {
        sBackgroundThreadMgr->remove(this);
        s32 state = mState;
        if (state == 3 || state == 4) {
            sead::Thread::waitDone();
        } else {
            quitAndWaitDoneSingleThread(true);
        }
        mIsStarted = false;
    }
}

bool BackgroundThread::start()
{
    mIsStarted = true;
    return sead::Thread::start();
}
