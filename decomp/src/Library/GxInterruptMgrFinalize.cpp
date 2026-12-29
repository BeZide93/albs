#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

// Ends the thread that waits for the graphics chip's interrupts, and gives its memory back.
void nn::gxlow::InterruptMgr::finalize()
{
    s32 v2;
    s32 v12;
    s32 v21;
    s32 v6;
    mIsEnding = true;
    s32 v = ::svc<0x18, 0x1>(v2, mEvent);
    if ((s32)((u32)v >> 0x1F) != 0) nn::err::handleFailure(v);
    s32 v5 = ::svc<0x24, 0xd>(v6, mThread.mHandle, -1, -1);
    if ((s32)((u32)v5 >> 0x1F) != 0) nn::err::handleFailure(v5);
    mThread.mIsJoined = true;
    mThread.join();
    s32 handle = mThread.mHandle;
    if (handle != 0) {
        s32 v11 = ::svc<0x23, 0x1>(v12, handle);
        mThread.mHandle = 0;
    }
    ((nn::os::CriticalSection*)this)->enter();
    nn::gxlow::cmdUnregisterInterruptRelayQueue(nn::gxlow::getSession());
    mCommandQueue.finalize();
    mQueue.mEvent = 0;
    mQueue.mAddress = 0;
    mFrameBufferInfos[0] = 0;
    mFrameBufferInfos[1] = 0;
    mSharedMemory.close();
    s32 event = mEvent;
    if (event != 0) {
        s32 v20 = ::svc<0x23, 0x1>(v21, event);
        mEvent = 0;
    }
    mHandlers[0] = NULL;
    mHandlers[1] = NULL;
    mHandlers[2] = NULL;
    mHandlers[3] = NULL;
    mHandlers[4] = NULL;
    mHandlers[5] = NULL;
    mHandlers[6] = NULL;
    ((nn::os::CriticalSection*)this)->leave();
    mLock.mLockCount = -1;
}
