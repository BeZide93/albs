#pragma once

#include "Raw.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/StartInfo.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Fader;
class SoundHandle;
class SoundSource;
namespace nw { namespace snd { class SoundAmbientParam; } }
namespace nw { namespace snd { class SoundStartable; } }

// One sound that plays or waits to start, with everything that was set for it.
// 0x138 bytes, as far as is known
class SndObj
{
public:
    SndObj(); // 00109A64
    void setBaseSound(const sead::SafeString& name); // 001DF8F8
    bool isPlaying(s32 soundId); // 0052EF04
    void pause(s32 fadeFrames); // 001E01A8
    void resume(s32 fadeFrames); // 001E05CC
    u32 getSoundId(); // 0052F210
    void update(); // 001DFA10
    bool startNow(); // 001DFB30
    bool startIfReady(); // 001DFE4C
    void start(s32 delay); // 001E0040
    bool hold(nw::snd::SoundStartable* startable, s32 soundId); // 001E0090
    bool hold(nw::snd::SoundStartable* startable, s32 soundId, nw::snd::SoundHandle* handle); // 001E0098
    bool holdWithHandle(nw::snd::SoundStartable* startable, s32 soundId, nw::snd::SoundHandle* handle); // 001E0628
    bool prepare(nw::snd::SoundStartable* startable, s32 soundId); // 001E035C
    bool prepare(nw::snd::SoundStartable* startable, s32 soundId, nw::snd::SoundHandle* handle); // 001E0364
    bool prepare(nw::snd::SoundStartable* startable, const sead::SafeString& name); // 001E02B4
    bool prepareWithHandle(nw::snd::SoundStartable* startable, const sead::SafeString& name, nw::snd::SoundHandle* handle); // 001DF624
    void scaleStartVolume(f32 scale); // 001DFFA8
    void extendHold(s32 frames); // 001DFEE0
    void setVolume(s32 frames, f32 volume); // 001E0634
    void setPan(s32 frames, f32 pan); // 001E02FC
    void setSurroundPan(s32 frames, f32 surroundPan); // 001DF984
    void setLowPassFilterFrequency(s32 frames, f32 frequency); // 001DF5C4
    void setFxSendA(s32 frames, f32 send); // 001DF80C
    void setFxSendB(s32 frames, f32 send); // 001DF744
    void setMainSend(f32 send); // 001DF690
    void scaleVolume(f32 scale); // 001DF9E4
    nw::snd::SoundAmbientParam* getAmbientParam(); // 001E007C
    bool isActive(); // 0052EF6C
    void stop(s32 fadeFrames); // 00110DB8
    void stopAfter(s32 delay, s32 fadeFrames); // 001DFF3C
    void suspendStart(); // 001DF730
    bool resumeStart(); // 001DF8C4
    void reset(); // 001E01C4
    void applyPan(f32 pan); // 0048BCD8
    void applySurroundPan(f32 surroundPan); // 001DFEB4
    void applyLowPassFilterFrequency(f32 frequency); // 001DF678
    void applyFxSendA(f32 send); // 001DF968
    void applyFxSendB(f32 send); // 001DF7F0
    void setPitch(f32 pitch); // 001E05E8
    void setStartDelay(s32 frames); // 001DFF84
    void setFrontBypass(bool isBypassed); // 001DF950
    void setPanBySpeed(f32 pan, f32 speed); // 001DF6DC
    void setSurroundPanBySpeed(f32 surroundPan, f32 speed); // 001DFFC4
    void addPan(f32 pan); // 001DF7A4
    void setTempoRatio(f32 ratio); // 001DF86C
    void attachHandle(SoundHandle* handle); // 001DFE74
    void detachHandle(SoundHandle* handle); // 001DFECC
    void setPlayerId(u32 playerId); // 001E0018
    bool isNameContaining(const sead::SafeString& text); // 0052EF94

    sead::ListNode mListNode; // 0
    u8 unk8[0x18];
    nw::snd::SoundHandle mOwnHandle; // 20
    nw::snd::SoundHandle* mHandle; // 24
    SoundSource* mSource; // 28
    SoundHandle* mOwner; // 2C
    u8 mStartResult; // 30
    u8 unk31[0x3];
    nw::snd::StartInfo mStartInfo; // 34
    sead::PtrArray<Fader> mParamFaders; // 7C
    u8 unk88[0x58];
    s32 mSoundId; // E0
    s32 mBaseSoundId; // E4
    s32 mStartDelay; // E8
    s32 mBaseStartDelay; // EC
    s32 mGroupDelay; // F0
    s32 mStopDelay; // F4
    s32 mStopFadeFrames; // F8
    s32 mPlayFrames; // FC
    f32 mVolume; // 100
    f32 mAppliedVolume; // 104
    bool mIsStarted; // 108
    bool mIsWaiting; // 109
    bool mIsStartSuspended; // 10A
    bool mIsPrepared; // 10B
    bool mIsPaused; // 10C
    bool mIsHeld; // 10D
    bool mIsGroupHandled; // 10E
    u8 unk10F; // 10F
    bool mUsesOtherHandle; // 110
    bool mIsSoundIdChanged; // 111
    u8 unk112[0x2];
    nw::snd::SoundStartable* mStartable; // 114
    f32 mPitch; // 118
    f32 mPan; // 11C
    f32 mSurroundPan; // 120
    f32 mLowPassFilterFrequency; // 124
    f32 mMainSend; // 128
    f32 mFxSendA; // 12C
    f32 mFxSendB; // 130
    f32 mTempoRatio; // 134
};
