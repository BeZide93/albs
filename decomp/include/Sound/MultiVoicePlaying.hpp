#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

struct S_0056D49C;
namespace nn { namespace snd { class AdpcmContext; } }
namespace nn { namespace snd { class AdpcmParam; } }
namespace nn { namespace snd { class MixParam; } }
namespace nn { namespace snd { class Voice; } }
namespace nn { namespace snd { class WaveBuffer; } }
namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }

// One or two DSP voices that play one mono or stereo sound.
// 0x60 bytes, as far as is known
class nw::snd::internal::driver::MultiVoice
{
public:
    void updateStatus(); // 00414348
    void updateVoicePriority(); // 00414570
    void calc(); // 00414730
    void update(); // 00414C3C
    void construct(); // 00414F8C
    nw::snd::internal::driver::MultiVoice* destruct(); // 00414FBC
    static void singleVoiceCallback(s32 voice, nw::snd::internal::driver::MultiVoice* multiVoice); // 004145F8
    static void voiceCallback(s32 voice, nw::snd::internal::driver::MultiVoice* multiVoice); // 00414648
    bool alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg); // 00414A40
    void free(); // 0041497C
    void setFormat(nw::snd::internal::WaveInfo* format); // 00413DF8
    void start(); // 00414BF8
    void stop(); // 004149E4
    void pause(bool isPaused); // 00414BD8
    void setVolume(f32 volume); // 00414F54
    void setPitch(f32 pitch); // 00414EF4
    void setPanMode(u8 mode); // 00413EF0
    void setPanCurve(u8 curve); // 00413FC0
    void setPan(f32 pan); // 00414C18
    void setSurroundPan(f32 pan); // 00414404
    void setLowPassFreq(f32 freq); // 00413ECC
    void setBiquadFilter(s32 type, f32 value); // 00414428
    void setMainSend(f32 send); // 00413F7C
    void setFxSend(s32 bus, f32 send); // 00414F18
    void setPriority(s32 priority); // 00413FE0
    void setFrontBypass(bool isBypassed); // 004143C0
    void setInterpolationType(s32 type); // 0041450C
    void calcMix(s32 channel, nn::snd::MixParam* mix); // 00414038
    void updateMix(); // 00414E2C
    void setAdpcmParam(s32 channel, nn::snd::AdpcmParam* param); // 004143B4
    void appendWaveBuffer(s32 channel, nn::snd::WaveBuffer* waveBuffer, bool isLast); // 00414490
    static void calcOffsetAdpcmContext(nn::snd::AdpcmContext* context, nn::snd::AdpcmParam* param, s32 offsetSamples, s32 dataAddress); // 004144B8
    void setSurroundPreprocessed(bool isPreprocessed); // 004145B8
    static s32 frameToByte(s32 frame, s32 format); // 00413F10
    s32 getFormat(); // 0056D4BC
    bool isPlaying(); // 0056D49C
    s32 getPlayPosition(); // 0056D488

    nn::snd::Voice* mVoices[2]; // 0
    s32 mVoiceNum; // 8
    s32 mCallback; // C
    s32 mCallbackArg; // 10
    bool mIsActive; // 14
    bool mIsStarting; // 15
    bool mIsStarted; // 16
    bool mIsPaused; // 17
    bool mIsPausing; // 18
    u8 unk19[0x1];
    bool mIsInitializing; // 1A
    bool mIsAllocFailed; // 1B
    nn::snd::WaveBuffer* mLastWaveBuffer; // 1C
    u16 mSyncFlags; // 20
    u8 mBiquadFilterType; // 22
    bool mIsFrontBypass; // 23
    f32 mVolume; // 24
    f32 mPitch; // 28
    u8 mPanMode; // 2C
    u8 mPanCurve; // 2D
    u8 unk2E[0x2];
    f32 mPan; // 30
    f32 mSurroundPan; // 34
    f32 mLowPassFreq; // 38
    f32 mBiquadFilterValue; // 3C
    s32 mPriority; // 40
    f32 mMainSend; // 44
    f32 mFxSends[2]; // 48
    u8 mSampleFormat; // 50
    u8 unk51[0x7];
    nw::ut::internal::LinkListNode mLink; // 58
};

// 0x5 bytes, as far as is known
struct S_0056D49C
{
    u8 unk0[0x4];
    u8 unk4; // 4
};
