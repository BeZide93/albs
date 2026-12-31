#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_004EC0B8_8BC;
struct S_C_006E9B58_6C;
struct S_C_006E9B58_84;
struct S_C_006E9B58_8C;
class ShadowLinkStateSword;

// 0x4 bytes, as far as is known
struct S_C_006E9B58_6C
{
    u8 unk0[0x4];
};

// 0xa bytes, as far as is known
struct S_004EC0B8_8BC
{
    u8 unk0[0x9];
    s8 unk9; // 9
};

// 0x8 bytes, as far as is known
struct S_C_006E9B58_8C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006E9B58_84
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Fights with sword and shield: cuts, spin attacks and sword beams; all reactions, defeat and the result are handled here as well.
// 0xa0 bytes, as far as is known
class ShadowLinkStateSword : public ShadowLinkState
{
public:
    enum State {
        cState_Wait = 0,
        cState_Approach = 1,
        cState_Reaction = 3,
        cState_Die = 4,
        cState_Piyori = 6,
        cState_TornadoPiyori = 7,
        cState_BoomerangPull = 8,
        cState_EventResult = 9,
        cState_Sword = 10,
        cState_SwordRoll = 11,
        cState_PreRollCut = 12,
        cState_SpSwordRoll = 13,
    };

    ShadowLinkStateSword(EnemyShadowLink* owner); // 003BA780
    virtual void enterWait(); // 003B86D4 v5C
    virtual void executeWait(); // 003BA694 v60
    virtual void exitWait(); // 003B0EF0 v64
    virtual void enterReaction(); // 003B9B50 v74
    virtual void executeReaction(); // 003B8744 v78
    virtual void exitReaction(); // 003B9A88 v7C
    virtual void enterDie(); // 003B82E0 v80
    virtual void executeDie(); // 003BA684 v84
    virtual void exitDie(); // 003B82DC v88
    virtual void enterApproach(); // 003B9A8C v8C
    virtual void executeApproach(); // 003B8508 v90
    virtual void exitApproach(); // 003B9A84 v94
    virtual void enterPiyori(); // 003B923C vA4
    virtual void executePiyori(); // 003B81EC vA8
    virtual void exitPiyori(); // 003B9238 vAC
    virtual void enterTornadoPiyori(); // 003BA5B0 vB0
    virtual void executeTornadoPiyori(); // 003BA06C vB4
    virtual void exitTornadoPiyori(); // 003BA4FC vB8
    virtual void enterBoomerangPull(); // 003BA500 vBC
    virtual void executeBoomerangPull(); // 003B9DF0 vC0
    virtual void exitBoomerangPull(); // 003BA4F8 vC4
    virtual void enterEventResult(); // 003BA354 vC8
    virtual void executeEventResult(); // 003B986C vCC
    virtual void exitEventResult(); // 003BA330 vD0
    virtual StateMachineBase* getStateMachine(); // 003BA67C vD4
    virtual void start(); // 003BA62C vD8
    virtual void init(); // 003B7DCC vDC
    virtual void end(); // 003BA668 vE0
    virtual void execute(); // 003B8264 vEC
    virtual void postExecute(); // 003B93F8 vF0
    virtual s32 preExecute(); // 003B9130 vF4
    virtual bool isState(s32 state); // 0055FE14 v104
    virtual void changeAfterHold(); // 003BA10C v10C
    virtual void onDanger(); // 003B7DAC v110
    virtual bool reactToSwordBeam(); // 003B8EC0 v114
    virtual void onBeeNear(); // 003B7D38 v11C
    virtual void startEventResult(); // 003B8EAC v120
    virtual bool canRespawn(); // 0055F3CC v128
    virtual void chooseAttackDistance(); // 003BA244 v130
    virtual bool isInAttackRange(); // 0055FDE0 v134
    virtual bool changeState(s8 state, s32 isForced); // 003B7F94 v138
    virtual bool canChangeState(s32 state, s32 isForced); // 0055FD24 v13C
    virtual bool playMoveOrPreRollCut(); // 003B8384 v140
    bool approachInsteadOfAway(u16* state); // 003B0D50
    bool changeToNextWeapon(); // 003B1110
    void exitSword(s32 next); // 003B8B4C
    void executeSwordRoll(); // 003B8C28
    void startCut(); // 003B8E10
    void executePreRollCut(); // 003B92B4
    void executeSpSwordRoll(); // 003B99B8
    void exitSwordRoll(s32 next); // 003B9F40
    void enterSwordRoll(); // 003B9FA4
    void exitPreRollCut(s32 next); // 003BA20C
    void enterPreRollCut(); // 003BA210
    void exitSpSwordRoll(s32 next); // 003BA334
    void enterSpSwordRoll(); // 003BA3D8
    void enterSword(); // 003B8B8C
    void executeSword(); // 003B7DF4

    StateMachine<ShadowLinkStateSword> mStateMachine; // 6C
    u16 mChargeTimer; // 90
    u16 mAttackDelay; // 92
    u8 unk94[0x4];
    f32 mNextCutFrames; // 98
    bool mIsHelpless; // 9C
    u8 unk9D[0x3];
};

bool hasPlayerSword(); // 00542F3C
