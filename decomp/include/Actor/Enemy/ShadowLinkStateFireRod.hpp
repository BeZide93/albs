#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006EA7B8_6C;
class ShadowLinkStateFireRod;

// 0x4 bytes, as far as is known
struct S_C_006EA7B8_6C
{
    u8 unk0[0x4];
};

// Shadow Link with the fire rod.
// 0x90 bytes, as far as is known
class ShadowLinkStateFireRod : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Attack = 5,
    };

    ShadowLinkStateFireRod(EnemyShadowLink* owner); // 003C0C14
    virtual void enterApproach(); // 003C0AC4 v8C
    virtual void executeApproach(); // 003C0870 v90
    virtual void exitApproach(); // 003C0AC0 v94
    virtual void enterAttack(); // 003C0A54 v98
    virtual void executeAttack(); // 003C0698 v9C
    virtual void exitAttack(); // 003C0A50 vA0
    virtual StateMachineBase* getStateMachine(); // 003C0C0C vD4
    virtual void start(); // 003C0B38 vD8
    virtual void init(); // 003C065C vDC
    virtual void execute(); // 003C0768 vEC
    virtual s32 preExecute(); // 003C09AC vF4
    virtual void playWaitAnim(); // 003C080C vFC
    virtual void playMoveAnim(); // 003C0808 v100
    virtual bool isState(s32 state); // 00560654 v104
    virtual void onDanger(); // 003C05C0 v110
    virtual void resetHoldTimer(); // 003C07E0 v12C
    virtual bool changeState(s8 state, s32 isForced); // 003C0660 v138

    StateMachine<ShadowLinkStateFireRod> mStateMachine; // 6C
};
