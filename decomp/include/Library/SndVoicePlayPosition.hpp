#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Library/SndDspInterface.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/SndVoiceState.hpp"
#include "Sound/BiquadFilterBpf2048.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class Voice; } }
namespace nn { namespace snd { class VoiceImpl; } }

// One of the DSP's 24 voices, as the program sets it.
// 0x6c bytes, as far as is known
class nn::snd::Voice
{
public:
    Voice(s32 id); // 003DE504
    void setPitch(f32 pitch); // 003DE4E4
    void setVolume(f32 volume); // 003E176C
    void setState(SndVoiceState state); // 003E16D4
    void setMix(nn::snd::MixParam* mix); // 003E0C30
    void enableLowPassFilter(bool isEnabled); // 003E11F0
    void enableBiquadFilter(bool isEnabled); // 003DE438
    void setLowPassFreq(s32 freq); // 003DE458
    void setBiquadFilterCoefs(nn::snd::BiquadFilterCoefs* coefs); // 003E1634
    void setPriority(s32 priority); // 003DE404
    void setSampleRate(s32 rate); // 003E1224
    void setChannelNum(s32 num); // 003E145C
    void setSampleFormat(s32 format); // 003E147C
    void setInterpolationType(u8 type); // 003E15CC
    void setFrontBypass(bool isBypassed); // 003E15B0
    void initialize(); // 003DE328
    void setAdpcmCoefs(s16* coefs); // 003E11D0
    void appendWaveBuffer(nn::snd::WaveBuffer* buffer); // 003E14A0
    void setSurroundPreprocessed(bool isPreprocessed); // 003E1600
    s32 getPlayPosition(); // 00564678

    s32 mId; // 0
    SndVoiceState mState; // 4
    u8 mInterpolationType; // 5
    u8 unk6[0x1];
    u8 mFilterFlags; // 7
    nn::snd::LowPassFilterCoefs mLowPassCoefs; // 8
    nn::snd::BiquadFilterCoefs mBiquadCoefs; // C
    u8 unk16[0x2];
    s32 mSampleRate; // 18
    f32 mPitch; // 1C
    s32 mPriority; // 20
    nn::snd::Voice* mPrev; // 24
    nn::snd::Voice* mNext; // 28
    s32 mCallback; // 2C
    s32 mCallbackArg; // 30
    nn::snd::MixParam mMix; // 34
    f32 mVolume; // 64
    nn::snd::VoiceImpl* mImpl; // 68
};

// The driver's side of a voice: what is sent to the DSP.
// 0x7c bytes, as far as is known
class nn::snd::VoiceImpl
{
public:
    VoiceImpl(s32 id); // 003E178C
    void setChannelNum(s32 num); // 003E1464
    void setSampleFormat(s32 format); // 003E1484
    void setInterpolationType(u8 type); // 003E15D8
    void setFrontBypass(bool isBypassed); // 003E15B8
    void setPitch(f32 pitch); // 003E16AC
    void initialize(); // 003E0B28
    void setMix(nn::snd::MixParam* mix); // 003E0C5C
    void sendMix(); // 003E0C9C
    void sendSyncCount(); // 003E0D84
    void resendParameter(); // 003E0DC0
    void sendParameter(); // 003E0DCC
    void updateStatus(nn::snd::DspVoiceStatus* status); // 003E1084
    void setAdpcmCoefs(s16* coefs); // 003E11D8
    void setFilterFlags(u8 flags); // 003E1210
    void sendWaveBuffers(); // 003E125C
    void appendWaveBuffer(nn::snd::WaveBuffer* buffer); // 003E14A8
    void clearWaveBuffers(); // 003E1544
    void sendWaveBuffersIfPlaying(); // 003E15EC
    void setSurroundPreprocessed(bool isPreprocessed); // 003E1608
    void setLowPassCoefs(nn::snd::LowPassFilterCoefs* coefs); // 003E161C
    void start(); // 003E1684
    void setState(SndVoiceState state); // 003E1700
    void setVolume(f32 volume); // 003E1778
    s32 getPlayPosition(); // 00564680

    s32 mId; // 0
    s16 mSyncCount; // 4
    u16 mNextBufferId; // 6
    s32 mPlayPosition; // 8
    bool mIsPlaying; // C
    SndVoiceState mState; // D
    u8 mInterpolationType; // E
    u8 mFilterFlags; // F
    nn::snd::LowPassFilterCoefs mLowPassCoefs; // 10
    nn::snd::BiquadFilterCoefs mBiquadCoefs; // 14
    u16 mFormat; // 1E
    s32 mSampleRate; // 20
    f32 mPitch; // 24
    f32 mRate; // 28
    s32 mDspCycles; // 2C
    nn::snd::WaveBuffer* mFirstBuffer; // 30
    s16 mQueuedNum; // 34
    s16 mQueueIndex; // 36
    nn::snd::MixParam mMix; // 38
    f32 mVolume; // 68
    u16 mDirtyFlags; // 6C
    bool mUsesAdpcmContext; // 6E
    bool mIsBufferCanceled; // 6F
    nn::os::CriticalSection mLock; // 70
};
