#pragma once

#include "Raw.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Bgm;
class BgmMgr;
struct S_00537E40_C;
namespace nw { namespace snd { class SoundActor; } }

// One piece of music. Its flags come from its name: 1 field, 4 battle room, 8 battle room done, 0x10 boss, 0x20 boss defeated, 0x40 bard.
// 0x70 bytes, as far as is known
class Bgm
{
public:
    Bgm(BgmMgr* mgr); // 00109E58
    bool pauseForHomeMenu(); // 00258204
    void reset(); // 00109DE4
    void setUp(s32 soundId); // 0025716C
    void onStart(s32 soundId); // 00257528
    void update(); // 00257EA0
    void setTrackVolume(s32 trackMask, s32 frames, f32 volume); // 00258038
    void prepareNext(nw::snd::SoundActor* soundActor); // 00258244
    bool countDown(); // 0025828C
    bool prepare(nw::snd::SoundActor* soundActor, s32 soundId, s32 startOffset); // 00258F5C
    bool prepare(nw::snd::SoundActor* soundActor, const sead::SafeString& name, s32 startOffset); // 00258E74
    bool play(nw::snd::SoundActor* soundActor, s32 soundId); // 00258CF4
    void start(s32 delay); // 00258520
    void stop(s32 fadeFrames); // 00258CA8
    void pause(s32 fadeFrames); // 00258CCC
    bool isPlaying(s32 soundId); // 00537E04
    void enterKinSta(); // 0025825C
    void executeNormal(); // 00257A3C
    void executeBardSong(); // 00257A68
    void enterDemoFrameCheck(); // 00258998
    void enterStaffCredit(); // 00258830
    void executeStaffCredit(); // 002583E4
    void enterRace(); // 00257E5C
    void executeRace(); // 0025915C
    void executeKinSta(); // 00257A38
    void enterEventZora(); // 00258778
    void executeEventZora(); // 0025808C
    void executeDungionCastle(); // 002585A0
    void executeEventTriforce(); // 0025862C
    void enterBossMediumGanon2nd(); // 00258B2C
    void executeBossMediumGanon2nd(); // 00258890
    void enterBossMediumGanon2ndEvent(); // 00258C68
    void executeBossMediumGanon2ndEvent(); // 00258B6C
    void executeDemoFrameCheck(); // 002587A8
    bool isStarting(); // 00537D70
    void resumeAfterInterruption(s32 fadeFrames); // 002581CC
    void setNext(const sead::SafeString& name, s32 startOffset); // 00257FC4
    s32 getPlaySamplePosition(); // 002583A0
    void resumeWhenInSync(s32 samplePosition, bool resumesWhenLate); // 002589F8
    void pauseForInterruption(s32 fadeFrames); // 00257A40
    bool isPlaying(const sead::SafeString& name); // 00537DB4
    void restorePause(); // 00257F98
    void setSurroundPan(f32 pan); // 00258ED4
    void resetSurroundPan(); // 00259118
    void resume(s32 fadeFrames); // 00258F24
    void resumeAfterHomeMenu(); // 00257F48
    void setPitch(f32 pitch); // 002590C4
    void setVolume(s32 frames, f32 volume); // 0048BD24
    bool isPlayingNameWith(const sead::SafeString& part); // 00537E40

    sead::ListNode mListNode; // 0
    BgmMgr* mMgr; // 8
    nw::snd::SoundHandle mHandle; // C
    u8 mStartResult; // 10
    u8 unk11[0x3];
    StateMachine<Bgm> mStateMachine; // 14
    s32 mFlags; // 38
    s32 mStep; // 3C
    s32 mNextSoundId; // 40
    s32 mStartDelay; // 44
    s32 mStartOffset; // 48
    s32 mPlayFrames; // 4C
    u32 mLoopCheckPosition; // 50
    s32 mSyncStartFrame; // 54
    u32 mLastPosition; // 58
    s32 mSyncWaitFrames; // 5C
    u16 mTrackMask; // 60
    u16 mSampleRate; // 62
    bool mIsStarted; // 64
    bool mIsPaused; // 65
    bool mIsPausedForInterruption; // 66
    bool mIsPausedForSync; // 67
    bool mWaitsForInterruption; // 68
    bool mWaitsForEvent; // 69
    bool mIsInterrupting; // 6A
    bool mIsLoop; // 6B
    bool mKeepsVolumeInTalk; // 6C
    u8 unk6D[0x3];
};

// 0xb0 bytes, as far as is known
struct S_00537E40_C
{
    u8 unk0[0xac];
    sead::SafeString* unkAC; // AC
};

extern const char* sLocationBgmBossMediumGanon;
extern const char* sLocationBgmBossMediumGanon2nd;
