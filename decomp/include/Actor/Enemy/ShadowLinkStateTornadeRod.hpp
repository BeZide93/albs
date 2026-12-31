#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006EAF5C_6C;
struct S_C_006EAF5C_84;
struct S_C_006EAF5C_8C;
class ShadowLinkStateTornadeRod;

// 0x4 bytes, as far as is known
struct S_C_006EAF5C_6C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006EAF5C_8C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006EAF5C_84
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Rises with the tornado rod, looks larger the higher it is, and lands again; it can neither change weapon nor state meanwhile.
// 0x94 bytes, as far as is known
class ShadowLinkStateTornadeRod : public ShadowLinkState
{
public:
    enum State {
        cState_Wait = 0,
        cState_Approach = 1,
        cState_Attack = 5,
        cState_Float = 10,
        cState_Land = 11,
    };

    ShadowLinkStateTornadeRod(EnemyShadowLink* owner); // 00429478
    virtual void enterWait(); // 00429294 v5C
    virtual void executeWait(); // 00429474 v60
    virtual void exitWait(); // 0042923C v64
    virtual void enterApproach(); // 00429364 v8C
    virtual void executeApproach(); // 00429234 v90
    virtual void exitApproach(); // 00429360 v94
    virtual void enterAttack(); // 004292D8 v98
    virtual void executeAttack(); // 004290C4 v9C
    virtual void exitAttack(); // 004292D4 vA0
    virtual StateMachineBase* getStateMachine(); // 004293C4 vD4
    virtual void start(); // 00429368 vD8
    virtual void init(); // 00428E7C vDC
    virtual void execute(); // 0042918C vEC
    virtual s32 preExecute(); // 004292A0 vF4
    virtual void playWaitAnim(); // 00429230 vFC
    virtual void playMoveAnim(); // 0042922C v100
    virtual bool isState(s32 state); // 00570488 v104
    virtual void onDanger(); // 00428E78 v110
    virtual void resetHoldTimer(); // 00429204 v12C
    virtual bool changeState(s8 state, s32 isForced); // 00428F60 v138
    virtual void enterFloat(); // 0042929C v140
    virtual void executeFloat(); // 00428E80 v144
    virtual void exitFloat(); // 00429298 v148
    virtual void enterLand(); // 00429240 v14C
    virtual void executeLand(); // 004293CC v150
    virtual void exitLand(); // 00429238 v154

    StateMachine<ShadowLinkStateTornadeRod> mStateMachine; // 6C
    f32 mStartHeight; // 90
};
