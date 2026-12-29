#include "Sound/MultiVoiceWaveBuffer.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::MultiVoice::setAdpcmParam(s32 channel, nn::snd::AdpcmParam* param)
{
    mVoices[channel]->setAdpcmCoefs(&param->mCoefs[0]);
}

void nw::snd::internal::driver::MultiVoice::setFrontBypass(bool isBypassed)
{
    for (s32 i = 0; mVoiceNum > i; i++) {
        nn::snd::Voice* voice = mVoices[i];
        if (voice) voice->setFrontBypass(isBypassed);
    }
    mIsFrontBypass = isBypassed;
}

void nw::snd::internal::driver::MultiVoice::setSurroundPan(f32 pan)
{
    if (mSurroundPan != pan) {
        u16 syncFlags = mSyncFlags;
        mSurroundPan = pan;
        mSyncFlags = syncFlags | 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setBiquadFilter(s32 type, f32 value)
{
    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    s32 isTypeChanged = 0;
    u8 oldType = mBiquadFilterType;
    if (oldType != type) mBiquadFilterType = type;
    f32 biquadFilterValue = mBiquadFilterValue;
    if (oldType != type) isTypeChanged = 1;
    if (biquadFilterValue != value) {
        mBiquadFilterValue = value;
    } else if (isTypeChanged == 0) {
        return;
    }
    mSyncFlags |= 32;
}

void nw::snd::internal::driver::MultiVoice::appendWaveBuffer(s32 channel, nn::snd::WaveBuffer* waveBuffer, bool isLast)
{
    mVoices[channel]->appendWaveBuffer(waveBuffer);
    if (isLast) mLastWaveBuffer = waveBuffer;
}

void nw::snd::internal::driver::MultiVoice::calcOffsetAdpcmContext(nn::snd::AdpcmContext* context, nn::snd::AdpcmParam* param, s32 offsetSamples, s32 dataAddress)
{
    s32 samples[8];
    s32 address = dataAddress;
    s32 decodedCount = 0;
    if (offsetSamples != 0) {
        do {
            nn::snd::decodeAdpcm(address, (s32)samples, (s32)param, context, 0xE);
            decodedCount += 0xE;
            address += 8;
        } while ((u32)decodedCount < (u32)offsetSamples);
    }
}

void nw::snd::internal::driver::MultiVoice::setInterpolationType(s32 type)
{
    for (s32 i = 0; mVoiceNum > i; i++) {
        nn::snd::Voice* voice = mVoices[i];
        if (voice) {
            s32 voiceInterpolation = 0;
            if (type != 0) {
                if (type == 1) {
                    voiceInterpolation = 1;
                } else if (type == 2) {
                    voiceInterpolation = 2;
                }
            }
            voice->setInterpolationType(voiceInterpolation);
        }
    }
}
