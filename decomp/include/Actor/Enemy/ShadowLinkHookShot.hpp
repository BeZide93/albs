#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_C_006E8B48_10;
class ShadowLinkHookShot;

// 0x4 bytes, as far as is known
struct S_C_006E8B48_10
{
    u8 unk0[0x4];
};

// The Hookshot in Shadow Link's hand; what flies is an ObjHookShot.
// 0x44 bytes, as far as is known
class ShadowLinkHookShot : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
        cState_Pull = 2,
    };

    ShadowLinkHookShot(EnemyShadowLink* owner); // 003AB500
    virtual void update(); // 003AB440 v00
    virtual void loadModel(); // 003AB160 v04
    virtual void onTakeOut(); // 003AB4B8 v08
    virtual void updateModel(); // 003AB31C v0C
    virtual void use(s16 action); // 003AB4E4 v10
    virtual void onPutAway(); // 003AB2A0 v14
    virtual void setModelVisible(bool isVisible); // 003AB434 v18
    void enterWait(); // 003AB2C8
    void updateMatrix(); // 003AB344
    void executeWait(); // 003AB4FC
    void enterAttack(); // 003AB2F8
    void executeAttack(); // 003AB2B4
    void exitAttack(s32 next); // 003AB2F4
    void enterPull(); // 003AB2BC
    void executePull(); // 003AB4F8
    void exitPull(s32 next); // 003AB2B8

    StateMachine<ShadowLinkHookShot> mStateMachine; // 10
    ActorModel* mModel; // 34
    bool mIsShootingWanted; // 38
    u8 unk39; // 39
    u8 unk3A[0x2];
    s32 mHookShotId; // 3C
    s32 mHookMesh; // 40
};
