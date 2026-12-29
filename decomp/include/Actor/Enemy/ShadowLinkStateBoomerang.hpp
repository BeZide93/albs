#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006EAE14_6C;
class ShadowLinkStateBoomerang;

// 0x4 bytes, as far as is known
struct S_C_006EAE14_6C
{
    u8 unk0[0x4];
};

// Shadow Link while it has the boomerang: throws it soon and goes back to the sword.
// 0x90 bytes, as far as is known
class ShadowLinkStateBoomerang : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Attack = 5,
    };

    ShadowLinkStateBoomerang(EnemyShadowLink* owner); // 003C50D0
    virtual void enterApproach(); // 003C500C v8C
    virtual void executeApproach(); // 003C4EF8 v90
    virtual void exitApproach(); // 003C5008 v94
    virtual void enterAttack(); // 003C4F20 v98
    virtual void executeAttack(); // 003C4D2C v9C
    virtual void exitAttack(); // 003C4F1C vA0
    virtual StateMachineBase* getStateMachine(); // 003C50C8 vD4
    virtual void start(); // 003C506C vD8
    virtual void init(); // 003C4CF0 vDC
    virtual void execute(); // 003C4DF0 vEC
    virtual void postExecute(); // 003C4FCC vF0
    virtual s32 preExecute(); // 003C4F00 vF4
    virtual void playWaitAnim(); // 003C4E94 vFC
    virtual void playMoveAnim(); // 003C4E90 v100
    virtual bool isState(s32 state); // 00560CB4 v104
    virtual void onDanger(); // 003C4C68 v110
    virtual void resetHoldTimer(); // 003C4E68 v12C
    virtual void chooseAttackDistance(); // 003C501C v130
    virtual bool isInAttackRange(); // 00560C80 v134
    virtual bool changeState(s8 state, s32 isForced); // 003C4CF4 v138

    StateMachine<ShadowLinkStateBoomerang> mStateMachine; // 6C
};
