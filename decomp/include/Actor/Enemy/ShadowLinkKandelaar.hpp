#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/ShadowLinkKandelaarJointCallback.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class EnemyShadowLink;
struct S_C_006E9170_1C;
class ShadowLinkKandelaar;

// 0x4 bytes, as far as is known
struct S_C_006E9170_1C
{
    u8 unk0[0x4];
};

// The lamp of a shadow Link: a weapon with a collider of its own that swings at the hand.
// 0x13c bytes, as far as is known
class ShadowLinkKandelaar : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkKandelaar(EnemyShadowLink* owner); // 003B05CC
    virtual void update(); // 003B0510 v00
    virtual void loadModel(); // 003AFA60 v04
    virtual void onTakeOut(); // 003B0594 v08
    virtual void updateModel(); // 003AFDB4 v0C
    virtual void use(s16 action); // 003B05A8 v10
    virtual void onPutAway(); // 003AFCC4 v14
    virtual void setModelVisible(bool isVisible); // 003B0504 v18
    void enterWait(); // 003AFEE4
    void updateSwing(); // 003B01AC
    void executeWait(); // 003B05C8
    void enterAttack(); // 003AFF94
    void executeAttack(); // 003AFCD8
    void exitAttack(s32 next); // 003AFEE8

    ShadowLinkKandelaarJointCallback mJointCallback; // 10
    StateMachine<ShadowLinkKandelaar> mStateMachine; // 1C
    ActorModel* mModel; // 40
    Animator* mAnimator; // 44
    bool mIsUsed; // 48
    u8 unk49[0x3];
    s32 mJoint; // 4C
    SpringAngle mSwing; // 50
    sead::Vector3f mJointPosition; // 58
    sead::Vector3f mPrevJointPosition; // 64
    sead::Vector3f mPrevVelocity; // 70
    CollisionShapeSphere mShape; // 7C
    Collider mCollider; // D8
};
