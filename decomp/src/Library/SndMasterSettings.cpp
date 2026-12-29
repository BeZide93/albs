#include "Library/SndMasterSettings.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Library/SndOutputMode.hpp"
#include "Library/SndSoftwareDelay.hpp"
#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nn::snd::MasterSettings::clearAuxEffects(s32 bus)
{
    mLock.enter();
    s32 v3 = (s32)((u8*)this + bus * 8);
    nn::snd::SoftwareDelay* softwareDelay = (nn::snd::SoftwareDelay*)field<s32>(v3, 0x34);
    if (softwareDelay) softwareDelay->finalize();
    nn::snd::SoftwareReverb* softwareReverb = (nn::snd::SoftwareReverb*)field<s32>(v3, 0x38);
    if (softwareReverb) softwareReverb->finalize();
    field<s32>(v3, 0x34) = 0;
    field<s32>(v3, 0x38) = 0;
    sDspMasterSettings.setAuxEnabled(bus, false);
    mLock.leave();
}

// How much of the DSP's time the final mix takes, by the output mode and the way of clipping.
s32 nn::snd::MasterSettings::getRequiredDspCycles()
{
    SndOutputMode outputMode = mOutputMode;
    s32 cycles = 0xCD78;
    if (outputMode == cSndOutputMode_Mono) {
        cycles = 0xDF0C;
    } else if (outputMode == cSndOutputMode_Stereo) {
        cycles = 0xD930;
    } else if (outputMode == cSndOutputMode_Surround) {
        if (nn::snd::isHeadphoneConnected()) {
            cycles = 0x30BB0;
        } else {
            cycles = 0x37140;
        }
    }
    u8 clippingMode = mClippingMode;
    if (clippingMode == 0) {
        cycles += 0x5DC;
    } else if (clippingMode == 1) {
        cycles += 0x2710;
    }
    return cycles;
}

// Runs the bus's software delay, or its reverb, over the samples.
void nn::snd::MasterSettings::processAuxEffect(s32 bus, s32* samples)
{
    nn::snd::AuxBusData busData;
    mLock.enter();
    busData.mFrontLeft = samples;
    busData.mFrontRight = &samples[160];
    busData.mRearLeft = &samples[320];
    busData.mRearRight = &samples[480];
    s32 v3 = (s32)((u8*)this + bus * 8);
    nn::snd::SoftwareDelay* softwareDelay = (nn::snd::SoftwareDelay*)field<s32>(v3, 0x34);
    if (!softwareDelay) {
        nn::snd::SoftwareReverb* softwareReverb = (nn::snd::SoftwareReverb*)field<s32>(v3, 0x38);
        if (softwareReverb) softwareReverb->process(&busData);
    } else {
        softwareDelay->process(&busData);
    }
    mLock.leave();
}
