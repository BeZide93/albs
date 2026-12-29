#pragma once

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Sound/ChannelDisposer.hpp"
#include "Sound/EnvGenerator.hpp"
#include "Sound/LfoTarget.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Types.hpp"

struct S_00417A38;
struct S_0041BF50_80_0;
namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundPlayer; } } } }

// 0x1a8 bytes, as far as is known
struct S_00417A38
{
    u8 unk0[0x7a];
    u8 unk7A; // 7A
    u8 unk7B[0xb5];
    nw::snd::internal::driver::Channel* unk130; // 130
    u8 unk134[0x70];
    S_00417A38* unk1A4; // 1A4
};

// 0xc bytes, as far as is known
struct S_0041BF50_80_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// One sound of a sequence or wave sound that is being played: envelope, vibrato and what the track sets.
// 0x1b0 bytes, as far as is known
class nw::snd::internal::driver::Channel
{
public:
    void update(bool isPeriodic); // 0041CE60
    static void voiceCallback(nw::snd::internal::driver::MultiVoice* voice, s32 status, nw::snd::internal::driver::Channel* channel); // 00417EC8
    s32 construct(); // 0041D524
    nw::snd::internal::driver::Channel* destruct(); // 0041D5C0
    void stop(); // 0041CD48
    static nw::snd::internal::driver::Channel* alloc(s32 voiceNum, s32 priority, s32 callback, nw::snd::internal::driver::WaveSoundPlayer* callbackArg); // 0041CA44
    void initialize(s32 callback, s32 callbackArg); // 0041D3F8
    static void detachCallback(nw::snd::internal::driver::Channel* channel); // 0041CA0C
    void release(); // 0041D24C
    void setSweep(s32 length, bool isAuto, f32 pitch); // 0041CACC
    void start(nw::snd::internal::WaveInfo* waveInfo, s32 length, s32 startOffset); // 0041CDB8
    void setUserBiquadFilter(s32 type, f32 value); // 0041CAE4
    void updateSweep(s32 count); // 0041CA24
    void noteOff(); // 0041D1FC
    void appendWaveBuffer(nw::snd::internal::WaveInfo* waveInfo, s32 startOffset); // 0041CAF0

    nn::snd::WaveBuffer mWaveBuffers[4]; // 0
    nn::snd::AdpcmContext mAdpcmContexts[2]; // 60
    nn::snd::AdpcmContext mLoopAdpcmContexts[2]; // 6C
    s32 mLoopStartFrame; // 78
    bool mIsLoop; // 7C
    u8 unk7D[0x3];
    nw::snd::internal::driver::ChannelDisposer mDisposer; // 80
    nw::snd::internal::EnvGenerator mEnvelope; // 90
    nw::snd::internal::CurveLfo mLfos[4]; // AC
    LfoTarget mLfoTargets[4]; // 12C
    bool mIsPaused; // 130
    bool mIsActive; // 131
    bool mIsAllocated; // 132
    bool mIsAutoSweep; // 133
    bool mIsReleasePriorityFix; // 134
    bool mIgnoresNoteOff; // 135
    u8 mBiquadFilterType; // 136
    u8 unk137[0x1];
    f32 mUserVolume; // 138
    f32 mUserPitchRatio; // 13C
    f32 mUserPan; // 140
    f32 mUserSurroundPan; // 144
    f32 mUserLowPassFreq; // 148
    f32 mBiquadFilterValue; // 14C
    f32 mUserMainSend; // 150
    f32 mUserFxSends[2]; // 154
    f32 mUserPitch; // 15C
    f32 mSweepPitch; // 160
    s32 mSweepCounter; // 164
    s32 mSweepLength; // 168
    f32 mInitVolume; // 16C
    f32 mInitPan; // 170
    f32 mInitSurroundPan; // 174
    f32 mTune; // 178
    u8 mSilenceVolumeFrom; // 17C
    u8 mSilenceVolumeTo; // 17D
    u16 mSilenceFrames; // 17E
    u16 mSilenceCounter; // 180
    u8 unk182[0x2];
    f32 mCent; // 184
    f32 mCentPitch; // 188
    s32 mLength; // 18C
    u8 mPanMode; // 190
    u8 mPanCurve; // 191
    u8 mKey; // 192
    u8 mOriginalKey; // 193
    u8 mKeyGroup; // 194
    u8 mInterpolationType; // 195
    u8 unk196[0x2];
    s32 mCallback; // 198
    s32 mCallbackArg; // 19C
    nw::snd::internal::driver::MultiVoice* mVoice; // 1A0
    nw::snd::internal::driver::Channel* mNext; // 1A4
    nw::ut::internal::LinkListNode mLink; // 1A8
};
