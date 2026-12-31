#include "Library/GxLowCommands.hpp"

#include "Library/OsConfigDsp.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

s32 nn::gxlow::cmdTriggerCmdReqQueue(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xC0000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::gxlow::cmdWriteHwRegsWithMask(s32* session, s32 address, void* data, void* mask, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20084;
    field<s32>(tls(), 0x84) = address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0 | size << 0xE | 2;
    field<s32>(tls(), 0x90) = (s32)data;
    field<s32>(tls(), 0x94) = 0x400 | size << 0xE | 2;
    field<s32>(tls(), 0x98) = (s32)mask;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::gxlow::cmdImportDisplayCaptureInfo(s32* session, nn::applet::DisplayCaptureInfo* out)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x180000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) {
        s32 v3 = field<s32>(tls(), 0x88);
        s32 v5 = field<s32>(tls(), 0x8C);
        s32 v6 = field<s32>(tls(), 0x90);
        s32 v4 = field<s32>(tls(), 0x94);
        s32 v7 = field<s32>(tls(), 0x98);
        s32 v8 = field<s32>(tls(), 0x9C);
        s32 v9 = field<s32>(tls(), 0xA0);
        out->mLowerStride = field<s32>(tls(), 0xA4);
        out->mUpperLeftAddress = v3;
        out->mUpperRightAddress = v5;
        out->mUpperFormat = v6;
        out->mUpperStride = v4;
        out->mLowerLeftAddress = v7;
        out->mLowerRightAddress = v8;
        out->mLowerFormat = v9;
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::gxlow::cmdRegisterInterruptRelayQueue(s32* session, s32 event, s32 flags, s32* outSharedMemory, s32* outThreadIndex)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x130042;
    field<s32>(tls(), 0x8C) = event;
    field<s32>(tls(), 0x84) = flags;
    field<s32>(tls(), 0x88) = 0;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) {
        *outThreadIndex = field<s32>(tls(), 0x88);
        *outSharedMemory = field<s32>(tls(), 0x90);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

void nn::gxlow::disableInterrupts()
{
    nn::gxlow::CTR::disableInterrupts();
}

// Keeps the interrupt handlers from running until enableInterrupts.
void nn::gxlow::CTR::disableInterrupts()
{
    sGspLock.enter();
}
