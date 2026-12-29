#pragma once

#include "Library/Sound/CurveLfoParam.hpp"
#include "Library/Sound/MoveValueS8.hpp"
#include "Library/Sound/MoveValueU8.hpp"
#include "Library/Sound/SequenceCallStackEntry.hpp"
#include "Sound/LfoTarget.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrack; } } } }

// One of the up to 16 tracks of a sequence. It holds what the sequence commands set (volume, pitch, pan, envelope, LFOs) and the channels of the notes that still sound.
// 0x134 bytes, as far as is known
class nw::snd::internal::driver::SequenceTrack
{
public:
    SequenceTrack(); // 00417C84
    virtual ~SequenceTrack(); // 00417D28 v00
    virtual s32 parse(bool doesNoteOn) = 0; // v08
    void updateChannelParam(); // 00417200
    void setLowPassFreq(f32 freq); // 00416EF0
    void setSequenceData(void* baseAddress, s32 offset); // 00416EF8
    void setSilence(bool isSilent, s32 fadeTime); // 00416F08
    void setPanRange(f32 range); // 00416F9C
    void setBankIndex(u8 bankIndex); // 00416FA4
    void setTranspose(s8 transpose); // 00416FAC
    s32 parseNextTick(bool doesNoteOn); // 00416FB4
    void freeAllChannels(); // 004170E4
    s16* getVariable(s32 index); // 00417118
    void setSurroundPan(f32 pan); // 0041712C
    void pauseAllChannels(bool isPaused); // 00417134
    void setBiquadFilter(s8 type, f32 value); // 00417188
    void setTrackVariable(s32 index, s16 value); // 00417194
    void setVelocityRange(u8 range); // 004171A4
    void releaseAllChannels(s32 release); // 004171AC
    static void channelCallback(nw::snd::internal::driver::Channel* dropChannel, s32 status, nw::snd::internal::driver::SequenceTrack* track); // 00417598
    void updateChannelLength(); // 00417614
    void open(); // 00417690
    void close(); // 004176AC
    nw::snd::internal::driver::Channel* noteOn(u8 key, s32 velocity, s32 length, bool isTie); // 00417710
    void setPan(f32 pan); // 00417A30
    void setMute(s32 mute); // 00417A38
    void setPitch(f32 pitch); // 00417AFC
    void initParam(); // 00417B04
    void setVolume(f32 volume); // 00417C7C

    u8 mPlayerTrackNo; // 4
    bool mIsOpen; // 5
    u8 unk6[0x2];
    f32 mExtVolume; // 8
    f32 mExtPitch; // C
    f32 mExtPan; // 10
    f32 mExtSurroundPan; // 14
    f32 mPanRange; // 18
    u8* mBaseAddress; // 1C
    u8* mCurrentAddress; // 20
    bool mCompareFlag; // 24
    bool mIsNoteWait; // 25
    bool mIsTie; // 26
    bool mIsMonophonic; // 27
    nw::snd::internal::driver::SequenceCallStackEntry mCallStack[10]; // 28
    u8 mCallStackDepth; // 78
    bool mIsFrontBypass; // 79
    bool mIsMuted; // 7A
    bool mIsSilent; // 7B
    s32 mWait; // 7C
    bool mIsNoteFinishWait; // 80
    bool mIsPortamento; // 81
    bool mIsDamper; // 82
    u8 mBankIndex; // 83
    s32 mProgramNo; // 84
    f32 mSweepPitch; // 88
    nw::snd::internal::MoveValueU8 mVolume; // 8C
    nw::snd::internal::MoveValueU8 mVolume2; // 92
    nw::snd::internal::MoveValueS8 mPan; // 98
    nw::snd::internal::MoveValueS8 mSurroundPan; // 9E
    nw::snd::internal::MoveValueS8 mPitchBend; // A4
    u8 unkAA[0x2];
    nw::snd::internal::CurveLfoParam mLfoParams[4]; // AC
    LfoTarget mLfoTargets[4]; // EC
    u8 mVelocityRange; // F0
    u8 mBendRange; // F1
    s8 mInitPan; // F2
    u8 unkF3[0x1];
    s8 mTranspose; // F4
    u8 mPriority; // F5
    u8 mPortamentoKey; // F6
    u8 mPortamentoTime; // F7
    u8 mAttack; // F8
    u8 mDecay; // F9
    u8 mSustain; // FA
    u8 mRelease; // FB
    s16 mHold; // FC
    s8 mBiquadFilterType; // FE
    u8 mMainSend; // FF
    u8 mFxSends[2]; // 100
    u8 unk102[0x2];
    f32 mLowPassFreq; // 104
    f32 mBiquadFilterValue; // 108
    s16 mTrackVariables[16]; // 10C
    nw::snd::internal::driver::SequenceSoundPlayer* mPlayer; // 12C
    nw::snd::internal::driver::Channel* mChannelList; // 130
};
