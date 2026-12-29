#pragma once

#include "Actor/Npc/NpcSoldierKind.hpp"
#include "Actor/Npc/NpcSoldierStateBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcModelInfo;
class NpcParam;

// Soldier who cuts or cleans until the player comes near.
// 0x99c bytes
class NpcSoldier : public NpcSoldierStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Cut = 5,
        cState_CutTurn = 6,
        cState_CutWait = 7,
        cState_Clean = 8,
    };

    SEAD_RTTI_OVERRIDE(NpcSoldier, NpcSoldierStateBase);
    NpcSoldier(ActorParam* param); // 0013BF0C
    ~NpcSoldier(); // 0013C4EC
    virtual void updateNpc(); // 004BC850 v90
    void enterWait(); // 0013BD60
    void executeWait(); // 0013BE7C
    bool updateWait(bool looksAtPlayer); // 0060C73C
    void startWait(bool playsAnim); // 0060C930
    void enterWalk(); // 0060CB28
    void executeWalk(); // 0060D030
    void enterEvent(); // 0060CCB0
    void executeEvent(); // 0060C3BC
    void enterEventEnd(); // 0060CEC4
    void executeEventEnd(); // 0060CA70
    void exitEventEnd(s32 next); // 0060CEC0
    void enterHide(); // 0060CADC
    void executeHide(); // 0060D02C
    void exitHide(s32 next); // 0060CAB4
    void enterCut(); // 0013BD40
    void executeCut(); // 0013BE08
    void enterCutTurn(); // 0013BDB0
    void executeCutTurn(); // 0013BC70
    void enterCutWait(); // 0013BDD0
    void executeCutWait(); // 0013BCE4
    void enterClean(); // 0013BD80
    void executeClean(); // 0013BC6C

    u8 mTalkPhase; // 988
    NpcSoldierKind mKind; // 989
    u8 unk98A[0x2];
    Timer mCutWaitTimer; // 98C
    s32 unk998; // 998
};

extern sead::SafeString sNpcSoldierExtraAnimNames[1];
extern NpcAnimEntry sNpcSoldierAnimTable[7];
extern NpcParam sNpcSoldierParam;
extern NpcModelInfo sNpcSoldierModelInfo;
