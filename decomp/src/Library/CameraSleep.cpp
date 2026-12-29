#include "Library/CameraSleep.hpp"

#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

void func_003D0040();

s32 nn::camera::cmdSetSleepCamera(u8 cameras)
{
    s32 v2;
    field<s32>(tls(), 0x80) = (s32)&func_003D0040;
    field<u8>(tls(), 0x84) = cameras;
    s32 v = ::svc<0x32, 0x1>(v2, sCameraSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}
