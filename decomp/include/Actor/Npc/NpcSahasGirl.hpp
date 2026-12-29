#pragma once

#include "Actor/Npc/NpcSahasGirlStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// 0x994 bytes
class NpcSahasGirl : public NpcSahasGirlStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcSahasGirl, NpcSahasGirlStateBase);
    NpcSahasGirl(ActorParam* param); // 001CC3F8
    ~NpcSahasGirl(); // 001CC900
    virtual void init(); // 004BC604 v14
    virtual void onEventCalc(Event* event); // 001CC3E0 v28
    virtual bool updateTalkAction(s32 action); // 001CC250 v54
    virtual void updateNpc(); // 001CC268 v90
    bool updateWait(bool looksAtPlayer); // 00618814
    void enterWait(); // 00618B68
    void executeWait(); // 00619110
    void enterWalk(); // 00618C08
    void executeWalk(); // 00619120
    void enterEvent(); // 00618D90
    void executeEvent(); // 00618494
    void enterEventEnd(); // 00618FA4
    void executeEventEnd(); // 00618AB0
    void exitEventEnd(s32 next); // 00618FA0
    void enterHide(); // 00618B1C
    void executeHide(); // 0061910C
    void exitHide(s32 next); // 00618AF4

    f32 mTargetY; // 98C
    u8 mKind; // 990
    bool mPlaysBindSound; // 991
    u8 unk992[0x2];
};
