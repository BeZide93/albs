#pragma once

#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossDieStep.hpp"
#include "Actor/Boss/BossEventDelegate.hpp"
#include "Actor/Boss/BossEventStep.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Event/EventReceiver.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Actor;
class ActorBase;
class BossCameraDelegate;
class CameraEvent;
class EnemyBase;
class Event;
class WaitEvent;

// The event scenes of a boss: its entry, a change in the middle of the fight and its explosion when it dies.
// 0x100 bytes, as far as is known
class BossEvent
{
public:
    BossEvent(ActorBase* owner, bool watchesLife); // 0036C884
    virtual ~BossEvent(); // 0036CB64 v00
    void onEventCalc(Event* event); // 0036BA50
    void onWaitStart(); // 0036B9EC
    void setActorsActive(s32 actorId); // 0036C2B8
    void clearActorsActive(s32 actorId); // 0036C408
    bool update(); // 0036BE78
    void start(s32 startFrames, s32 endFrames, bool stopsEffects); // 0036C058
    void end(); // 0036B758
    void startDie(); // 0036C42C
    bool updateDie(); // 0036C45C
    void startEntry(s32 startFrames, s32 endFrames); // 0036BFD0
    bool updateEntry(); // 0036BE48
    void endEntry(); // 0036B708
    void shakeCamera(s32 kind); // 0036C09C
    static void startFight(); // 0036BA20
    void onWaitEnd(); // 0036B868
    void onDieCameraEnd(); // 0036B668
    void onCameraEnd(); // 0036B6E4
    void startCamera(); // 0036B76C
    void updateDelegateCamera(); // 0036C1E4
    void updateModelCamera(); // 0036C2DC
    bool requestCamera(); // 0036C0B0
    void addModelsToBox(sead::BoundBox3f* box, EnemyBase* enemy); // 0036BC6C

    Actor* mOwner; // 4
    EnemyBase* mEnemy; // 8
    CameraEvent* mCameraEvent; // C
    WaitEvent* mWaitEvent; // 10
    s32 mEventCameraParam; // 14
    s32 mDieCameraParam; // 18
    s32 mCameraParam; // 1C
    s32 mStartFrames; // 20
    s32 mEndFrames; // 24
    sead::Vector3f* mCameraTarget; // 28
    BossCameraDelegate* mCameraDelegate; // 2C
    sead::BoundBox3f mModelBox; // 30
    EventReceiver mEventReceiver; // 48
    BossEventDelegate mWaitStartDelegate; // 84
    BossEventDelegate mWaitEndDelegate; // 94
    BossEventDelegate mDieCameraEndDelegate; // A4
    BossEventDelegate mCameraEndDelegate; // B4
    Timer mExplosionTimer; // C4
    Timer mDieEndTimer; // D0
    Timer mCameraEndTimer; // DC
    s32 unkE8; // E8
    BossDieStep mDieStep; // EC
    BossEventStep mStep; // F0
    BossCameraMode mCameraMode; // F4
    u8 unkF5; // F5
    bool mIsEndDelayed; // F6
    bool mSkipsExplosion; // F7
    bool mStopsEffects; // F8
    bool mWatchesLife; // F9
    bool mCanInterrupt; // FA
    bool mIsPlayerStopped; // FB
    bool mHasCheckedEnemies; // FC
    u8 unkFD[0x3];
};
