#pragma once

#include "Actor/Npc/NpcGameKokkoStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// The keeper of the Cucco game: starts it at the level that is picked, and talks about the result when the player is back.
// 0x98c bytes
class NpcGameKokko : public NpcGameKokkoStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcGameKokko, NpcGameKokkoStateBase);
    NpcGameKokko(ActorParam* param); // 001CA830
    ~NpcGameKokko(); // 001CAC30
    virtual void onEventCalc(Event* event); // 001CA7D8 v28
    virtual bool updateTalkAction(s32 action); // 001CA638 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 001CA6D0 v58
    virtual void updateNpc(); // 001CA758 v90
    bool updateWait(bool looksAtPlayer); // 00615C50
    void enterWait(); // 00615FA4
    void executeWait(); // 0061654C
    void enterWalk(); // 00616044
    void executeWalk(); // 0061655C
    void enterEvent(); // 006161CC
    void executeEvent(); // 006158D0
    void enterEventEnd(); // 006163E0
    void executeEventEnd(); // 00615EEC
    void exitEventEnd(s32 next); // 006163DC
    void enterHide(); // 00615F58
    void executeHide(); // 00616548
    void exitHide(s32 next); // 00615F30

    u8 mTalkPhase; // 988
    u8 unk989; // 989
    u8 unk98A; // 98A
    bool mIsResultTalkDone; // 98B
};
