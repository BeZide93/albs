#pragma once

#include "Actor/Enemy/ShadowLinkBottleContent.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Math/Spring.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class EnemyShadowLink;
struct S_C_006E748C_10;
class ShadowLinkBottle;

// 0x4 bytes, as far as is known
struct S_C_006E748C_10
{
    u8 unk0[0x4];
};

// The bottle in the shadow Link's hand: what it drinks, eats or lets out.
// 0x50 bytes, as far as is known
class ShadowLinkBottle : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkBottle(EnemyShadowLink* owner); // 00397E24
    virtual void update(); // 00397C78 v00
    virtual void loadModel(); // 00397160 v04
    virtual void onTakeOut(); // 00397CF0 v08
    virtual void updateModel(); // 00397AF8 v0C
    virtual void use(s16 action); // 00397D04 v10
    virtual void onPutAway(); // 003973C4 v14
    virtual void setModelVisible(bool isVisible); // 00397C6C v18
    void updateAppleScale(ActorModel* model); // 00397400
    void useContent(ShadowLinkBottleContent content); // 003974A0
    void enterWait(); // 00397AEC
    void updateMatrices(); // 00397B84
    void executeWait(); // 00397E20
    void enterAttack(); // 00397AF4
    void executeAttack(); // 003973FC
    void exitAttack(s32 next); // 00397AF0

    StateMachine<ShadowLinkBottle> mStateMachine; // 10
    ActorModel* mBottleModel; // 34
    ActorModel* mAppleRedModel; // 38
    ActorModel* mAppleGreenModel; // 3C
    Animator* mContentAnimator; // 40
    ShadowLinkBottleContent mContent; // 44
    u8 unk45[0x3];
    Spring mAppleScale; // 48
};
