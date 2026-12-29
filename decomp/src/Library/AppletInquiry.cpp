#include "Library/AppletInquiry.hpp"

#include "Library/AppletCommand.hpp"
#include "Library/AppletNotifications.hpp"
#include "Library/AppletSession.hpp"
#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

s32 nn::applet::cmdInquireNotification(s32 id, u8* outNotification)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xB0040;
    field<s32>(tls(), 0x84) = id;
    s32 v = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((v & (s32)0x80000000) >= 0) {
        *outNotification = field<u8>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::applet::glanceParameter(s32* outSender, AppletCommand* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle)
{
    s32 b34;
    s32 b30[1];
    s32 b2c[1];
    s32 b28[1];
    s32 b24[1];
    s32 v7;
    s32 v8;
    AppletCommand* p = outCommand;
    s32* p2 = outSender;
    s32* p3 = outReadSize;
    s32* p4 = outHandle;
    s32 v = bufferSize;
    nn::applet::openSession();
    if (!p2) p2 = (s32*)b30;
    AppletCommand* p5 = p;
    if (!p5) p = (AppletCommand*)b2c;
    AppletCommand* p6 = p;
    void* p7 = buffer;
    if (!p7 || v == 0) {
        p7 = b28;
        v = 0;
    }
    if (!p3) p3 = (s32*)b24;
    if (!p4) p4 = &b34;
    b34 = 0;
    s32 v5 = nn::applet::cmdGlanceParameter(p2, nn::applet::getAppletId(), (s32*)p6, p7, v, p3, p4);
    s32 v6 = b34;
    if (v6 != 0) v7 = ::svc<0x23, 0x1>(v8, v6);
    nn::applet::closeSession();
    return v5;
}

bool nn::applet::isActive()
{
    return sIsAppletActive;
}
