#pragma once

#include "Actor/Npc/NpcZoraAttendantStateBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class NpcZoraAttendant;
struct S_004C15EC;

// 0x4 bytes, as far as is known
struct S_004C15EC
{
    s32 unk0; // 0
};

// One of the attendants of the Zora queen. One flow speaks for all of them.
// 0x9a0 bytes
class NpcZoraAttendant : public NpcZoraAttendantStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_TurnAction = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcZoraAttendant, NpcZoraAttendantStateBase);
    NpcZoraAttendant(ActorParam* param); // 00314BBC
    ~NpcZoraAttendant(); // 0031505C
    virtual bool updateTalkAction(s32 action); // 003142D4 v54
    virtual bool playAnimByName(const sead::SafeString& name); // 00314A14 v5C
    virtual void onTalkEnd(); // 00627094 v74
    virtual void updateNpc(); // 00314978 v90
    virtual void playAnim(u8 anim, s32 blendFrames); // 00314B0C vAC
    bool updateWait(bool looksAtPlayer); // 00627170
    void enterWait(); // 006274C4
    void executeWait(); // 00627A80
    void enterWalk(); // 00627564
    void executeWalk(); // 00627A90
    void enterEvent(); // 006276EC
    void executeEvent(); // 00626DE4
    void enterEventEnd(); // 00627914
    void executeEventEnd(); // 0062740C
    void exitEventEnd(s32 next); // 00627910
    void enterHide(); // 00627478
    void executeHide(); // 00627A7C
    void exitHide(s32 next); // 00627450
    void enterTurnAction(); // 00314B64
    void executeTurnAction(); // 00314A98
    void startEvent(); // 006278FC

    s32 unk98C; // 98C
    s32 mSpinSpeed; // 990
    u16 mSpinFrames; // 994
    u8 mTalkNumber; // 996
    u8 unk997[0x1];
    s32 mLookTargetId; // 998
    bool mLooksAtTarget; // 99C
    u8 unk99D[0x3];
};
