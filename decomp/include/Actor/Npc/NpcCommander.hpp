#pragma once

#include "Actor/Npc/NpcCommanderStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x98c bytes
class NpcCommander : public NpcCommanderStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcCommander, NpcCommanderStateBase);
    NpcCommander(ActorParam* param); // 001CA158
    ~NpcCommander(); // 001CA5B0
    virtual bool updateTalkAction(s32 action); // 001CA060 v54
    virtual void updateNpc(); // 001CA0D8 v90
    bool updateWait(bool looksAtPlayer); // 00614DBC
    void enterWait(); // 00615110
    void executeWait(); // 006156B8
    void enterWalk(); // 006151B0
    void executeWalk(); // 006156C8
    void enterEvent(); // 00615338
    void executeEvent(); // 00614A3C
    void enterEventEnd(); // 0061554C
    void executeEventEnd(); // 00615058
    void exitEventEnd(s32 next); // 00615548
    void enterHide(); // 006150C4
    void executeHide(); // 006156B4
    void exitHide(s32 next); // 0061509C

};
