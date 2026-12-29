#pragma once

#include "Field/Course.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/BgmEvent.hpp"
#include "Sound/StageSoundKind.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class ActorBase;
class BgmMgr;
class EnemyShadowLink;
class EnvSoundMgr;
class EventSoundCommands;
class GameAudio3DMgr;
class GameAudioPlayer;
class GameAudioRenderer;
class LayoutWidget;
class MainCamera;
class SEPlayer;
class SndObj;
class SndObjPool;
class SoundGroup;
class SoundGroupMgr;
class SoundHandle;
class SoundMgr;
class SoundSource;
class SoundSourceMgr;
class SoundStartQueue;
class StageLocation;
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace snd { class Sound3DInfo; } }
namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { class SoundAmbientParam; } }
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { class StreamSoundInfo; } }
namespace sead { class Audio3DActorCtr; }
namespace sead { class AudioFxMgr; }
namespace sead { class AudioFxObject; }
namespace sead { class AudioResourceLoader; }
namespace sead { class AudioSystemArg; }
namespace sead { class Heap; }
namespace sead { class TaskCreateArg; }

// 0x84 bytes, as far as is known
class SoundMgr
{
public:
    SoundMgr(); // 00105DBC
    void playFootstep(f32 volume); // 004EB78C
    SoundSource* getFreeSource(Actor* actor); // 00297674
    void freeSource(SoundSource* source); // 00297574
    s32 getSoundId(const sead::SafeString& name); // 00587FCC
    s32 getSoundFlags(const sead::SafeString& name); // 00569834
    bool hasSound(const sead::SafeString& name); // 00588354
    bool hasSoundFlag(const sead::SafeString& name, s32 flag); // 005881C8
    bool hasSoundFlag(s32 soundId, s32 flag); // 00588224
    const char* getSoundName(s32 soundId); // 00588154
    bool isSoundPlaying(sead::SafeString* name); // 0058791C
    void pauseForHomeMenu(); // 004EA128
    void resumeAfterHomeMenu(); // 00294DD0
    static void createInstance(sead::Heap* heap); // 00103230
    void initialize(); // 004EC564
    void update(); // 004E9A08
    void updateAfterPlayer(); // 0025BF64
    SndObj* allocateSndObj(); // 002DEB34
    void freeSndObj(SndObj* sound); // 002DEAC8
    void addToStartQueue(SndObj* sound); // 00297948
    SoundGroup* findSoundGroup(s32 soundId); // 00379AEC
    SoundGroup* createSoundGroup(s32 soundId, SndObj* sound); // 00379B4C
    void addNewSound(SndObj* sound); // 004EB380
    bool isNewSound(s32 soundId); // 00588250
    s32 getSoundFlags(s32 soundId); // 00588174
    s32 getSoundStartInfo(s32 soundId); // 00588194
    s32 getPlayerId(s32 soundId); // 005883B0
    nw::snd::SoundPlayer* getSoundPlayer(s32 index); // 00588A64
    void attachFx(s32 bus, sead::AudioFxObject* fx, sead::Heap* heap); // 0048CD04
    void calculateAmbientParam(s32 soundId, SoundSource* source, nw::snd::SoundAmbientParam* param); // 004EA174
    nw::snd::SoundPlayer* getBgmSoundPlayer(); // 00409F64
    bool isBgmPlaying(const sead::SafeString& name); // 00540A70
    bool isBgmPlayingOrStarting(); // 00540980
    bool isBgmPlayingAnyOf(s32 flags); // 00540368
    bool isBgmInterrupted(); // 00540504
    void stopBgm(s32 fadeFrames); // 00297298
    void playBgm(const sead::SafeString& name, s32 delay); // 00259354
    void prepareBgm(const sead::SafeString& name); // 00297138
    void playBgmAfterEvent(sead::SafeString* name, s32 delay); // 004EBB28
    bool getLocationBgmName(sead::BufferedSafeString* outName); // 00539000
    void interruptBgm(const sead::SafeString& name); // 002944C4
    bool isWaitingForEventBgm(); // 004EC178
    void fadeBgmVolume(s32 frames, f32 volume); // 004EA9FC
    void runFlowSound(s32 kind, s32 param); // 0032178C
    void onStageStart(); // 004E9584
    void loadStage(StageLocation* location); // 004E9C00
    void loadCourse(StageLocation* location); // 004EA08C
    void onCourseExit(); // 004E977C
    void onSceneChange(); // 004EB6BC
    void onStageExit(); // 004EC784
    void unloadGroups(); // 004EB9F4
    void unloadGroupsFrom(s32 level); // 004EAC54
    void holdEnvSound(const sead::SafeString& name, SoundHandle* handle); // 004EC988
    void setFilter(s32 frames, f32 value); // 00297448
    void set3DFxSend(s32 frames, f32 value); // 004EC074
    void onStageSwitch(); // 002976F8
    void onStageChange(StageLocation* location); // 004EAD1C
    void onCourseChange(StageLocation* location); // 004EB254
    s32 getBgmPosition(const sead::SafeString& name); // 005403CC
    bool playSystemSE(const sead::SafeString& name, SoundHandle* handle); // 004EA104
    void updateFissureBgm(s32 frame); // 002964A4
    void stopSoundsForStageChange(); // 002DEFCC
    void enableAllSources(); // 004EA118
    void enableAllSources_00297534(); // 00297534
    void playThrowSound(Actor* actor, bool hasVoice); // 004EB418
    void playLiftSound(bool hasVoice); // 004EAF08
    bool playRandomVoice(const sead::SafeString& name, SoundHandle* handle); // 004EAF8C
    void playHitHeadSound(); // 004EB578
    void playLandingSound(); // 004EB5E8
    void playPlayerSE(const sead::SafeString& name, SoundHandle* outHandle); // 004E9BEC
    s32 playShadowLinkSE(const sead::SafeString& name, SoundHandle* outHandle); // 004EABB8
    void setCamera(MainCamera* camera); // 00149D90
    void setPlayer(ActorBase* player); // 0014A0E8
    void setGroundMaterial(s32 material); // 004EAA74
    void pauseBgmForFanfare(); // 00295F98
    void prepareBgm_004EA120(const sead::SafeString& name); // 004EA120
    void initializePlayers(); // 00296ACC
    void update_004E9A68(); // 004E9A68
    void setUpTaskArg(sead::TaskCreateArg* arg); // 00588054
    void initializeSoundActor(nw::snd::SoundActor* actor); // 00407880
    void initialize3DActor(sead::Audio3DActorCtr* actor); // 00588078
    void stopSE(s32 fadeFrames); // 00297618
    void playFanfare(const sead::SafeString& name); // 00296D00
    void onCourseEnter(); // 004E985C
    bool playSE(const sead::SafeString& name, SoundHandle* handle); // 00587F74
    bool isBgmPlaying(); // 00540304
    void setSourceFader(s32 frames, f32 value); // 00297474
    void pauseForMenu(); // 004EC738
    void resumeAfterMenu(); // 004EC62C
    void calcBgm(); // 004EA15C
    void updateStageBgm(bool isStageSwitch); // 004EA1E4
    bool playsDarkWorldIntro(StageLocation* location); // 0058843C
    void playLocationBgm(s32 fadeFrames, bool kind); // 004EC4FC
    void stopBgm(const sead::SafeString& name, s32 fadeFrames); // 00296B84
    bool isBgmPlayingOrPrepared(const sead::SafeString& name); // 00540848
    void setStageSoundVolume(s32 frames, f32 volume); // 004EBFFC
    bool isReadingRiddle(); // 00588268
    void setEnvFrontBypass(bool isBypassed); // 004EB350
    void playSwordSwing(); // 004EBA98
    void prepareLocationBgm(); // 004EC07C
    void stopSpecialBgm(); // 00293F34
    bool playLocationBgm_004EB908(s32 fadeFrames, bool kind); // 004EB908
    void restartLocationBgm(); // 004E9CD4
    void playShadowLinkHookShotReturn(); // 004EC324
    void playShadowLinkHookShotRelease(); // 004EC410
    void playPlayerSEAt(const sead::SafeString& name, sead::Vector3f* position); // 004EA9E4
    void playBgmNow(const sead::SafeString& name); // 004EC66C
    void playBardSong(); // 00294C5C
    void prepareBardSong(); // 00294F6C
    bool playSEById(s32 id, SoundHandle* handle); // 00587B7C
    void stopSE(const sead::SafeString& name, s32 delay, s32 fadeFrames); // 002DED58
    void enableAllSounds(); // 004EB178
    bool wasEnvSoundKind(StageSoundKind kind); // 00588398
    bool isEnvSoundKind(StageSoundKind kind); // 00588090
    void playHeartRecover(); // 0025B8FC
    void updateSwitchTimer(s32 framesLeft); // 0025B88C
    void playJumpSound(); // 004EAA98
    void endPlayerDown(); // 0029603C
    void startPlayerDown(); // 004E9C1C
    void setEnvSoundPan(f32 pan); // 004E99C8
    void setEnvSoundSurroundPan(f32 surroundPan); // 004EB36C
    void endScreenBasedSound(); // 004EAA3C
    bool addMaterialToName(const sead::SafeString& name); // 004EBC10
    void stopSound(const sead::SafeString& name, s32 fadeFrames); // 002DF0B0
    void playLargeLiftSound(s32 delay, bool hasVoice); // 004EAE58
    void playLargeThrowSound(Actor* actor, bool hasVoice); // 004EB388
    void playSheatheSE(); // 004EBA34
    bool readSound3DInfo(s32 soundId, nw::snd::Sound3DInfo* info); // 005697B8
    void setLocationBgmVolume(s32 frames, f32 volume); // 00294F4C
    void addKeptCourse(Course course); // 00259CBC
    void clearKeptCourses(); // 0025A64C
    void playEnvSound(const sead::SafeString& name, SoundHandle* handle); // 004E97BC
    bool isMissing(const sead::SafeString& name); // 005883F8
    bool isDataLoaded(const sead::SafeString& name); // 00587BA8
    bool loadData(const sead::SafeString& name); // 004EA028
    void saveHeapLevel(s32 level); // 004EADBC
    bool isBgmInterruptedBy(const sead::SafeString& name); // 00540448
    bool playSE(s32 soundId, SoundHandle* handle); // 00588AB4
    bool playLayoutSE(const sead::SafeString& name, LayoutWidget* widget, SoundHandle* handle, s32 playsPlainSound); // 005887F8
    bool playPanePositionSE(const sead::SafeString& name, LayoutWidget* widget, SoundHandle* handle); // 00587BE0
    f32 getPanePan(nw::lyt::Pane* pane); // 00588004
    bool holdSE(const sead::SafeString& name, SoundHandle* handle); // 00587B50
    bool isPlayerPaused(); // 005883E8
    void keepListenerBased(); // 004EAE34
    void playTalkSE(const sead::SafeString& name); // 0025B8E0
    bool playSEId(s32 soundId, SoundHandle* handle); // 00587FA0
    void prepareBossBgm(s32 fadeFrames); // 004EB4C8
    bool playSystemSound(const sead::SafeString& name, SoundHandle* handle); // 00588A88
    void endTalk(); // 004E9840
    void forcePlayBgmNow(const sead::SafeString& name); // 004EA0E0
    void startDoorBattleBgm(s32 kind); // 0029549C
    void endDoorBattleBgm(); // 00295B6C
    void playRiddleSound(s32 isShort); // 004EAB38
    bool readStreamSoundInfo(s32 soundId, nw::snd::StreamSoundInfo* out); // 00569A3C
    void setDemoBgmTrackVolume(s32 track, s32 frames, f32 volume); // 004EB8B8
    void endBattleRoom(); // 004EB194
    bool isBattleRoomEnded(); // 005406C4
    void addBgmFlag100(const sead::SafeString& name); // 00296784
    void keepBgmVolumeInTalk(); // 00296A38
    void runBgmEvent(BgmEvent event); // 002973C4
    void runCommand(s32 kind, s32 param); // 004EBA2C
    void setShadowLinkGroundMaterial(s32 material); // 004EB770
    void playShadowLinkFootstep(f32 speed); // 004EBEB0
    void playShadowLinkCut(); // 004EC0B8
    s32 playShadowLinkLandingSound(); // 004EBB58
    bool addShadowLinkMaterialToName(const sead::SafeString& name); // 004EC238
    void playSEAt(const sead::SafeString& name, sead::Vector3f* position); // 004E97FC
    void stopSound(s32 soundId, s32 fadeFrames); // 002DF174
    void stopForFileSelect(); // 004E9FBC
    void stopSndObjs(s32 fadeFrames); // 002DEEF8
    void updatePlayer(); // 004EBC08
    void stopStageBgm(); // 004EB4A4
    bool holdPanePositionSE(const sead::SafeString& name, LayoutWidget* widget, SoundHandle* handle); // 00587970
    bool playSEAtPane(const sead::SafeString& name, nw::lyt::Pane* pane, SoundHandle* handle); // 00587CE8
    s32 playShadowLinkSEAt(const sead::SafeString& name, sead::Vector3f* position); // 004EB658
    s32 playLocationBgmNow(bool kind); // 004EB524
    void onDemoSkip(); // 004EC660
    void startTalk(bool alwaysPlaysStart, s16 playsEnd); // 004EC690
    void endTalk_004EC8E8(); // 004EC8E8
    void stopDemoBgm(s32 fadeFrames); // 004E99DC
    void playDemoBgm(const sead::SafeString& name, s32 fadeFrames); // 004E9D3C
    void setTalkByAction(); // 004EBA20
    s32 playShadowLinkSE2(const sead::SafeString& name, SoundHandle* outHandle); // 004EA17C
    s32 playStepSound(const sead::SafeString& name, SoundHandle* outHandle, s32 isShadowLink, f32 volume); // 004EA868
    void restoreStageSoundVolume(f32 frames); // 004EB970
    s32 playWallFootstep(f32 volume); // 004EBD0C
    bool playSEAtPane(s32 soundId, nw::lyt::Pane* pane, SoundHandle* handle); // 00587EB4
    bool isPlayingAnyWith(const sead::SafeString& text); // 005471AC
    bool isSoundPlaying(s32 soundId); // 00547224
    bool holdSEAtWidget(s32 soundId, LayoutWidget* widget, SoundHandle* handle); // 00587A78
    bool playSEAtWidget(s32 soundId, LayoutWidget* widget, SoundHandle* handle); // 00587DDC
    nw::snd::SoundPlayer* getSecondSoundPlayer(); // 00588258

