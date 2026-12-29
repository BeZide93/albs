#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
class ObjBombS;
struct S_C_006E92E0_6C;
struct S_C_006E92E0_84;
struct S_C_006E92E0_8C;
class ShadowLinkStateBomb;

// 0x4 bytes, as far as is known
struct S_C_006E92E0_6C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006E92E0_8C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006E92E0_84
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Shadow Link with a bomb: it puts one down, picks it up and throws it; if the bomb is kicked away it goes after it.
// 0x94 bytes, as far as is known
class ShadowLinkStateBomb : public ShadowLinkState
{
public:
    enum State {
        cState_Approach = 1,
        cState_Attack = 5,
        cState_PutDown = 10,
        cState_PutUp = 11,
        cState_Search = 12,
    };

    ShadowLinkStateBomb(EnemyShadowLink* owner); // 003B2914
    virtual void enterApproach(); // 003B26C0 v8C
    virtual void executeApproach(); // 003B22A0 v90
    virtual void exitApproach(); // 003B26BC v94
    virtual void enterAttack(); // 003B2550 v98
    virtual void executeAttack(); // 003B1AFC v9C
    virtual void exitAttack(); // 003B244C vA0
    virtual StateMachineBase* getStateMachine(); // 003B27FC vD4
    virtual void start(); // 003B2718 vD8
    virtual void init(); // 003B09F4 vDC
    virtual void end(); // 003B27DC vE0
    virtual void execute(); // 003B1DC4 vEC
    virtual s32 preExecute(); // 003B23E0 vF4
    virtual void playWaitAnim(); // 003B21C4 vFC
    virtual void playMoveAnim(); // 003B1FC4 v100
    virtual bool isState(s32 state); // 0055F488 v104
    virtual void dropItem(); // 003B2804 v108
    virtual void onDanger(); // 003B18A4 v110
    virtual void resetHoldTimer(); // 003B1E3C v12C
    virtual bool changeState(s8 state, s32 isForced); // 003B1998 v138
    virtual void enterSearch(); // 003B259C v140
    virtual void executeSearch(); // 003B1C20 v144
    virtual void exitSearch(); // 003B254C v148
    void executePutUp(); // 003B192C
    void exitPutUp(s32 next); // 003B238C
    void enterPutUp(); // 003B2390
    void exitPutDown(s32 next); // 003B25C4
    void throwBomb(); // 003B2808
    void enterPutDown(); // 003B25C8
    void executePutDown(); // 003B1E64
    bool canPickUp(ObjBombS* bomb); // 003B2794

    StateMachine<ShadowLinkStateBomb> mStateMachine; // 6C
    s32 mBombId; // 90
};
