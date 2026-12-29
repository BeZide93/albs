#pragma once

#include "Actor/Npc/NpcMilkBarMasterStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// The master of the milk bar, in either world.
// 0x98c bytes
class NpcMilkBarMasterBase : public NpcMilkBarMasterStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcMilkBarMasterBase, NpcMilkBarMasterStateBase);
    NpcMilkBarMasterBase(ActorParam* param); // 00388D78
    ~NpcMilkBarMasterBase(); // 00389158
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 00388CA4 v58
    virtual void updateNpc(); // 00388CF8 v90
    bool updateWait(bool looksAtPlayer); // 0062FCE0
    void enterWait(); // 00630034
    void executeWait(); // 006307D0
    void enterWalk(); // 006300D4
    void executeWalk(); // 006307E0
    void enterEvent(); // 0063025C
    void executeEvent(); // 0062F960
    void enterEventEnd(); // 00630470
    void executeEventEnd(); // 0062FF7C
    void exitEventEnd(s32 next); // 0063046C
    void enterHide(); // 0062FFE8
    void executeHide(); // 006307CC
    void exitHide(s32 next); // 0062FFC0

};

inline NpcMilkBarMasterBase::~NpcMilkBarMasterBase()
{

}

extern NpcAnimEntry sNpcMilkBarMasterAnimTable[3];
