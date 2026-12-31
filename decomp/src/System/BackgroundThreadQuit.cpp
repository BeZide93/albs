#include "Raw.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Scene/TaskStage.hpp"
#include "System/BackgroundThread.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void BackgroundThread::requestQuit()
{
    if (!mIsQuitRequested) {
        mIsQuitRequested = true;
        sBackgroundThreadMgr->remove(this);
        s32 ticksPerSecond = (s32&)sTicksPerSecond;
        s32 ticksLow = (s32)((s64)((u64)(u32)0x64 * (u32)ticksPerSecond));
        s32 ticksHigh = data_0071545C * 0x64 + (ticksPerSecond * 0 + (s32)(((s64)((u64)(u32)0x64 * (u32)ticksPerSecond)) >> 32));
        for (;;) {
            s32 state = mState;
            if (state == 3 || state == 4) break;
            mWakeUpEvent.signal();
            mFrameEvent.signal();
            sead::Thread::sleep((s32)(join(ticksLow, ticksHigh) / join(0x3E8, 0)), (s32)((join(ticksLow, ticksHigh) / join(0x3E8, 0)) >> 32));
        }
    }
}
