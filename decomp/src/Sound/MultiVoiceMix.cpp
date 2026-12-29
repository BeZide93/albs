#include "Library/SndDspInterface.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Raw.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::MultiVoice::updateMix()
{
    nn::snd::MixParam mix;
    for (s32 i = 0; mVoiceNum > i; i++) {
        nn::snd::Voice* voice = mVoices[i];
        if (voice) {
            calcMix(i, &mix);
            voice->setMix(&mix);
        }
    }
}

void nw::snd::internal::driver::MultiVoice::setPitch(f32 pitch)
{
    if (mPitch != pitch) {
        u16 syncFlags = mSyncFlags;
        mPitch = pitch;
        mSyncFlags = syncFlags | 4;
    }
}

void nw::snd::internal::driver::MultiVoice::setFxSend(s32 bus, f32 send)
{
    nn::snd::Voice** p = &mVoices[bus];
    if (send < 0.0f) send = 0.0f;
    if (flt((s32)p[18]) != send) {
        (f32&)p[18] = send;
        mSyncFlags |= 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setVolume(f32 volume)
{
    if (volume < 0.0f) volume = 0.0f;
    if (mVolume != volume) {
        u16 syncFlags = mSyncFlags;
        mVolume = volume;
        mSyncFlags = syncFlags | 64;
    }
}
