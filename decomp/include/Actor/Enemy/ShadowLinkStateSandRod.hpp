#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006EA900_6C;
class ShadowLinkStateSandRod;

// 0x4 bytes, as far as is known
struct S_C_006EA900_6C
{
    u8 unk0[0x4];
};

// Shadow Link with the sand rod.
// 0x90 bytes, as far as is known
class ShadowLinkStateSandRod : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Attack = 5,
    };

    ShadowLinkStateSandRod(EnemyShadowLink* owner); // 003C16D8
    virtual void enterApproach(); // 003C15C4 v8C
    virtual void executeApproach(); // 003C13E8 v90
    virtual void exitApproach(); // 003C15C0 v94
    virtual void enterAttack(); // 003C1558 v98
    virtual void executeAttack(); // 003C121C v9C
    virtual void exitAttack(); // 003C1554 vA0
    virtual StateMachineBase* getStateMachine(); // 003C16D0 vD4
    virtual void start(); // 003C15FC vD8
    virtual void init(); // 003C11E0 vDC
    virtual void execute(); // 003C12E0 vEC
    virtual void postExecute(); // 003C15BC vF0
    virtual s32 preExecute(); // 003C1524 vF4
    virtual void playWaitAnim(); // 003C1384 vFC
    virtual void playMoveAnim(); // 003C1380 v100
    virtual bool isState(s32 state); // 00560694 v104
    virtual void onDanger(); // 003C1144 v110
    virtual void resetHoldTimer(); // 003C1358 v12C
    virtual bool changeState(s8 state, s32 isForced); // 003C11E4 v138
    virtual bool canChangeState(s32 state, s32 isForced); // 00560668 v13C

    StateMachine<ShadowLinkStateSandRod> mStateMachine; // 6C
};
