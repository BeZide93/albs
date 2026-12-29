#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006EA284_6C;
class ShadowLinkStateInsect;

// 0x4 bytes, as far as is known
struct S_C_006EA284_6C
{
    u8 unk0[0x4];
};

// Shadow Link while it has the net.
// 0x90 bytes, as far as is known
class ShadowLinkStateInsect : public ShadowLinkState
{
public:
    enum State {
        cState_Attack = 5,
    };

    ShadowLinkStateInsect(EnemyShadowLink* owner); // 003BE8F8
    virtual void enterAttack(); // 003BE858 v98
    virtual void executeAttack(); // 003BE700 v9C
    virtual void exitAttack(); // 003BE854 vA0
    virtual StateMachineBase* getStateMachine(); // 003BE8F0 vD4
    virtual void start(); // 003BE8BC vD8
    virtual void init(); // 003BE6C4 vDC
    virtual void execute(); // 003BE7C0 vEC
    virtual s32 preExecute(); // 003BE838 vF4
    virtual bool isState(s32 state); // 005601E4 v104
    virtual void onHit(); // 00399490 v124
    virtual bool changeState(s8 state, s32 isForced); // 003BE6C8 v138

    StateMachine<ShadowLinkStateInsect> mStateMachine; // 6C
};
