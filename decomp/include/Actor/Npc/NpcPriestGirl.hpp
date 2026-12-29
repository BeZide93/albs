#pragma once

#include "Actor/Npc/NpcPriestGirlStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcParam;

// 0x98c bytes
class NpcPriestGirl : public NpcPriestGirlStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcPriestGirl, NpcPriestGirlStateBase);
    NpcPriestGirl(ActorParam* a1); // 002444CC
    ~NpcPriestGirl(); // 00244900
    virtual void onEventCalc(Event* event); // 002444B4 v28
    virtual bool updateTalkAction(s32 action); // 0024441C v54
    virtual void updateNpc(); // 00244434 v90
    bool updateWait(bool looksAtPlayer); // 0061B3D0
    void enterWait(); // 0061B724
    void executeWait(); // 0061BCCC
    void enterWalk(); // 0061B7C4
    void executeWalk(); // 0061BCDC
    void enterEvent(); // 0061B94C
    void executeEvent(); // 0061B050
    void enterEventEnd(); // 0061BB60
    void executeEventEnd(); // 0061B66C
    void exitEventEnd(s32 next); // 0061BB5C
    void enterHide(); // 0061B6D8
    void executeHide(); // 0061BCC8
    void exitHide(s32 next); // 0061B6B0

};

extern NpcParam sNpcPriestGirlParam;
