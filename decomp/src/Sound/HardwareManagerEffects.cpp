#include "Library/SndAuxReturnVolume.hpp"
#include "Library/SndFxDelay.hpp"
#include "Library/SndFxReverb.hpp"
#include "Library/SndSequenceTrackParam.hpp"
#include "Raw.hpp"
#include "Sound/AudioFxDspDelay.hpp"
#include "Sound/AudioFxDspReverb.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::HardwareManager::clearEffects(s32 bus, s32 fadeFrames)
{
    s32 busSlot = (s32)((u8*)this + bus * 16);
    if (fadeFrames == 0) {
        finalizeEffects(bus);
        if (field<s32>(busSlot, 0x20) >= field<s32>(busSlot, 0x1C)) ((nw::snd::internal::MoveValue*)(busSlot + 0x14))->setTarget(0, 0.0f);
    } else {
        ((nw::snd::internal::MoveValue*)(busSlot + 0x14))->setTarget((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)(fadeFrames + 4))) >> 32) >> 2, 0.0f);
    }
}

bool nw::snd::internal::driver::HardwareManager::appendDelay(s32 bus, nn::snd::FxDelay* delay, nn::snd::FxDelayParam* param)
{
    bool isOk;
    s32 busSlot = (s32)((u8*)this + bus * 16);
    if (field<u8>(busSlot, 0x294) != 0) {
        isOk = false;
    } else {
        if (field<s32>(busSlot, 0x20) < field<s32>(busSlot, 0x1C)) finalizeEffects(bus);
        ((nw::snd::internal::MoveValue*)(busSlot + 0x14))->setTarget(0, 1.0f);
        nn::snd::setAuxReturnVolume((s8)bus, 1.0f);
        isOk = delay->attach((s8)bus);
        if (isOk) {
            isOk = delay->setParam(param);
            if (isOk) {
                isOk = delay->setEnabled(true);
                if (isOk) {
                    isOk = true;
                    field<s32>(busSlot, 0x290) = (s32)delay;
                    field<u8>(busSlot, 0x294) = isOk;
                }
            }
        }
    }
    return isOk;
}

bool nw::snd::internal::driver::HardwareManager::appendReverb(s32 bus, nn::snd::FxReverb* reverb, nn::snd::FxReverbParam* param)
{
    bool isOk;
    s32 busSlot = (s32)((u8*)this + bus * 16);
    if (field<u8>(busSlot, 0x29C) != 0) {
        isOk = false;
    } else {
        if (field<s32>(busSlot, 0x20) < field<s32>(busSlot, 0x1C)) finalizeEffects(bus);
        ((nw::snd::internal::MoveValue*)(busSlot + 0x14))->setTarget(0, 1.0f);
        nn::snd::setAuxReturnVolume((s8)bus, 1.0f);
        isOk = reverb->attach((s8)bus);
        if (isOk) {
            isOk = reverb->setParam(param);
            if (isOk) {
                isOk = reverb->setEnabled(true);
                if (isOk) {
                    isOk = true;
                    field<s32>(busSlot, 0x298) = (s32)reverb;
                    field<u8>(busSlot, 0x29C) = isOk;
                }
            }
        }
    }
    return isOk;
}
