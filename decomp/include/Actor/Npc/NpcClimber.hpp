#pragma once

#include "Actor/Npc/NpcClimberPose.hpp"
#include "Actor/Npc/NpcClimberStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcClimber;
class NpcParam;
struct S_NpcClimber_990;

// 0x4 bytes, as far as is known
struct S_NpcClimber_990
{
    u8 unk0[0x4];
};

// 0x994 bytes
class NpcClimber : public NpcClimberStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_ClimberWait = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcClimber, NpcClimberStateBase);
    NpcClimber(ActorParam* param); // 0013B6FC
    ~NpcClimber(); // 0013BBC0
    virtual bool updateTalkAction(s32 action); // 0013B4BC v54
    virtual void onTalkEnd(); // 0013B67C v74
    virtual void updateNpc(); // 004BE9B4 v90
    virtual void playAnim(u8 anim, s32 blendFrames); // 004BD200 vAC
    bool updateWait(bool looksAtPlayer); // 0060B8A8
    void enterWait(); // 0060BBFC
    void executeWait(); // 0060C1A4
    void enterWalk(); // 0060BC9C
    void executeWalk(); // 0060C1B4
    void enterEvent(); // 0060BE24
    void executeEvent(); // 0060B5E4
    void enterEventEnd(); // 0060C038
    void executeEventEnd(); // 0060BB44
    void exitEventEnd(s32 next); // 0060C034
    void enterHide(); // 0060BBB0
    void executeHide(); // 0060C1A0
    void exitHide(s32 next); // 0060BB88
    void enterClimberWait(); // 0013B6F8
    void executeClimberWait(); // 0013B6F4

    u8 mTalkPhase; // 988
    NpcClimberPose mPose; // 989
    u8 unk98A[0x2];
    s32 mTalkAction; // 98C
    s32 mTalkActionTimer; // 990
};

extern NpcAnimEntry sNpcClimberSubModelAnimTable[15];
extern NpcParam sNpcClimberParam;
