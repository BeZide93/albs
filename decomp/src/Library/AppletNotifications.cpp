#include "Library/AppletNotifications.hpp"

#include "Library/Applet.hpp"
#include "Library/AppletCommand.hpp"
#include "Library/AppletSession.hpp"
#include "Library/AppletSleepState.hpp"
#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

extern bool sIsPowerButtonNotified;
extern bool sIsShutdownNotified;
extern s32 sHomeButtonState;

s32 nn::gxlow::cmdSetLcdForceBlack(s32* session, bool isBlack)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xB0040;
    field<u8>(tls(), 0x84) = isBlack;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

void nn::os::initializeHandle(s32* handle)
{
    *handle = 0;
}

void nn::applet::setWakeUpCommand(s32 command)
{
    sWakeUpCommand = command;
}

s32 nn::applet::getHomeButtonState()
{
    return (u8&)sHomeButtonState;
}

void nn::applet::setHomeButtonState(s32 state)
{
    (u8&)sHomeButtonState = state;
}

void nn::applet::setShutdownNotification()
{
    sIsShutdownNotified = true;
}

bool nn::applet::getShutdownNotification()
{
    return sIsShutdownNotified;
}

void nn::applet::clearShutdownNotification()
{
    sIsShutdownNotified = false;
}

AppletSleepState nn::applet::getSleepState()
{
    return (AppletSleepState)(u8&)sAppletSleepState;
}

void nn::applet::setPowerButtonNotification()
{
    sIsPowerButtonNotified = true;
}

bool nn::applet::getPowerButtonNotification()
{
    return sIsPowerButtonNotified;
}

void nn::applet::clearPowerButtonNotification()
{
    sIsPowerButtonNotified = false;
}

s32 nn::applet::getAppletId()
{
    return sAppletId;
}

s32 nn::applet::tryReceiveParameter(s32* outSender, AppletCommand* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle, bool isTryOnly)
{
    s32 b34;
    s32 b30[1];
    s32 b2c[1];
    s32 b28[1];
    s32 b24[1];
    s32 v5;
    s32 v9;
    s32 v13;
    s32 v14;
    s32* p = outSender;
    AppletCommand* p2 = outCommand;
    s32* p3 = outReadSize;
    s32* p4 = outHandle;
    void* p5 = buffer;
    s32 v = bufferSize;
    if (!isTryOnly) {
        nn::applet::waitForParameterEvent();
    } else if (!nn::applet::tryWaitForParameterEvent()) {
        v5 = (s32)(s32)0xC8A0CFEF;
        return v5;
    }
    if (nn::applet::getWakeUpCommand() == 0) {
        if (!p) p = (s32*)b30;
        if (!p2) p2 = (AppletCommand*)b2c;
        if (!p5) {
            v = 0;
        } else if (v != 0) {
            goto L30;
        }
        p5 = b28;
    L30:;
        if (!p3) p3 = (s32*)b24;
        if (!p4) p4 = &b34;
        b34 = 0;
        nn::applet::openSession();
        v9 = nn::applet::cmdReceiveParameter(p, nn::applet::getAppletId(), (s32*)p2, p5, v, p3, p4);
        nn::applet::closeSession();
        s32 v12 = b34;
        if (v12 != 0) v13 = ::svc<0x23, 0x1>(v14, v12);
    } else {
        *p2 = (AppletCommand)nn::applet::getWakeUpCommand();
        nn::applet::setWakeUpCommand(0);
        nn::applet::clearParameterEvent();
        if (p) *p = 0;
        if (p3) *p3 = 0;
        v9 = 0;
        if (p4) *p4 = sNoHandle;
    }
    nn::applet::clearParameterEvent();
    v5 = v9;
    return v5;
}
