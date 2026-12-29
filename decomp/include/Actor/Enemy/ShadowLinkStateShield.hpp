#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006EA3CC_6C;
struct S_C_006EA3CC_84;
struct S_C_006EA3CC_8C;
class ShadowLinkStateShield;

// 0x4 bytes, as far as is known
struct S_C_006EA3CC_6C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006EA3CC_8C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006EA3CC_84
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Shadow Link behind its raised shield, until it lowers it or strikes back.
// 0x9c bytes, as far as is known
class ShadowLinkStateShield : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Guard = 10,
    };

    ShadowLinkStateShield(EnemyShadowLink* owner); // 003BFB18
    virtual void enterApproach(); // 003BF8C4 v8C
    virtual void executeApproach(); // 003BF4EC v90
    virtual void exitApproach(); // 003BF8C0 v94
    virtual StateMachineBase* getStateMachine(); // 003BFB10 vD4
    virtual void start(); // 003BF8F0 vD8
    virtual void init(); // 003BEE28 vDC
    virtual void execute(); // 003BF374 vEC
    virtual void postExecute(); // 003BF8B4 vF0
    virtual s32 preExecute(); // 003BF784 vF4
    virtual void playWaitAnim(); // 003BF418 vFC
    virtual void playMoveAnim(); // 003BF414 v100
    virtual bool isState(s32 state); // 005601F8 v104
    virtual void changeAfterHold(); // 003BF8EC v10C
    virtual void resetHoldTimer(); // 003BF3EC v12C
    virtual bool changeState(s8 state, s32 isForced); // 003BEF58 v138
    virtual void chooseNextStateOrLower(); // 003BF0BC v140
    void exitGuard(s32 next); // 003BF4F4
    void enterGuard(); // 003BF4F8
    void executeGuard(); // 003BEE2C

    StateMachine<ShadowLinkStateShield> mStateMachine; // 6C
    sead::Vector3f mKnockBackVelocity; // 90
};
