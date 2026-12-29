#pragma once

#include "Library/SndSequenceTrackParam.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace nw { namespace snd { namespace internal { class ExternalSoundPlayer; } } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }

// What every playing sound has: priority, fades, pause, volume, pitch and pan, and the links in the players' lists.
// 0x114 bytes, as far as is known
class nw::snd::internal::BasicSound
{
public:
    BasicSound(); // 0040E208
    virtual void* getRuntimeTypeInfo(); // 0056A100 v00
    virtual ~BasicSound() { mInitState = 3; } // v04
    virtual void initialize(); // 0040D440 v0C
    virtual void finalize(); // 0040E028 v10
    virtual bool isPrepared() = 0; // v14
    virtual bool isAttachedTempSpecialHandle() = 0; // v18
    virtual void detachTempSpecialHandle() = 0; // v1C
    virtual nw::snd::internal::driver::BasicSoundPlayer* getBasicSoundPlayer() = 0; // v20
    virtual void onUpdatePlayerPriority(); // 0040D9E0 v24
    virtual void updateMoveValue(); // 0040D8C8 v28
    virtual void onUpdateParam(); // 0040D808 v2C
    virtual void updateParam(); // 0040D65C v30
    bool isPause(); // 0056A120
    s32 getRemainingPauseFadeFrames(); // 0056A10C
    f32 getMoveVolume(); // 0056A138
    void setAutoStopCounter(s32 frames); // 0040D9C8
    void update(); // 0040DB4C
    void setPriority(u8 priority, s32 ambientPriority); // 0040D650
    void setAmbientInfo(nw::snd::internal::AmbientInfo* ambientInfo); // 0040D818
    void detachSoundActor(); // 0040D908
    void setInitialVolume(f32 volume); // 0040D914
    void setPlayerPriority(u8 priority); // 0040D970
    static s32 getAmbientPriority(nw::snd::internal::AmbientInfo* ambientInfo, u32 soundId); // 0040D9A0
    bool isAttachedGeneralHandle(); // 0040D9EC
    bool isAttachedTempGeneralHandle(); // 0040DA2C
    void detachTempGeneralHandle(); // 0040D9E4
    void detachExternalSoundPlayer(); // 0040DA20
    void detachGeneralHandle(); // 00407A1C
    void setPanMode(u8 panMode); // 00412C0C
    void setPanCurve(u8 panCurve); // 0040D5F4
    void setFrontBypass(bool isFrontBypass); // 0040D864
    void stop(s32 fadeFrames); // 001110BC
    void pause(bool flag, s32 fadeFrames); // 0040DA3C
    void setLowPassFilterFrequency(f32 frequency); // 0040D5E4
    void setMainSend(f32 mainSend); // 0040D5EC
    void start(); // 0040D80C
    void setSurroundPan(f32 surroundPan); // 0040D8C0
    void setPan(f32 pan); // 0040DB44
    void setPitch(f32 pitch); // 0040E1A8
    void setFxSend(s32 bus, f32 fxSend); // 0040E1B0
    void moveVolume(s32 frames, f32 volume); // 0040E1BC

    nw::snd::internal::PlayerHeap* mPlayerHeap; // 4
    nw::snd::SoundHandle* mGeneralHandle; // 8
    nw::snd::SoundHandle* mTempGeneralHandle; // C
    nw::snd::SoundPlayer* mSoundPlayer; // 10
    nw::snd::SoundActor* mSoundActor; // 14
    nw::snd::internal::ExternalSoundPlayer* mExternalSoundPlayer; // 18
    nw::snd::internal::AmbientInfo mAmbientInfo; // 1C
    nw::snd::SoundAmbientParam mAmbientParam; // 30
    f32 mActorVolume; // 58
    f32 mActorPitch; // 5C
    f32 mActorPan; // 60
    nw::snd::internal::MoveValue mFadeVolume; // 64
    nw::snd::internal::MoveValue mPauseFadeVolume; // 74
    nw::snd::internal::MoveValue mMuteFadeVolume; // 84
    bool mStartFlag; // 94
    bool mStartedFlag; // 95
    bool mAutoStopFlag; // 96
    bool mFadeOutFlag; // 97
    bool mPlayerAvailableFlag; // 98
    u8 mPriority; // 99
    s8 mBiquadFilterType; // 9A
    u8 mInitState; // 9B
    u8 mPlayerState; // 9C
    u8 mPauseState; // 9D
    u8 mMuteState; // 9E
    bool mUnpauseFlag; // 9F
    s32 mAutoStopCounter; // A0
    u32 mUpdateCounter; // A4
    u32 mPlayingCounter; // A8
    u32 mSoundId; // AC
    u32 mInstanceId; // B0
    nw::snd::internal::MoveValue mExtMoveVolume; // B4
    f32 mInitialVolume; // C4
    f32 mExtPan; // C8
    f32 mExtPitch; // CC
    f32 mLowPassFilterFrequency; // D0
    f32 mBiquadFilterValue; // D4
    f32 mMainSend; // D8
    f32 mFxSend[2]; // DC
    f32 mExtSurroundPan; // E4
    void* mUserParam; // E8
    u32 mUserParamSize; // EC
    void* mStopCallback; // F0
    nw::ut::internal::LinkListNode mPriorityLink; // F4
    nw::ut::internal::LinkListNode mSoundPlayerPlayLink; // FC
    nw::ut::internal::LinkListNode mSoundPlayerPriorityLink; // 104
    nw::ut::internal::LinkListNode mExternalSoundPlayerLink; // 10C
};
