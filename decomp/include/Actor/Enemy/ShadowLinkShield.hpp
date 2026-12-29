#pragma once

#include "Actor/Enemy/ShadowLinkShieldDelegate.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Math/Spring.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ContactInfo;
class EnemyShadowLink;
class HitAttr;

// Shadow Link's shield, which looks for attacks from the front itself.
// 0xdc bytes, as far as is known
class ShadowLinkShield : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Defense = 1,
    };

    ShadowLinkShield(EnemyShadowLink* owner); // 0039A45C
    virtual void update(); // 0039A364 v00
    virtual void loadModel(); // 00399A44 v04
    virtual void updateModel(); // 00399C00 v0C
    virtual void use(s16 action); // 0039A444 v10
    virtual void onPutAway(); // 00399B64 v14
    virtual void setModelVisible(bool isVisible); // 0039A33C v18
    void enterWait(); // 00399D44
    void updateMatrix(); // 00399ED4
    void executeWait(); // 0039A458
    void enterDefense(); // 00399ED0
    void executeDefense(); // 00399C44
    void exitDefense(s32 next); // 00399ECC
    void startGuard(); // 00399D48
    bool onContact(ContactInfo* contact); // 00399B7C
    bool filterContact(ContactInfo* contact); // 00399FD8

    StateMachine<ShadowLinkShield> mStateMachine; // 10
    ActorModel* mModel; // 34
    Spring mScale; // 38
    s32 mAttackerId; // 40
    HitAttr* mHitAttr; // 44
    u8 mModelIndex; // 48
    bool mHasGuarded; // 49
    bool mIsPushedBack; // 4A
    u8 unk4B[0x1];
    s32 mGuardTimer; // 4C
    CollisionShapeCylinder mShape; // 50
    ShadowLinkShieldDelegate mContactDelegate; // BC
    ShadowLinkShieldDelegate mFilterDelegate; // CC
};
