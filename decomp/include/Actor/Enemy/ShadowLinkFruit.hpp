#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_C_006E6094_10;
class ShadowLinkFruit;

// 0x4 bytes, as far as is known
struct S_C_006E6094_10
{
    u8 unk0[0x4];
};

// The fruit that Shadow Link eats: one stops the player and lets the monsters attack, with the other one Shadow Link gets away.
// 0x40 bytes, as far as is known
class ShadowLinkFruit : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
    };

    ShadowLinkFruit(EnemyShadowLink* owner); // 00383670
    virtual void update(); // 00383558 v00
    virtual void loadModel(); // 003831E4 v04
    virtual void onTakeOut(); // 003835D0 v08
    virtual void updateModel(); // 003833F8 v0C
    virtual void use(s16 action); // 003835E4 v10
    virtual void onPutAway(); // 003833F4 v14
    virtual void setModelVisible(bool isVisible); // 00383540 v18
    void enterWait(); // 00383480
    void executeWait(); // 0038366C

    StateMachine<ShadowLinkFruit> mStateMachine; // 10
    ActorModel* mStopFruitModel; // 34
    ActorModel* mEscapeFruitModel; // 38
    u8 mIsEscapeFruit; // 3C
    u8 unk3D[0x3];
};
