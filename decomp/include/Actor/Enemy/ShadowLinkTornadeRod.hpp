#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class EnemyShadowLink;
struct S_C_006E9CA4_10;
class ShadowLinkTornadeRod;

// 0x4 bytes, as far as is known
struct S_C_006E9CA4_10
{
    u8 unk0[0x4];
};

// Shadow Link's tornado rod.
// 0x40 bytes, as far as is known
class ShadowLinkTornadeRod : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkTornadeRod(EnemyShadowLink* owner); // 003BB388
    virtual void update(); // 003BB2D0 v00
    virtual void loadModel(); // 003BAE58 v04
    virtual void onTakeOut(); // 003BB35C v08
    virtual void updateModel(); // 003BB144 v0C
    virtual void use(s16 action); // 003BB370 v10
    virtual void onPutAway(); // 003BB04C v14
    virtual void setModelVisible(bool isVisible); // 003BB2C4 v18
    void enterWait(); // 003BB1A4
    void executeWait(); // 003BB384
    void enterAttack(); // 003BB1AC
    void executeAttack(); // 003BB06C
    void exitAttack(s32 next); // 003BB1A8

    StateMachine<ShadowLinkTornadeRod> mStateMachine; // 10
    ActorModel* mModel; // 34
    Animator* mAnimator; // 38
    bool mHasAttacked; // 3C
    u8 unk3D[0x3];
};
