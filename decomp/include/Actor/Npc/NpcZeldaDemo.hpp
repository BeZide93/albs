#pragma once

#include "Actor/Npc/NpcZeldaDemoStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x98c bytes
class NpcZeldaDemo : public NpcZeldaDemoStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcZeldaDemo, NpcZeldaDemoStateBase);
    NpcZeldaDemo(ActorParam* param); // 001CCA48
    ~NpcZeldaDemo(); // 001CCE3C
    virtual void updateNpc(); // 001CC97C v90
    void enterWait(); // 006199FC
    void executeWait(); // 00619FA4
    void enterWalk(); // 00619A9C
    void executeWalk(); // 00619FB4
    void enterEvent(); // 00619C24
    void executeEvent(); // 00619328
    void enterEventEnd(); // 00619E38
    void executeEventEnd(); // 00619944
    void exitEventEnd(s32 next); // 00619E34
    void enterHide(); // 006199B0
    void executeHide(); // 00619FA0
    void exitHide(s32 next); // 00619988
    bool updateWait(bool looksAtPlayer); // 006196A8

};
