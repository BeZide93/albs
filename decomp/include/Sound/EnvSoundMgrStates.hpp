#pragma once

#include "Actor/AreaLoad.hpp"
#include "Field/Course.hpp"
#include "Raw.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/StageSoundKind.hpp"
#include "System/BitFlag32.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

namespace sead { class AudioFxObject; }
namespace sead { class DelayParamDsp; }
namespace sead { class Heap; }
namespace sead { class ReverbParamDsp; }

// Plays the sounds of the surroundings, like the wind on a tower or a waterfall; there is a state for each kind of place, and it changes the music, the filter and the echo with it.
// 0xdc bytes, as far as is known
class EnvSoundMgr
{
public:
    EnvSoundMgr(); // 00106714
    void executeHolyPlace(); // 00259800
    void executeWaterFall(); // 00259850
    bool getBgmName(sead::BufferedSafeString* out, StageLocation* location, bool isRaceIncluded); // 005382AC
    bool getLocationBgmName(sead::BufferedSafeString* outName, bool isRaceIncluded); // 0053900C
    void update(); // 0025AF44
    void initialize(); // 0025B324
    void createFx(); // 0025B1B4
    void updateLocation(); // 002591B4
    void loadGroups(StageLocation* location); // 0025954C
    void startStage(); // 00259938
    void endStage(); // 0025B398
    f32 getFilterValue(); // 005380E0
    f32 getFxSend(); // 005381B4
    bool loadGroup(const sead::SafeString& name, s32 level); // 0025B57C
    void loadGroupsImpl(StageLocation* location); // 00259550
    void onCourseEnter(); // 00259304
    void onCourseExit(); // 00259214
    bool isBgmOfLocation(const sead::SafeString& name); // 00538F00
    bool wasInDemoStage(); // 0053819C
    bool wasIndoors(); // 00538274
    bool keepsBgm(); // 00538FEC
    bool keepsBgmAt(StageLocation* location); // 00537F54
    void clearKeptCourses(); // 0025A654
    void onStageStart(bool isStageSwitch); // 0025AA50
    void updateLocation(bool isStageSwitch); // 002599A4
    void executeVolcano(); // 00259388
    void executeMountain(); // 00259460
    void executeZoraSpring(); // 00259C6C
    void executeNormal(); // 00259350
    void executeDemo(); // 0025B614
    void executeExit(); // 0025B618
    void executeDungeonEast(); // 00259D28
    void executeDungeonHera(); // 00259E44
    void executeDungeonWind(); // 0025A258
    void executeDungeonCastle(); // 0025A668
    void executeCastleHyrule(); // 0025A4B0
    void executeWalkwayHyrule(); // 0025A878
    void executeWalkwayLowrule(); // 0025AC00
    void executeForestSword(); // 0025A374
    void enterForestSwordEpilogue(); // 0025AEE8
    void executeForestSwordEpilogue(); // 0025AE88
    void exitForestSwordEpilogue(s32 next); // 0025AE8C
    void executeWaterFallPre(); // 0025A56C
    void executeUnderBridge(); // 0025A460
    void addKeptCourse(Course course); // 00259CC4
    bool getBossBgmName(sead::BufferedSafeString* outName); // 00539024
    void onBgmPlayed(); // 00259384
    bool keepsBgm(StageLocation* location); // 00537F50
    bool isIndoors(StageLocation* location); // 0053918C

    StateMachine<EnvSoundMgr> mStateMachine; // 0
    StageLocation mLocation; // 24
    StageLocation mPrevLocation; // 30
    StageSoundKind mKind; // 3C
    StageSoundKind mPrevKind; // 40
    s32 mRoomKind; // 44
    s32 mPrevRoomKind; // 48
    s32 mFloor; // 4C
    s32 mPrevFloor; // 50
    s32 mIsForestSoundPlaying; // 54
    sead::BitFlag32 mKeptCourses[3]; // 58
    sead::Heap* mFxHeap; // 64
    sead::AudioFxObject* mReverb; // 68
    sead::ReverbParamDsp* mReverbParam; // 6C
    sead::AudioFxObject* mDelay; // 70
    sead::DelayParamDsp* mDelayParam; // 74
    SoundHandle mSound; // 78
    bool mIsInitialized; // D8
    bool mIsOutdoors; // D9
    bool mIsOutdoorsChanged; // DA
    bool mIsFrontBypassed; // DB
};

extern const char* sLocationBgmFieldLightMasterIntro;
extern const char* sLocationBgmDungeonCastle;
extern const char* sLocationBgmBoss;
