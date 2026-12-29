#pragma once

#include "Actor/Enemy/ShadowLinkInsectNetDelegate.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ContactInfo;
class EnemyShadowLink;

// The net that Shadow Link swings.
// 0x110 bytes, as far as is known
class ShadowLinkInsectNet : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkInsectNet(EnemyShadowLink* owner); // 00399620
    virtual void update(); // 0039952C v00
    virtual void loadModel(); // 0039917C v04
    virtual void onTakeOut(); // 003995F4 v08
    virtual void updateModel(); // 003993D0 v0C
    virtual void use(s16 action); // 00399608 v10
    virtual void onPutAway(); // 003992D4 v14
    virtual void setModelVisible(bool isVisible); // 00399520 v18
    void enterWait(); // 0039930C
    void updateMatrix(); // 003993F8
    void executeWait(); // 0039961C
    void enterAttack(); // 00399324
    void executeAttack(); // 003992E8
    void exitAttack(s32 next); // 00399310
    void stopSwingSE(); // 003994A0
    bool onContact(ContactInfo* contact); // 003995A4

    StateMachine<ShadowLinkInsectNet> mStateMachine; // 10
    ActorModel* mModel; // 34
    bool mHasHitPlayer; // 38
    u8 unk39[0x3];
    CollisionShapeSphere mShape; // 3C
    Collider mCollider; // 98
    ShadowLinkInsectNetDelegate mContactDelegate; // FC
    s32 mHitJoint; // 10C
};
