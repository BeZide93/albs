#pragma once

#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/InteractDoorState.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class Event;
class MessageEvent;
class WaitEvent;

// The doors that the player opens by hand. A locked one only shows a message.
// 0x4ac bytes, as far as is known
class InteractDoorBase : public DoorBase
{
public:
    SEAD_RTTI_OVERRIDE(InteractDoorBase, DoorBase);
    InteractDoorBase(ActorParam* param); // 00305AF4
    ~InteractDoorBase(); // 00305BA0
    virtual void calc(); // 0030585C v1C
    virtual void onEventCalc(Event* event); // 003057E4 v28
    virtual s32 getAction(ActionInfo* info); // 0054A5E4 v4C
    virtual s32 startAction(ActionInfo* info); // 00305740 v50
    void open(); // 00305A48
    bool isLocked(); // 0054A588

    sead::SafeString mMessageLabel; // 498
    MessageEvent* mMessageEvent; // 4A0
    WaitEvent* mWaitEvent; // 4A4
    InteractDoorState mState; // 4A8
    bool mIsLockedByFlag; // 4A9
    bool mIsEventWanted; // 4AA
    bool mIsMessageWanted; // 4AB
};

inline InteractDoorBase::~InteractDoorBase()
{

}
