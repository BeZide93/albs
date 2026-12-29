#pragma once

#include "Library/Sound/MoveValueU8.hpp"
#include "Library/Sound/SequenceSoundPlayer_44.hpp"
#include "Library/Sound/SequenceSoundPlayer_50.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SequenceNoteOnCallback; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrackAllocator; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class NoteOnInfo; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundFileSet; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundLoader; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundLoaderManager; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrack; } } } }

// 0x1b0 bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundPlayer : public nw::snd::internal::driver::BasicSoundPlayer, public nw::snd::internal::driver::SequenceSoundPlayer_44, public nw::snd::internal::driver::SequenceSoundPlayer_50
{
public:
    SequenceSoundPlayer(); // 0041C6E8
    ~SequenceSoundPlayer(); // 0041C7DC
    virtual void initialize(); // 0041B590 v08
    virtual void finalize(); // 0041C414 v0C
    virtual void start(); // 0041BF44 v10
    virtual void stop(); // 0041B8B0 v14
    virtual void pause(bool isPaused); // 0041BE38 v18
    virtual void invalidateData(void* start, void* end); // v1C
    virtual void channelCallback(nw::snd::internal::driver::Channel* channel); // 0041BA24 v20
    virtual void onUpdateFrame(); // v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    void finishPlayer(); // 0041B8B4
    void updateTick(); // 0041B66C
    void requestLoad(nw::snd::internal::driver::SequenceSoundStartInfo* startInfo, nw::snd::internal::driver::SequenceSoundLoadInfo* loadInfo); // 0041B844
    void setTrackPan(u32 trackFlags, f32 pan); // 0041B898
    void setTrackMute(u32 trackFlags, s32 mute); // 0041B930
    void setTrackPitch(u32 trackFlags, f32 pitch); // 0041B9B4
    nw::snd::internal::driver::SequenceTrack* getPlayerTrack(s32 trackNo); // 0041B9CC
    s16* getVariable(s32 index); // 0041B9E0
    void setTrackVolume(u32 trackFlags, f32 volume); // 0041BA0C
    void setTrackLowPassFreq(u32 trackFlags, f32 freq); // 0041BA28
    void setTrackSilence(u32 trackFlags, bool isSilent, s32 fadeTime); // 0041BA40
    void setLocalVariable(s32 index, s16 value); // 0041BAC8
    void setTrackPanRange(u32 trackFlags, f32 range); // 0041BAD4
    bool setTrackBankIndex(u32 trackFlags, s32 bankIndex); // 0041BB00
    void setTrackTranspose(u32 trackFlags, s8 transpose); // 0041BB9C
    void setTrackSurroundPan(u32 trackFlags, f32 pan); // 0041BC20
    void setTrackBiquadFilter(u32 trackFlags, s32 type, f32 value); // 0041BC38
    void setTrackVelocityRange(u32 trackFlags, u8 range); // 0041BCC8
    void setUserProcCallback(void* callback, void* arg); // 0041BD78
    void callUserProc(u16 procId, nw::snd::internal::driver::SequenceTrack* track); // 0041BD84
    void skip(s32 offsetType, s32 offset); // 0041BDF4
    void setup(nw::snd::internal::driver::SequenceSoundSetupArg* arg); // 0041BE78
    nw::snd::internal::driver::Channel* noteOn(s32 bankIndex, nw::snd::internal::driver::NoteOnInfo* info); // 0041BF50
    void update(); // 0041BF88
    void prepare(nw::snd::internal::driver::SequenceSoundFileSet* fileSet); // 0041C320
    void skipTick(); // 0041C4F8
    void setTrackParam(u32 trackFlags, s32 setterFunction, s32 setterThisAdjustment, f32 value); // 0067F858

    nw::ut::internal::LinkListNode mPlayerCallbackLink; // 54
    bool mIsReleasePriorityFix; // 5C
    u8 unk5D[0x3];
    f32 mPanRange; // 60
    f32 mTempoRatio; // 64
    f32 mTickFraction; // 68
    s32 mSkipTickCounter; // 6C
    f32 mSkipTimeCounter; // 70
    u8 mPriority; // 74
    u8 mTimebase; // 75
    u16 mTempo; // 76
    nw::snd::internal::MoveValueU8 mSequenceVolume; // 78
    u8 unk7E[0x2];
    nw::snd::internal::SequenceNoteOnCallback* mNoteOnCallback; // 80
    nw::snd::internal::driver::MmlSequenceTrackAllocator* mTrackAllocator; // 84
    void* mUserProcCallback; // 88
    void* mUserProcCallbackArg; // 8C
    nw::snd::internal::driver::SequenceTrack* mTracks[16]; // 90
    s16 mLocalVariables[16]; // D0
    u32 mTickCounter; // F0
    nw::snd::internal::WaveArchiveFileReader mWaveArchiveReaders[4]; // F4
    nw::snd::internal::BankFileReader mBankReaders[4]; // 134
    u8 mPrepareState; // 164
    bool mIsInitialized; // 165
    bool mIsCallbackRegistered; // 166
    u8 unk167[0x1];
    nw::snd::internal::driver::SequenceSoundStartInfo mStartInfo; // 168
    nw::snd::internal::driver::SequenceSoundLoaderManager* mLoaderManager; // 174
    nw::snd::internal::driver::SequenceSoundLoader* mLoader; // 178
    nw::snd::internal::driver::SequenceSoundLoadInfo mLoadInfo; // 17C
};
