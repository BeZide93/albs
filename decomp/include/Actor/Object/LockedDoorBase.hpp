#pragma once

#include "Actor/Object/DoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class Event;
class LockedDoorBase;
class MessageEvent;
struct S_C_006CF60C_498;
struct S_C_006CF60C_4C4;
struct S_C_006CF60C_4C4_0;
class WaitEvent;

// 0x50 bytes, as far as is known
struct S_C_006CF60C_4C4_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x4 bytes, as far as is known
struct S_C_006CF60C_498
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CF60C_4C4
{
    S_C_006CF60C_4C4_0* unk0; // 0
};

// Base of the big doors that open and close with their flag; examining a closed one shows a message.
// 0x4d0 bytes, as far as is known
class LockedDoorBase : public DoorBase
{
public:
    enum State {
        cState_Open = 0,
        cState_OpenStay = 1,
        cState_Close = 2,
        cState_CloseStay = 3,
    };

    SEAD_RTTI_OVERRIDE(LockedDoorBase, DoorBase);
    LockedDoorBase(ActorParam* param); // 001BFE64
    ~LockedDoorBase(); // 001C0400
    virtual void calc(); // 001BFDB0 v1C
    virtual void onEventCalc(Event* event); // 001BFD34 v28
    virtual s32 getAction(ActionInfo* info); // 0052AD58 v4C
    virtual s32 startAction(ActionInfo* info); // 001BF980 v50
    void enterOpen(); // 001BF9DC
    void executeOpen(); // 001BFE3C
    void enterOpenStay(); // 001BFD30
    void executeOpenStay(); // 001BFA20
    void enterClose(); // 001BFC14
    void executeClose(); // 001BF9B4
    void enterCloseStay(); // 001BFDAC
    void executeCloseStay(); // 001BFB0C

    StateMachine<LockedDoorBase> mStateMachine; // 498
    sead::SafeString mMessageLabel; // 4BC
    MessageEvent* mMessageEvent; // 4C4
    WaitEvent* mWaitEvent; // 4C8
    bool mIsEventRequested; // 4CC
    bool mIsMessageRequested; // 4CD
    u8 unk4CE[0x2];
};

inline LockedDoorBase::~LockedDoorBase()
{

}
