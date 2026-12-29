#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_C_006E8384_10;
class ShadowLinkSandRod;

// 0x4 bytes, as far as is known
struct S_C_006E8384_10
{
    u8 unk0[0x4];
};

// The Sand Rod in Shadow Link's hand; the pillars are made by an ObjSandRod.
// 0x40 bytes, as far as is known
class ShadowLinkSandRod : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkSandRod(EnemyShadowLink* owner); // 003A3CF4
    virtual void update(); // 003A3BFC v00
    virtual void loadModel(); // 003A38C8 v04
    virtual void onTakeOut(); // 003A3CC4 v08
    virtual void updateModel(); // 003A3B7C v0C
    virtual void use(s16 action); // 003A3CDC v10
    virtual void onPutAway(); // 003A3A18 v14
    virtual void setModelVisible(bool isVisible); // 003A3BF0 v18
    void enterWait(); // 003A3BDC
    void executeWait(); // 003A3CF0
    void enterAttack(); // 003A3BEC
    void executeAttack(); // 003A3AC0
    void exitAttack(s32 next); // 003A3BE8

    StateMachine<ShadowLinkSandRod> mStateMachine; // 10
    ActorModel* mModel; // 34
    s32 mSandRodId; // 38
    u8 unk3C; // 3C
    bool mHasCreated; // 3D
    u8 unk3E[0x2];
};