    u8 unk0[0x10];
    s32 mHeapLevels[4]; // 10
    GameAudioRenderer* mRenderer; // 20
    GameAudioPlayer* mPlayer; // 24
    sead::AudioSystemArg* mSystemArg; // 28
    sead::AudioResourceLoader* mResourceLoader; // 2C
    sead::AudioFxMgr* mFxMgr; // 30
    GameAudio3DMgr* m3DMgr; // 34
    SoundSourceMgr* mSourceMgr; // 38
    SndObjPool* mSndObjPool; // 3C
    SEPlayer* mSEPlayer; // 40
    SoundStartQueue* mStartQueue; // 44
    SoundGroupMgr* mGroupMgr; // 48
    BgmMgr* mBgmMgr; // 4C
    EnvSoundMgr* mEnvSoundMgr; // 50
    EventSoundCommands* mEventSoundCommands; // 54
    ActorBase* mPlayerActor; // 58
    EnemyShadowLink* mShadowLink; // 5C
    s32 mScreenBasedFlags; // 60
    s32 unk64; // 64
    s32 mFrame; // 68
    s32 unk6C; // 6C
    s32 mLastWallStepSound; // 70
    s16 mTalkStartSound; // 74
    s16 mTalkEndSound; // 76
    bool mIsInitialized; // 78
    bool mIsPaused; // 79
    bool mAreSndObjsPaused; // 7A
    bool mHasStageBgm; // 7B
    bool mIsTalkByAction; // 7C
    bool mWaitsForEventBgm; // 7D
    bool mIsDemoSkipped; // 7E
    bool mOnlyPreparesStageBgm; // 7F
    bool mPlaysSwordPutInSound; // 80
    bool mIsGoingToFileSelect; // 81
    bool mHasLeftStage; // 82
    u8 unk83; // 83
};

