#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_0018AFD4_420;
struct S_0018AFD4_488;
struct S_C_006E835C_10;
class ShadowLinkFireRod;

// 0x4 bytes, as far as is known
struct S_C_006E835C_10
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_0018AFD4_420
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_0018AFD4_488
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// Shadow Link's fire rod.
// 0x3c bytes, as far as is known
class ShadowLinkFireRod : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkFireRod(EnemyShadowLink* owner); // 003A27BC
    virtual void update(); // 003A2718 v00
    virtual void loadModel(); // 003A2460 v04
    virtual void onTakeOut(); // 003A2790 v08
    virtual void updateModel(); // 003A2638 v0C
    virtual void use(s16 action); // 003A27A4 v10
    virtual void onPutAway(); // 003A2600 v14
    virtual void setModelVisible(bool isVisible); // 003A270C v18
    void enterWait(); // 003A26F0
    void executeWait(); // 003A27B8
    void enterAttack(); // 003A2708
    void executeAttack(); // 003A2614
    void exitAttack(s32 next); // 003A2704

    StateMachine<ShadowLinkFireRod> mStateMachine; // 10
    ActorModel* mModel; // 34
    bool mIsShootingWanted; // 38
    bool mCanShoot; // 39
    u8 unk3A[0x2];
};
