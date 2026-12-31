#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006EAC40_6C;
struct S_C_006EAC40_84;
struct S_C_006EAC40_8C;
class ShadowLinkStateHookShot;

// 0x4 bytes, as far as is known
struct S_C_006EAC40_6C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006EAC40_8C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006EAC40_84
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Shadow Link while it has the hookshot: takes aim, keeps its distance and shoots when the player is in front of it.
// 0x90 bytes, as far as is known
class ShadowLinkStateHookShot : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Attack = 5,
        cState_Pull = 10,
    };

    ShadowLinkStateHookShot(EnemyShadowLink* owner); // 003C43A8
    virtual void enterApproach(); // 003C425C v8C
    virtual void executeApproach(); // 003C3E9C v90
    virtual void exitApproach(); // 003C4258 v94
    virtual void enterAttack(); // 003C40E0 v98
    virtual void executeAttack(); // 003C3D28 v9C
    virtual void exitAttack(); // 003C4034 vA0
    virtual StateMachineBase* getStateMachine(); // 003C438C vD4
    virtual void start(); // 003C42E4 vD8
    virtual void init(); // 003C3BC0 vDC
    virtual void end(); // 003C436C vE0
    virtual void execute(); // 003C3D94 vEC
    virtual void postExecute(); // 003C418C vF0
    virtual s32 preExecute(); // 003C4004 vF4
    virtual void playWaitAnim(); // 003C3E38 vFC
    virtual void playMoveAnim(); // 003C3E34 v100
    virtual bool isState(s32 state); // 00560900 v104
    virtual void onDanger(); // 003C3B24 v110
    virtual void resetHoldTimer(); // 003C3E0C v12C
    virtual void chooseAttackDistance(); // 003C4294 v130
    virtual bool isInAttackRange(); // 005608CC v134
    virtual bool changeState(s8 state, s32 isForced); // 003C3BC4 v138
    virtual void enterPull(); // 003C3FDC v140
    virtual void executePull(); // 003C4394 v144
    virtual void exitPull(); // 003C3FD8 v148

    StateMachine<ShadowLinkStateHookShot> mStateMachine; // 6C
};
