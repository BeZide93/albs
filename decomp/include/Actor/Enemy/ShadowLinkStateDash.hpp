#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006E9434_6C;
struct S_C_006E9434_84;
struct S_C_006E9434_8C;
class ShadowLinkStateDash;

// 0x4 bytes, as far as is known
struct S_C_006E9434_6C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006E9434_8C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006E9434_84
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Dashes at the player with the Pegasus Boots, as Link does: runs on the spot, races off, bounces back from walls.
// 0x94 bytes, as far as is known
class ShadowLinkStateDash : public ShadowLinkState
{
public:
    enum State {
        cState_Wait = 0,
        cState_Approach = 1,
        cState_WallHit = 10,
        cState_Cancel = 11,
    };

    ShadowLinkStateDash(EnemyShadowLink* owner); // 003B3AF0
    virtual void enterWait(); // 003B3554 v5C
    virtual void executeWait(); // 003B3A00 v60
    virtual void exitWait(); // 003B3550 v64
    virtual void enterApproach(); // 003B3934 v8C
    virtual void executeApproach(); // 003B3360 v90
    virtual void exitApproach(); // 003B3900 v94
    virtual StateMachineBase* getStateMachine(); // 003B39F8 vD4
    virtual void start(); // 003B39BC vD8
    virtual void init(); // 003B2F78 vDC
    virtual void end(); // 003B39F0 vE0
    virtual void execute(); // 003B31B0 vEC
    virtual s32 preExecute(); // 003B3710 vF4
    virtual void playWaitAnim(); // 003B335C vFC
    virtual void playMoveAnim(); // 003B3358 v100
    virtual bool isState(s32 state); // 0055F49C v104
    virtual bool changeState(s8 state, s32 isForced); // 003B2F7C v138
    void enterCancel(); // 003842A8
    void executeCancel(); // 003B30E0
    void exitWallHit(s32 next); // 003B3744
    void exitCancel(s32 next); // 004FA10C
    void enterWallHit(); // 003B3768
    void executeWallHit(); // 003B3228

    StateMachine<ShadowLinkStateDash> mStateMachine; // 6C
    f32 mWallHitHeight; // 90
};
