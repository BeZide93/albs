#include "Library/GxLowWriteHwRegs.hpp"

#include "Raw.hpp"
#include "Types.hpp"

s32 nn::gxlow::cmdWriteHwRegs(s32* session, s32 address, void* data, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x10082;
    field<s32>(tls(), 0x84) = address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0 | size << 0xE | 2;
    field<s32>(tls(), 0x90) = (s32)data;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::gxlow::cmdFlushDataCache(s32* session, s32 process, void* address, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80082;
    field<s32>(tls(), 0x90) = process;
    field<s32>(tls(), 0x84) = (s32)address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}
