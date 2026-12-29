#include "Library/AppletCommand.hpp"

#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

s32 nn::applet::cmdCancelLibraryApplet(bool isApplicationEnd)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x3B0040;
    field<u8>(tls(), 0x84) = isApplicationEnd;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::cmdSetApplicationCpuTimeLimit(s32 a0, s32 limit)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x4F0080;
    field<s32>(tls(), 0x84) = a0;
    field<s32>(tls(), 0x88) = limit;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
