#pragma once

#include "Actor/AreaLoad.hpp"
#include "Event/EventReceiver.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgrLoadDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ArchiveResource;
class Event;
class GameLoadArg;
class TaskCourse;
class TaskMainGame;
namespace sead { class Heap; }
namespace sead { class TaskBase; }
namespace sead { class TaskMgr; }

// Which course and stage the player is in, where to go next, and the tasks and heaps that hold them.
// 0x200 bytes, as far as is known
class StageMgr
{
public:
    static bool isScrolling(StageLocation* location); // 004EE86C
    static void createInstance(sead::Heap* heap); // 004EEFA0
    void exitCourse(); // 004EE5AC
    void prepareStage(); // 004EE8DC
    void prepareCourse(); // 004EECD4
    bool preload(StageLocation* location); // 004EF06C
    bool requestReload(FaderKind fader); // 004EF408
    bool requestChange(StageLocation* location, FaderKind fader, bool isWholeCourse); // 004EF418
    void switchToPreloaded(); // 004EF7EC
    bool requestCourseStart(FaderKind fader); // 004EFA7C
    bool requestLastEntrance(FaderKind fader); // 004EFAB0
    bool requestEscape(FaderKind fader); // 004EFAE4
    void update(); // 004EFB10
    void exitStage(); // 004EFCE8
    StageMgr* construct(); // 004EFE54
    void freeOldStage(); // 004EF004
    void initialize(sead::TaskMgr* taskMgr, TaskMainGame* scene); // 004EE6C8
    void onEventCalc(Event* event); // 004EF2E4
    void loadArchive(GameLoadArg* arg); // 004EF628
    static void exitScene(); // 004EFCA0
    void requestWarp(StageLocation* location); // 004EFAF4
    bool preloadArchive(StageLocation* location); // 004EF64C

    u32 mDisposer[4]; // 0
    TaskCourse* mCourseTask; // 10
    sead::TaskBase* mScene; // 14
    StageLocation mLocation; // 18
    StageLocation mLastEntrance; // 24
    StageLocation mEscapeLocation; // 30
    StageLocation mCourseStart; // 3C
    StageLocation mNextLocation; // 48
    StageLocation mRequestedLocation; // 54
    bool mIsStageLoading; // 60
    bool mIsCourseLoading; // 61
    bool mUsesStartLocation; // 62
    bool mIsPlayerArriving; // 63
    bool mIsChangeRequested; // 64
    bool mUpdatesActors; // 65
    u8 unk66[0x1];
    bool mFreesOtherHeap; // 67
    u16 mPreloadNum; // 68
    u16 mStageHeapIndex; // 6A
    sead::Heap* mStageHeaps[2]; // 6C
    sead::Heap* mCaptureHeap; // 74
    s32 mFrame; // 78
    s32 mCourseFrame; // 7C
    s32 mStageFrame; // 80
    s32 mLongPlayTimer; // 84
    u8 unk88[0x10];
    EventReceiver mEventReceiver; // 98
    ArchiveResource* mPreloadedArchive; // D4
    StageLocation mPreloadedLocation; // D8
    sead::FixedSafeString<256> mArchivePath; // E4
    StageMgrLoadDelegate mLoadDelegate; // 1F0
};
