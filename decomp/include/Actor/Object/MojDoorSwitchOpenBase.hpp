#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class MojDoorSwitchOpenBase;
struct S_C_006E84A4_4C0;
struct S_C_006E84A4_4E4;

// 0x4 bytes, as far as is known
struct S_C_006E84A4_4C0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006E84A4_4E4
{
    u8 unk0[0x4];
};

// A door that a switch opens for good: once it is open, it is removed.
// 0x4f4 bytes, as far as is known
class MojDoorSwitchOpenBase : public SwitchDoorBase
{
public:
    enum State {
        cState_CloseStay = 0,
        cState_Open = 1,
    };

    SEAD_RTTI_OVERRIDE(MojDoorSwitchOpenBase, SwitchDoorBase);
    MojDoorSwitchOpenBase(ActorParam* param); // 003A4864
    ~MojDoorSwitchOpenBase(); // 003A4C0C
    virtual void calc(); // 003A47AC v1C
    virtual void onEventCalc(Event* event); // 003A477C v28
    void executeCloseStay(); // 003A4720
    void enterOpen(); // 003A4650
    void executeOpen(); // 003A4820

    StateMachine<MojDoorSwitchOpenBase> mStateMachine; // 4C0
    Timer mTimer; // 4E4
    bool mIsEventWanted; // 4F0
    u8 unk4F1[0x3];
};

inline MojDoorSwitchOpenBase::~MojDoorSwitchOpenBase()
{

}
