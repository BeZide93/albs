#pragma once

#include "Actor/Npc/NpcGameOctorokStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcParam;

// 0x98c bytes
class NpcGameOctorok : public NpcGameOctorokStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_MiniGameState = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcGameOctorok, NpcGameOctorokStateBase);
    NpcGameOctorok(ActorParam* param); // 002836D0
    ~NpcGameOctorok(); // 00283B18
    virtual void updateNpc(); // 002835D0 v90
    virtual void initJoints(); // 00283654 v94
    bool updateWait(bool looksAtPlayer); // 0061FD84
    void enterWait(); // 006200D8
    void executeWait(); // 00620680
    void enterWalk(); // 00620178
    void executeWalk(); // 00620690
    void enterEvent(); // 00620300
    void executeEvent(); // 0061FA04
    void enterEventEnd(); // 00620514
    void executeEventEnd(); // 00620020
    void exitEventEnd(s32 next); // 00620510
    void enterHide(); // 0062008C
    void executeHide(); // 0062067C
    void exitHide(s32 next); // 00620064
    void enterMiniGameState(); // 002836BC
    void executeMiniGameState(); // 00283650

};

extern NpcAnimEntry sNpcGameOctorokAnimTable[4];
extern NpcParam sNpcGameOctorokParam;
