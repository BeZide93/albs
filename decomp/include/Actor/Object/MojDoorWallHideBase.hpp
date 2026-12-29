#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;

// A door that disappears for good when a flag is set; a player who is merged into it has to leave the wall first.
// 0x4f4 bytes
class MojDoorWallHideBase : public SwitchDoorBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_RejectWall = 1,
        cState_Open = 2,
        cState_OpenFocus = 3,
    };

    SEAD_RTTI_OVERRIDE(MojDoorWallHideBase, SwitchDoorBase);
    MojDoorWallHideBase(ActorParam* param); // 002C6868
    ~MojDoorWallHideBase(); // 002C6DA4
    virtual void calc(); // 002C66FC v1C
    virtual bool isInRange(); // 002C66D4 v34
    void enterWait(); // 002C6594
    void executeWait(); // 002C67B0
    void enterRejectWall(); // 002C6618
    void executeRejectWall(); // 002C65D0
    void enterOpen(); // 002C64D8
    void executeOpen(); // 002C6770
    void enterOpenFocus(); // 002C65F0
    void executeOpenFocus(); // 002C6598

    StateMachine<MojDoorWallHideBase> mStateMachine; // 4C0
    Timer mTimer; // 4E4
    u8 unk4F0; // 4F0
    u8 unk4F1[0x3];
};

inline MojDoorWallHideBase::~MojDoorWallHideBase()
{

}
