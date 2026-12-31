#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class Event;
class MojEyeStand;
struct S_MojEyeStand_418;
struct S_MojEyeStand_440;
class WaitEvent;

// 0x4 bytes, as far as is known
struct S_MojEyeStand_418
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojEyeStand_440
{
    u8 unk0[0x4];
};

// Stand that unlocks something once an eyeball lies on it.
// 0x454 bytes
class MojEyeStand : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Unlock = 1,
        cState_Unlocked = 2,
    };

    SEAD_RTTI_OVERRIDE(MojEyeStand, Actor);
    MojEyeStand(ActorParam* param); // 00174264
    ~MojEyeStand(); // 001747E0
    virtual void calc(); // 001740FC v1C
    virtual void onEventCalc(Event* event); // 001740CC v28
    void executeUnlock(); // 00173ED4
    void enterWait(); // 00173FB8
    void executeUnlocked(); // 00173FBC
    void exitUnlock(s32 next); // 00173FEC
    void enterUnlock(); // 00173FF0
    void createCollisionBody(); // 0017401C
    void enterUnlocked(); // 001740C8
    void executeWait(); // 00174260
    bool unlock(); // 00173F4C
    bool setUnlocked(); // 00173FC0

    CollisionBody* mCollisionBody; // 40C
    ActorModel* mModel; // 410
    ActorModel* mEyeBallModel; // 414
    StateMachine<MojEyeStand> mStateMachine; // 418
    WaitEvent* mUnlockEvent; // 43C
    Timer mUnlockTimer; // 440
    u8 unk44C[0x4];
    bool mIsEventPending; // 450
    u8 unk451[0x3];
};

f32 getEyeBallHeight(); // 0013D85C
