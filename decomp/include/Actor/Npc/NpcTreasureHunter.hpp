#pragma once

#include "Actor/Npc/NpcTreasureHunterStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Base of the treasure hunters in Hyrule, Lorule and the graveyard, which differ only in their animations.
// 0x98c bytes
class NpcTreasureHunter : public NpcTreasureHunterStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Main = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcTreasureHunter, NpcTreasureHunterStateBase);
    NpcTreasureHunter(ActorParam* param); // 0039C0F8
    ~NpcTreasureHunter(); // 0039C598
    virtual void updateNpc(); // 0039BF60 v90
    virtual void initAnims(); // 0039BFEC vB0
    bool updateWait(bool looksAtPlayer); // 00630D68
    void enterWait(); // 006310BC
    void executeWait(); // 00631858
    void enterWalk(); // 0063115C
    void executeWalk(); // 00631868
    void enterEvent(); // 006312E4
    void executeEvent(); // 006309E8
    void enterEventEnd(); // 006314F8
    void executeEventEnd(); // 00631004
    void exitEventEnd(s32 next); // 006314F4
    void enterHide(); // 00631070
    void executeHide(); // 00631854
    void exitHide(s32 next); // 00631048
    void enterMain(); // 0039BFE8
    void executeMain(); // 0039C0F4

};

extern s32 cActorId_NpcTreasureHunterLight;
extern s32 cActorId_NpcTreasureHunterDark;
extern s32 cActorId_NpcTreasureHunterGrave;
