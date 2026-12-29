#include "Library/AppletSession.hpp"

#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern s32 sSleepNotification;
extern bool sIsShutdownStarted;

void nn::applet::setDspAwake(bool isAwake)
{
    s32 v3;
    if (!isAwake) {
        if (!nn::dsp::isComponentLoaded()) return;
        nn::dsp::sleep();
        v3 = 1;
    } else {
        if (!sIsDspStoppedForApplet) return;
        nn::dsp::wakeUp();
        v3 = 0;
    }
    sIsDspStoppedForApplet = v3;
}

void nn::applet::openSession()
{
    s32 v6;
    s32 v2;
    s32 sAppletLock2 = sAppletLock;
    if (sAppletLock2 != 0) {
        s32 v = ::svc<0x24, 0xd>(v2, sAppletLock2, -1, -1);
        if ((s32)((u32)v >> 0x1F) != 0) nn::err::handleFailure(v);
    }
    s32 v5 = data_00715828;
    if (data_0071582C == 0) data_0071582C = v5;
    if (sAptSession != 0) {
        v6 = (s32)(s32)0xE0A0CFF9;
    } else {
        const char* p = (const char*)data_0071582C;
        v6 = nn::srv::getServiceHandle(&sAptSession, p, getStringLength(p), 0);
    }
    if ((s32)((u32)v6 >> 0x1F) == 0) return;
    nn::err::throwUnlessStatus(v6, 0x108E70);
}

bool nn::applet::cancelParameter(bool isSenderChecked, s32 sender, bool isReceiverChecked, s32 receiver)
{
    s32 b1c[2];
    nn::applet::openSession();
    s32 v3 = nn::applet::cmdCancelParameter(isSenderChecked, sender, isReceiverChecked, receiver, (u8*)b1c);
    if ((s32)((u32)v3 >> 0x1F) != 0) nn::err::throwUnlessStatus(v3, 0x108ED0);
    nn::applet::closeSession();
    return field<s8>(b1c, 0x0);
}

// 1 asks whether the console may sleep, 2 means that it does, 3 that it woke up, 4 that it was called off.
s32 nn::applet::getSleepNotification()
{
    return (u8&)sSleepNotification;
}

void nn::applet::setShutdownStarted(bool isStarted)
{
    sIsShutdownStarted = isStarted;
}

void nn::applet::setSleepNotification(u8 notification)
{
    (u8&)sSleepNotification = notification;
}

void nn::applet::clearSleepNotification()
{
    (u8&)sSleepNotification = 0;
}
