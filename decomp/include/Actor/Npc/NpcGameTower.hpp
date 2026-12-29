#pragma once

#include "Actor/Npc/NpcGameTowerStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// The host of the Treacherous Tower.
// 0x98c bytes
class NpcGameTower : public NpcGameTowerStateBase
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

    SEAD_RTTI_OVERRIDE(NpcGameTower, NpcGameTowerStateBase);
    NpcGameTower(ActorParam* a1); // 001CAEE8
    ~NpcGameTower(); // 001CB32C
    virtual bool updateTalkAction(s32 action); // 001CACAC v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 001CADCC v58
    virtual void onSpeakStart(); // 0061736C v64
    virtual void onTalkEnd(); // 00616A14 v74
    virtual void updateNpc(); // 001CAE60 v90
    bool updateWait(bool looksAtPlayer); // 00616AE8
    void enterWait(); // 00616E3C
    void executeWait(); // 006173E8
    void enterWalk(); // 00616EDC
    void executeWalk(); // 006173F8
    void enterEvent(); // 00617064
    void executeEvent(); // 00616764
    void enterEventEnd(); // 00617278
    void executeEventEnd(); // 00616D84
    void exitEventEnd(s32 next); // 00617274
    void enterHide(); // 00616DF0
    void executeHide(); // 006173E4
    void exitHide(s32 next); // 00616DC8
    void enterMiniGameState(); // 001CAEE4
    void executeMiniGameState(); // 001CAEE0

};
