#include "Library/GxLowInitialize.hpp"

#include "Library/Gfx/Command.hpp"
#include "Library/GxLow.hpp"
#include "Library/GxLowEnableInterrupts.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

extern s32 sAcquireRightProcess;
extern nn::gxlow::InterruptMgr sInterruptMgrInstance;
extern s32 data_00705CA8;
extern bool sIsServiceManagerInitialized;
extern const char* sGspServiceName;

void nn::gxlow::CTR::initialize()
{
    sGspLock.enter();
    if (sIsGspInitialized) {
        sGspLock.leave();
        return;
    }
    sIsGspInitialized = true;
    if (!sIsServiceManagerInitialized) {
        nn::srv::initialize();
        sIsServiceManagerInitialized = true;
    }
    const char* sGspServiceName2 = sGspServiceName;
    nn::srv::getServiceHandle(&sGspSession, sGspServiceName2, getStringLength(sGspServiceName2), 0);
    sGxSession = sGspSession;
    nn::gxlow::cmdAcquireRight(&sGxSession, sAcquireRightProcess, (s8)sAcquireRightFlag);
    sInterruptMgrInstance.mLock.mLock = 0;
    sInterruptMgrInstance.mLock.mLockCount = -1;
    sInterruptMgrInstance.mLock.mOwner = 0;
    sInterruptMgrInstance.mEvent = 0;
    sInterruptMgrInstance.mQueue.mEvent = 0;
    sInterruptMgrInstance.mQueue.mAddress = 0;
    sInterruptMgrInstance.mSharedMemory.mPrev = NULL;
    sInterruptMgrInstance.mSharedMemory.mNext = NULL;
    sInterruptMgrInstance.mSharedMemory.mAddress = 0;
    sInterruptMgrInstance.mSharedMemory.mSize = 0;
    sInterruptMgrInstance.mSharedMemory.mIsReadOnly = false;
    sInterruptMgrInstance.mSharedMemory.mHandle = 0;
    sInterruptMgrInstance.mSharedMemory.mIsMapped = false;
    sInterruptMgrInstance.mCommandQueue.mAddress = 0;
    sInterruptMgrInstance.mFrameBufferInfos[0] = 0;
    sInterruptMgrInstance.mInterruptEvent.unk0 = 0;
    data_00705CA8 = 0;
    sInterruptMgrInstance.mThread.mHandle = 0;
    sInterruptMgrInstance.mThread.mIsJoined = true;
    sInterruptMgr = &sInterruptMgrInstance;
    sInterruptMgrInstance.initialize();
    sGspLock.leave();
}

void nn::gxlow::CTR::requestDma(s32 in, s32 out, s32 size, bool a3, bool isCacheFlushed)
{
    nn::gxlow::Command command;
    if (!isCacheFlushed || (u32)(in + (s32)(s32)0xE1000000) < 0x600000) {
        nn::gxlow::Command* sEmptyCommand2 = sEmptyCommand;
        s32 args = sEmptyCommand2->mArgs[3];
        s32 args2 = sEmptyCommand2->mArgs[4];
        s32 args3 = sEmptyCommand2->mArgs[5];
        command.mHeader = sEmptyCommand2->mHeader;
        command.mArgs[3] = args;
        command.mArgs[4] = args2;
        command.mArgs[5] = args3;
        field<u8>(&command, 0x0) = 0;
        u8 v = data_00722A38;
        command.mArgs[0] = out;
        field<u8>(&command, 0x3) = v;
        command.mArgs[6] = a3;
        command.mArgs[1] = in;
        command.mArgs[2] = size;
        nn::gxlow::getInterruptMgr()->mCommandQueue.push(&command);
    }
}
