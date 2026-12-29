#pragma once

#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class CollisionBody;
class Event;
class MojDoorBoss;
struct S_MojDoorBoss_4A0;
struct S_MojDoorBoss_4AC;

// 0x4 bytes, as far as is known
struct S_MojDoorBoss_4A0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojDoorBoss_4AC
{
    u8 unk0[0x4];
};

// The door to a dungeon's boss, opened with the big key.
// 0x4c0 bytes
class MojDoorBoss : public DoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorBoss, DoorBase);
    MojDoorBoss(ActorParam* param); // 001739B0
    ~MojDoorBoss(); // 00173EAC
    virtual void calc(); // 001738EC v1C
    virtual void onEventCalc(Event* event); // 001738BC v28
    virtual s32 getAction(ActionInfo* info); // 00523F30 v4C
    virtual s32 startAction(ActionInfo* info); // 0017381C v50

    u8 mOpenStep; // 498
    u8 unk499[0x3];
    CollisionBody* mOpenBody; // 49C
    Timer mOpenTimer; // 4A0
    Timer mEraseTimer; // 4AC
    s32 mDoorRoom; // 4B8
    bool mIsEventRequested; // 4BC
    u8 unk4BD[0x3];
};
