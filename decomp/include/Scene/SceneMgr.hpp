#pragma once

#include "Actor/AreaLoad.hpp"
#include "Library/AssertEventSlot.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneKind.hpp"
#include "System/TaskDelegateSlot.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

class AppFramework;
class BackgroundLoadThread;
class GameCoinThread;
class SaveThread;
namespace sead { class Heap; }
namespace sead { class TaskBase; }
namespace sead { class TaskClassId; }
namespace sead { class TaskMgr; }

// Starts the root tasks of the game (file select, main game, staff roll) one after the other, and says what is cleared on the screens.
// 0x1144 bytes, as far as is known
class SceneMgr
{
public:
    SceneMgr(); // 0014AE80
    static void createInstance(sead::Heap* heap); // 0014A834
    void setVSyncsPerFrame(u8 num); // 0014A70C
    void setStereoDisplay(bool isOn); // 0014A814
    void setCanSkipBottom(bool canSkip); // 0014A980
    void onStageEnter(); // 0014A98C
    void setClearing(bool isOn); // 0014A998
    void onSceneCreated(sead::TaskBase* scene); // 0014A9B4
    void saveAndRequestFileSelect(); // 0014A9C8
    bool requestScene(const sead::TaskClassId& scene, FaderKind fader); // 0014AA1C
    bool requestFileSelect(); // 0014ABEC
    void onStageExit(); // 0014AC1C
    void setBottomClearing(bool isOn); // 0014AC28
    void update(); // 0014AC44
    void setPaused(bool isPaused); // 0014AE1C
    void createThreads(TaskRoot* rootTask); // 0014A728
    void initialize(TaskRoot* rootTask, sead::TaskMgr* taskMgr, AppFramework* framework); // 0014A6A4
    void startFirstScene(); // 0014ADB4
    bool isClearing(); // 00520B84
    void onAssert(); // 0014A830

    u32 mDisposer[4]; // 0
    s32 mFrame; // 10
    TaskRoot* mRootTask; // 14
    sead::TaskMgr* mTaskMgr; // 18
    AppFramework* mFramework; // 1C
    u8 mVSyncsPerFrame; // 20
    bool mIsStereoDisplay; // 21
    bool mIsPaused; // 22
    bool mIsJustUnpaused; // 23
    bool mIsStageChanging; // 24
    SceneKind mSceneKind; // 25
    u8 unk26[0x2];
    sead::TaskBase* mScene; // 28
    ConsoleSettings mSettings; // 2C
    sead::TaskDelegateSlot mSceneCreatedSlot; // 10B0
    sead::AssertEventSlot mAssertSlot; // 10EC
    BackgroundLoadThread* mLoadThread; // 1128
    SaveThread* mSaveThread; // 112C
    GameCoinThread* mGameCoinThread; // 1130
    void* mProfanityFilterWork; // 1134
    StageLocation mStartLocation; // 1138
};
