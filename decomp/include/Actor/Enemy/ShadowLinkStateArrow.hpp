#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006E9A10_6C;
class ShadowLinkStateArrow;

// 0x4 bytes, as far as is known
struct S_C_006E9A10_6C
{
    u8 unk0[0x4];
};

// Shadow Link with bow and arrows.
// 0x90 bytes, as far as is known
class ShadowLinkStateArrow : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Attack = 5,
    };

    ShadowLinkStateArrow(EnemyShadowLink* owner); // 003B7808
    virtual void enterApproach(); // 003B7680 v8C
    virtual void executeApproach(); // 003B74E4 v90
    virtual void exitApproach(); // 003B767C v94
    virtual void enterAttack(); // 003B75AC v98
    virtual void executeAttack(); // 003B72D8 v9C
    virtual void exitAttack(); // 003B75A8 vA0
    virtual StateMachineBase* getStateMachine(); // 003B7800 vD4
    virtual void start(); // 003B7744 vD8
    virtual void init(); // 003B729C vDC
    virtual void execute(); // 003B73DC vEC
    virtual s32 preExecute(); // 003B74EC vF4
    virtual void playWaitAnim(); // 003B7480 vFC
    virtual void playMoveAnim(); // 003B747C v100
    virtual bool isState(s32 state); // 0055FD10 v104
    virtual void onDanger(); // 003B7200 v110
    virtual void resetHoldTimer(); // 003B7454 v12C
    virtual void chooseAttackDistance(); // 003B76F4 v130
    virtual bool isInAttackRange(); // 0055FCDC v134
    virtual bool changeState(s8 state, s32 isForced); // 003B72A0 v138

    StateMachine<ShadowLinkStateArrow> mStateMachine; // 6C
};
