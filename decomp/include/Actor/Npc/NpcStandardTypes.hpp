#pragma once

#include "Actor/Npc/NpcStateBaseTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// The ordinary characters: they wait or walk along a rail, talk, and go back to what they did.
// 0x98c bytes
class NpcStandard : public NpcStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcStandard, NpcStateBase);
    NpcStandard(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim); // 00339CC4
    ~NpcStandard(); // 0033A07C
    virtual void init(); // 00339C18 v14
    virtual void updateNpc(); // 00339C44 v90
    bool updateWait(bool looksAtPlayer); // 00628028
    void enterWait(); // 0062837C
    void executeWait(); // 00628B18
    void enterWalk(); // 0062841C
    void executeWalk(); // 00628B28
    void enterEvent(); // 006285A4
    void executeEvent(); // 00627C98
    void enterEventEnd(); // 006287B8
    void executeEventEnd(); // 006282C4
    void exitEventEnd(s32 next); // 006287B4
    void enterHide(); // 00628330
    void executeHide(); // 00628B14
    void exitHide(s32 next); // 00628308

};
