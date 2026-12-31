#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006E9FF4_6C;
class ShadowLinkStateHammer;

// 0x4 bytes, as far as is known
struct S_C_006E9FF4_6C
{
    u8 unk0[0x4];
};

// Shadow Link with the hammer.
// 0x94 bytes, as far as is known
class ShadowLinkStateHammer : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Attack = 5,
    };

    ShadowLinkStateHammer(EnemyShadowLink* owner); // 003BD678
    virtual void enterApproach(); // 003BD538 v8C
    virtual void executeApproach(); // 003BD478 v90
    virtual void exitApproach(); // 003BD534 v94
    virtual void enterAttack(); // 003BD4C8 v98
    virtual void executeAttack(); // 003BD168 v9C
    virtual void exitAttack(); // 003BD4C4 vA0
    virtual StateMachineBase* getStateMachine(); // 003BD670 vD4
    virtual void start(); // 003BD5AC vD8
    virtual void init(); // 003BD12C vDC
    virtual void execute(); // 003BD358 vEC
    virtual s32 preExecute(); // 003BD480 vF4
    virtual void playWaitAnim(); // 003BD3FC vFC
    virtual void playMoveAnim(); // 003BD3F8 v100
    virtual bool isState(s32 state); // 005601BC v104
    virtual void onDanger(); // 003BD0A4 v110
    virtual void resetHoldTimer(); // 003BD3D0 v12C
    virtual bool changeState(s8 state, s32 isForced); // 003BD130 v138

    StateMachine<ShadowLinkStateHammer> mStateMachine; // 6C
    s16 mUnusedFrames; // 90
    u8 unk92[0x2];
};
