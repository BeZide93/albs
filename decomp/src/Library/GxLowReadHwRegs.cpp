#include "Library/GxLowReadHwRegs.hpp"

#include "Raw.hpp"
#include "Types.hpp"

s32 nn::gxlow::cmdReadHwRegs(s32* session, s32 address, void* out, s32 size)
{
    s32 v4;
    field<s32>(tls(), 0x80) = 0x40080;
    field<s32>(tls(), 0x84) = address;
    field<s32>(tls(), 0x88) = size;
    s32 v = field<s32>(tls(), 0x180);
    s32 v2 = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | size << 0xE | 2;
    field<s32>(tls(), 0x184) = (s32)out;
    s32 v3 = ::svc<0x32, 0x1>(v4, *session);
    field<s32>(tls(), 0x180) = v;
    field<s32>(tls(), 0x184) = v2;
    if ((v3 & (s32)0x80000000) >= 0) v3 = field<s32>(tls(), 0x84);
    return v3;
}
