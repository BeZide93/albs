#include "Library/GxLow.hpp"

#include "Library/AppletNotifications.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

// Ends the forced black screen from the program's start.
void nn::gxlow::showLcd()
{
    if (!sIsGspInitialized) return;
    nn::gxlow::cmdSetLcdForceBlack(&sGxSession, false);
}

void nn::gxlow::finalizeAll(s32 a0)
{
    nn::gxlow::finalize();
}

void nn::gxlow::finalize()
{
    s32 v8;
    sGspLock.enter();
    if (!sIsGspInitialized) {
        sGspLock.leave();
        return;
    }
    sInterruptMgr->finalize();
    s32 v7 = ::svc<0x23, 0x1>(v8, sGspSession);
    sGxSession = data_006B47A0;
    sIsGspInitialized = false;
    sGspLock.leave();
}
