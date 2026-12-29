#include "Library/DspSession.hpp"

#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/FramebufferState.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

extern s32 data_006B478C;

void nn::dsp::finalize()
{
    s32 v4;
    if (sDspSession != 0) {
        nn::applet::removeSleepAcceptedCallback(&sDspSleepAcceptedCallback);
        s32 closeResult = ::svc<0x23, 0x1>(v4, sDspServiceHandle);
        s32 v5 = data_006B478C;
        sDspSession = 0;
        sDspServiceHandle = v5;
    }
}

s32 nn::dsp::recvData(u16 index, u16* data)
{
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 == 0) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::cmdRecvData((s32*)sDspSession2, index, data);
}
