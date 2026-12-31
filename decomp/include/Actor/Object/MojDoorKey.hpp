#pragma once

#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MojDoorKeyStep.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class Event;
class MojDoorKey;
struct S_MojDoorKey_4A8;

// 0x4 bytes, as far as is known
struct S_MojDoorKey_4A8
{
    u8 unk0[0x4];
};

// Door that a small key opens; it disappears once the player is in another room.
// 0x4bc bytes
class MojDoorKey : public DoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorKey, DoorBase);
    MojDoorKey(ActorParam* param); // 00137458
    ~MojDoorKey(); // 00137AA8
    virtual void calc(); // 00137394 v1C
    virtual void onEventCalc(Event* event); // 00137354 v28
    virtual s32 getAction(ActionInfo* info); // 0051EC78 v4C
    virtual s32 startAction(ActionInfo* info); // 001372B4 v50

    MojDoorKeyStep mStep; // 498
    u8 unk499[0x3];
    Timer unk49C; // 49C
    Timer mVanishTimer; // 4A8
    s32 mDoorRoom; // 4B4
    bool mIsEventPending; // 4B8
    u8 unk4B9[0x3];
};
