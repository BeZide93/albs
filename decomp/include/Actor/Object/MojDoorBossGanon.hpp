#pragma once

#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class CameraEvent;
class CollisionBody;
class Event;
class MojDoorBossGanon;
struct S_MojDoorBossGanon_498;
struct S_MojDoorBossGanon_4D8;

// 0x4 bytes, as far as is known
struct S_MojDoorBossGanon_498
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojDoorBossGanon_4D8
{
    u8 unk0[0x4];
};

// The big door in Lorule Castle with four locks; each opens when its part of the castle is done.
// 0x4ec bytes
class MojDoorBossGanon : public DoorBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_UnlockKey = 1,
        cState_OpenDoor = 2,
        cState_Stay = 3,
    };

    SEAD_RTTI_OVERRIDE(MojDoorBossGanon, DoorBase);
    MojDoorBossGanon(ActorParam* param); // 0030372C
    ~MojDoorBossGanon(); // 00304244
    virtual void calc(); // 003034B4 v1C
    virtual void onEventCalc(Event* event); // 00303038 v28
    void enterWait(); // 00302CBC
    void createKeyAnimators(); // 003030CC
    void updateKeyAnims(); // 00303420
    void executeWait(); // 003035D4
    void enterUnlockKey(); // 003030C8
    void executeUnlockKey(); // 00302D8C
    void enterOpenDoor(); // 00302F6C
    void executeOpenDoor(); // 00302CC0
    void executeStay(); // 0030354C

    StateMachine<MojDoorBossGanon> mStateMachine; // 498
    Animator* mKeyAnimators[4]; // 4BC
    CameraEvent* mCameraEvent; // 4CC
    CollisionBody* mOpenBody; // 4D0
    u8 mUnlockedKey; // 4D4
    u8 unk4D5[0x3];
    Timer mEraseTimer; // 4D8
    s32 mDoorRoom; // 4E4
    bool mIsAllUnlocked; // 4E8
    bool mIsEventRequested; // 4E9
    u8 unk4EA[0x2];
};
