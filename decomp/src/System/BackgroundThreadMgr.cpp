#include "Scene/TaskStage.hpp"
#include "System/BackgroundThread.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void BackgroundThreadMgr::remove(BackgroundThread* thread)
{
    mCriticalSection.lock();
    if (mWaitingThreads.indexOf((sead::ListNode*)((u8*)thread + mWaitingOffset)) >= 0) {
        ((sead::ListNode*)((u8*)thread + mWaitingOffset))->erase();
        mWaitingThreads.mCount--;
    }
    mCriticalSection.unlock();
}
