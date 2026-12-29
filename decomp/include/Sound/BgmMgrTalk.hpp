#pragma once

#include "Library/OffsetListConstruct.hpp"
#include "Raw.hpp"
#include "Sound/BgmEvent.hpp"
#include "Sound/BgmMgrDelegate.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/VolumeNode.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Bgm;
class Fader;
namespace nw { namespace snd { class SoundPlayer; } }

// Keeps the pieces of music: which play, which wait, which are ready.
// 0x1ac bytes, as far as is known
class BgmMgr
{
public:
    BgmMgr(); // 00107018
    bool pauseForHomeMenu(); // 00294EF0
    void resumeAfterHomeMenu(); // 00294DD8
    void update(); // 00294644
    void updateVolume(); // 00407F04
    Bgm* play(const sead::SafeString& name, s32 delay, bool waitsForInterruption, bool waitsForEvent); // 00294404
    Bgm* prepare(const sead::SafeString& name); // 00297140
    bool isPlaying(const sead::SafeString& name); // 00540A78
    void setTrackVolume(s32 trackMask, s32 frames, f32 volume); // 00294E80
    Bgm* findPrepared(s32 soundId); // 00540568
    Bgm* findPreparing(s32 soundId); // 005405D4
    void interrupt(s32 soundId); // 00294D18
    Bgm* playNow(s32 soundId, bool isInterrupting); // 00293DC0
    bool isPlaying(); // 0054030C
    bool isPlayingOrStarting(); // 00540988
    bool isInterrupted(); // 0054050C
    bool isPlayingAnyOf(s32 flags); // 00540370
    bool isPlaying(s32 soundId); // 00540288
    bool isInterruptedBy(s32 soundId); // 00540488
    bool stop(s32 flags, s32 soundId, s32 fadeFrames, bool isInterruptionKept); // 00296D70
    void stopPlaying(s32 soundId, s32 fadeFrames, bool isOnlyInterruption); // 00295D34
    void stop(s32 fadeFrames); // 002972A0
    void stopAll(s32 fadeFrames); // 00296BD0
    void cancelPrepared(s32 flags); // 00295E40
    void interrupt(const sead::SafeString& name); // 002944CC
    void fadeVolume(s32 frames, f32 volume); // 0010C7E0
    void freePrepared(); // 00294B24
    void freeWaiting(); // 0029450C
    s32 getBgmPosition(const sead::SafeString& name); // 005403D4
    void updateFissureBgm(s32 frame); // 002964B8
    void stopForStage(s32 fadeFrames); // 00296190
    void pauseForFanfare(); // 00295FA0
    void restorePauses(); // 00294E2C
    void initialize(); // 00296AF0
    Bgm* playNow(const sead::SafeString& name); // 00296D28
    void calc(); // 00293F60
    bool isAnyPlaying(); // 00540AE8
    bool isAnyPlayingOrStarting(); // 00540784
    void reset(s32 fadeFrames); // 00296C48
    void resetFilters(); // 0029536C
    void stop(const sead::SafeString& name, s32 fadeFrames); // 00296B8C
    bool isPlayingOrPrepared(const sead::SafeString& name); // 00540850
    void resumeAll(s32 fadeFrames); // 002972C0
    void startAfterBattleRoom(); // 0029669C
    void playBardSong(); // 00294C64
    void prepareBardSong(); // 00294F74
    void restoreAfterMenu(); // 00297318
    void lowerForMenu(); // 002973E8
    void playPlayerDown(); // 002959E4
    void playPlayerDownResurge(); // 002963D0
    void endPlayerDown(); // 00296044
    void lowerForTalk(); // 0029733C
    void restoreAfterTalk(); // 0029740C
    void setLocationVolume(s32 frames, f32 volume); // 00294F54
    bool isInterruptedBy(const sead::SafeString& name); // 00540450
    Bgm* playNow_00293D10(const sead::SafeString& name); // 00293D10
    void pausePlaying(s32 fadeFrames); // 00296BF0
    void resetVolumeInTalk(); // 00293D4C
    void endIndoorVolume(s32 frames); // 00293CF0
    void startIndoorVolume(s32 frames); // 00293DA0
    void executeNormal(); // 00293F30
    void stopInterrupted(s32 flags, s32 fadeFrames); // 00293F44
    void startDoorBattle(s32 kind); // 002954A4
    void endDoorBattle(); // 00295B74
    void lowerForRiddle(); // 00295A8C
    void executePlayerDown(); // 00295ABC
    void stopFlag10000(); // 00296098
    void startKinStaAbsorb(); // 002960B4
    bool isPlayingNameWith(const sead::SafeString& part); // 00540654
    void executePlayerDownResurge(); // 00296434
    void endBattleRoom(); // 00296170
    bool isBattleRoomEnded(); // 005406CC
    void addFlag100(const sead::SafeString& name); // 0029678C
    void keepVolumeInTalk(); // 00296A40
    void startMediumGanon2ndNextStep(); // 0029699C
    void changeMediumGanon2ndEventTrack(); // 002968E0
    void startMediumGanon2ndEventNextStep(); // 00296844
    void runEvent(BgmEvent event); // 002973CC

    sead::PtrArray<Bgm> mBgms; // 0
    u8 unkC[0x8];
    sead::OffsetListHead mPlaying; // 14
    sead::OffsetListHead mPreparing; // 24
    sead::OffsetListHead mPrepared; // 34
    sead::OffsetListHead mStopping; // 44
    sead::OffsetListHead mFree; // 54
    nw::snd::SoundActor mSoundActor; // 64
    nw::snd::SoundPlayer* mSoundPlayer; // BC
    s32 unkC0; // C0
    StateMachine<BgmMgr> mStateMachine; // C4
    BgmMgrDelegate mEventDelegates[4]; // E8
    u32 mFlags; // 128
    VolumeNode mVolume; // 12C
    sead::PtrArray<VolumeNode> mVolumeNodes; // 164
    u8 unk170[0x8];
    sead::PtrArray<Fader> mVolumeFaders; // 178
    u8 unk184[0x8];
    s32 mLastBardSong; // 18C
    s32 mBardSong; // 190
    s32 mBardFanfareL; // 194
    s32 mBardFanfareD; // 198
    u16 mBardSongIndex; // 19C
    u16 mBardSongCount; // 19E
    u32 mPlayedBardSongs; // 1A0
    bool mCanStart; // 1A4
    bool mIsPlayerDownEnding; // 1A5
    bool mHasPlayedBardSong; // 1A6
    u8 unk1A7[0x1];
    s32 mBattleRoomEndTimer; // 1A8
};
