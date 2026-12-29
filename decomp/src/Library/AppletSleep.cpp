#include "Library/AppletSleep.hpp"

#include "Library/AppletCommand.hpp"
#include "Library/AppletNotifications.hpp"
#include "Library/AppletSession.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

extern s32 sHomeButtonNotification;

s32 nn::applet::getHomeButtonNotification()
{
    return (u8&)sHomeButtonNotification;
}

void nn::applet::setHomeButtonNotification(u8 notification)
{
    (u8&)sHomeButtonNotification = notification;
}

void nn::applet::clearHomeButtonNotification()
{
    (u8&)sHomeButtonNotification = 0;
}

void nn::applet::sendSleepNotificationComplete()
{
    nn::applet::openSession();
    s32 v3 = nn::applet::cmdReplySleepNotificationComplete(nn::applet::getAppletId());
    if ((s32)((u32)v3 >> 0x1F) != 0) nn::err::throwUnlessStatus(v3, 0x109008);
    nn::applet::closeSession();
}

s32 nn::applet::sendParameter(s32 receiver, AppletCommand command, void* parameter, s32 parameterSize, s32 handle, s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    s32 v5;
    s32 v3;
    s32 v2;
    s32 v10;
    s32 v18;
    s32 v = sZeroTimeoutLow ^ timeoutLow | sZeroTimeoutHigh ^ timeoutHigh;
    if (v == 0 || (timeoutHigh ^ sInfiniteTimeoutHigh | timeoutLow ^ sInfiniteTimeoutLow) == 0) {
        v2 = 0;
        v3 = 0;
    } else {
        s32 v4 = ::svc<0x28, 0x0>(v5);
        v3 = v4;
        v2 = v5;
    }
    for (;;) {
        void* p = parameter;
        void* p2 = (void*)parameterSize;
        if ((u32)parameterSize > 0x1000) nndbgPanic();
        if (!p || !p2) {
            p = NULL;
            p2 = p;
        }
        nn::applet::openSession();
        v10 = nn::applet::cmdSendParameter(nn::applet::getAppletId(), receiver, command, (s32)p, (s32)p2, handle);
        if ((v10 & (s32)0x80000000) >= 0 && (s32)((u32)(command & 0x10000) >> 16) != 0) nn::applet::stopNotificationThread();
        nn::applet::closeSession();
        if ((v10 & (s32)0x80000000) >= 0 || v10 != (s32)(s32)0xC8A0CC02) break;
        s32 v16 = sZeroTimeoutLow ^ timeoutLow | sZeroTimeoutHigh ^ timeoutHigh;
        if (v16 == 0) break;
        if ((timeoutHigh ^ sInfiniteTimeoutHigh | timeoutLow ^ sInfiniteTimeoutLow) != 0) {
            s32 v17 = ::svc<0x28, 0x0>(v18);
            s32 v19 = v18 - v2 - (((u32)v17 >= (u32)v3) ^ 1);
            s32 v20 = (s32)(((s64)((u64)(u32)(v17 - v3) * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
            s32 v21 = (s32)((s64)((u64)(u32)v19 * (u32)(s32)(s32)0xBAD34AEE));
            s32 v22 = v19 * 0 + ((v19 >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)v19 * (u32)(s32)(s32)0xBAD34AEE)) >> 32));
            s32 v23 = (s32)(join(v21, v22) + (s64)((u64)(u32)3 * (u32)(v17 - v3)));
            s32 v24 = (s32)((join(v21, v22) + (s64)((u64)(u32)3 * (u32)(v17 - v3))) >> 32) + ((s32)((s64)((u64)(u32)v19 * (u32)3)) + ((u32)(v20) < (u32)0)) + ((u32)(v23 + v20) < (u32)v20);
            if (timeoutHigh - v24 - (((u32)timeoutLow >= (u32)(v23 + v20)) ^ 1) < 0) break;
        }
        nn::os::sleepThread((s32)((s64)((u64)(u32)0xA * (u32)0xF4240)), 0xA * 0 + ((0xA >> 0x1F) * 0xF4240 + (s32)(((s64)((u64)(u32)0xA * (u32)0xF4240)) >> 32)));
    }
    return v10;
}

s32 nn::applet::cmdSleepSystem(s32 a0, s32 a1)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x420080;
    field<s32>(tls(), 0x84) = a0;
    field<s32>(tls(), 0x88) = a1;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}
