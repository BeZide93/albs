#pragma once

#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyShadowLink;
struct S_C_006E957C_6C;
struct S_C_006E957C_84;
struct S_C_006E957C_8C;
class ShadowLinkStateItem;

// 0x4 bytes, as far as is known
struct S_C_006E957C_6C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006E957C_8C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006E957C_84
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Shadow Link while it uses something at once: a drink, a fairy, a bee, a fruit, the lamp or the hint glasses.
// 0x94 bytes, as far as is known
class ShadowLinkStateItem : public ShadowLinkState
{
public:
    enum State {
        cState_Wait = 0,
    };

    ShadowLinkStateItem(EnemyShadowLink* owner); // 003B491C
    virtual void enterWait(); // 003B42F4 v5C
    virtual void executeWait(); // 003B44D4 v60
    virtual void exitWait(); // 003B42F0 v64
    virtual StateMachineBase* getStateMachine(); // 003B44CC vD4
    virtual void start(); // 003B4310 vD8
    virtual void init(); // 003B4104 vDC
    virtual void execute(); // 003B426C vEC
    virtual bool isState(s32 state); // 0055F4B0 v104
    virtual bool changeState(s8 state, s32 isForced); // 003B4108 v138
    void playItemAnim(); // 003B4344

    StateMachine<ShadowLinkStateItem> mStateMachine; // 6C
    ShadowLinkWeaponKind mItem; // 90
    u8 unk91[0x3];
};