// The game's 128 sounds.
// 0x38 bytes, as far as is known
class SndObjPool
{
public:
    SndObjPool(); // 00107AF8
    void resumeAll(s32 fadeFrames); // 002DE9CC
    void pauseAll(s32 fadeFrames); // 002DEA2C
    void free(SndObj* sound); // 002DEAD0
    SndObj* allocate(); // 002DEB3C
    void extendHolds(s32 frames); // 002DED00
    void stop(s32 soundId, s32 fadeFrames); // 002DF17C
    bool isPlaying(s32 soundId); // 0054722C
    void update(); // 002DF220
    void stopAll(s32 fadeFrames); // 002DEBA0
    void stopForStage(s32 fadeFrames); // 002DEE24
    void stopForStageChange(s32 fadeFrames); // 002DEFD8
    void stopSE(s32 fadeFrames); // 002DEF00
    void stop(const sead::SafeString& name, s32 delay, s32 fadeFrames); // 002DED60
    void stop(const sead::SafeString& name, s32 fadeFrames); // 002DF0B8
    bool isPlayingAnyWith(const sead::SafeString& text); // 005471B4
    void stopForFileSelect(s32 fadeFrames); // 002DEC50

    sead::PtrArray<SndObj> mObjects; // 0
    u8 unkC[0x8];
    sead::OffsetListHead mFree; // 14
    sead::OffsetListHead mUsed; // 24
    bool mIsPaused; // 34
    u8 unk35[0x3];
};
