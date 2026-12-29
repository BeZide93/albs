#include "Library/SndDspInterface.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nn::snd::DspMasterSettings::resendParameter()
{
    sDspInterface.setMasterVolume(mMasterVolume * mMasterVolumeScale);
    for (s32 i = 0; i < 2; i++) {
        s32 v3 = (s32)((u8*)this + (s8)i * 4);
        sDspInterface.setAuxReturnVolume((s8)i, field<f32>(v3, 0xC));
        sDspInterface.setAuxEnabled((s8)i, field<s32>(v3, 0x14) == 0 && !mIsAuxEnabled[(s8)i] ? 0 : 1);
        sDspInterface.setAuxFrontBypass((s8)i, mIsAuxFrontBypass[(s8)i]);
    }
    sDspInterface.setOutputMode(mOutputMode);
    sDspInterface.setClippingMode(mClippingMode);
    sDspInterface.setSurroundDepth(mSurroundDepth);
    sDspInterface.setSurroundSpeakerPosition(mSpeakerPosition);
    sDspInterface.setRearRatio(mRearRatio);
    sDspInterface.setOutputBufferNum(mOutputBufferNum);
    unk2C = 0;
    sDspInterface.setSyncMode(mSyncMode);
}

void nn::snd::DspMasterSettings::setAuxReturnVolume(s32 bus, f32 volume)
{
    if (!mIsInitialized) return;
    mAuxReturnVolumes[bus] = volume;
    sDspInterface.setAuxReturnVolume(bus, volume);
}
