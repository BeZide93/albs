#pragma once

#include "Actor/Npc/NpcMobmanStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcParam;

// An ordinary man.
// 0x98c bytes
class NpcMobman : public NpcMobmanStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Surprise = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcMobman, NpcMobmanStateBase);
    NpcMobman(ActorParam* param); // 0050FDAC
    ~NpcMobman(); // 005101F4
    virtual void updateNpc(); // 0050FD14 v90
    bool updateWait(bool looksAtPlayer); // 0063A28C
    void enterWait(); // 0063A5E0
    void executeWait(); // 0063AB88
    void enterWalk(); // 0063A680
    void executeWalk(); // 0063AB98
    void enterEvent(); // 0063A808
    void executeEvent(); // 00639F0C
    void enterEventEnd(); // 0063AA1C
    void executeEventEnd(); // 0063A528
    void exitEventEnd(s32 next); // 0063AA18
    void enterHide(); // 0063A594
    void executeHide(); // 0063AB84
    void exitHide(s32 next); // 0063A56C
    void enterSurprise(); // 0050FD98
    void executeSurprise(); // 0050FD94

};

extern NpcParam sNpcMobmanParam;
