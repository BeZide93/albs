#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006EA13C_6C;
class ShadowLinkStateIceRod;

// 0x4 bytes, as far as is known
struct S_C_006EA13C_6C
{
    u8 unk0[0x4];
};

// Shadow Link with the ice rod.
// 0x90 bytes, as far as is known
class ShadowLinkStateIceRod : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Attack = 5,
    };

    ShadowLinkStateIceRod(EnemyShadowLink* owner); // 003BE194
    virtual void enterApproach(); // 003BE080 v8C
    virtual void executeApproach(); // 003BDE4C v90
    virtual void exitApproach(); // 003BE07C v94
    virtual void enterAttack(); // 003BDFBC v98
    virtual void executeAttack(); // 003BDC80 v9C
    virtual void exitAttack(); // 003BDFB8 vA0
    virtual StateMachineBase* getStateMachine(); // 003BE18C vD4
    virtual void start(); // 003BE0B8 vD8
    virtual void init(); // 003BDC44 vDC
    virtual void execute(); // 003BDD44 vEC
    virtual void postExecute(); // 003BDFF4 vF0
    virtual s32 preExecute(); // 003BDF88 vF4
    virtual void playWaitAnim(); // 003BDDE8 vFC
    virtual void playMoveAnim(); // 003BDDE4 v100
    virtual bool isState(s32 state); // 005601D0 v104
    virtual void onDanger(); // 003BDBA8 v110
    virtual void resetHoldTimer(); // 003BDDBC v12C
    virtual bool changeState(s8 state, s32 isForced); // 003BDC48 v138

    StateMachine<ShadowLinkStateIceRod> mStateMachine; // 6C
};
