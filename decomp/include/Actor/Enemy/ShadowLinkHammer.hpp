#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_001D9C50_444;
struct S_C_006E74B4_10;
class ShadowLinkHammer;

// 0x4 bytes, as far as is known
struct S_C_006E74B4_10
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_001D9C50_444
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// The hammer of the shadow Link: hits with the head of its model and sends out a shock wave.
// 0x100 bytes, as far as is known
class ShadowLinkHammer : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkHammer(EnemyShadowLink* owner); // 0039866C
    virtual void update(); // 003985C8 v00
    virtual void loadModel(); // 00398164 v04
    virtual void onTakeOut(); // 00398640 v08
    virtual void updateModel(); // 00398454 v0C
    virtual void use(s16 action); // 00398654 v10
    virtual void onPutAway(); // 003982B8 v14
    virtual void setModelVisible(bool isVisible); // 003985BC v18
    void enterWait(); // 00398420
    void updateMatrix(); // 0039847C
    void executeWait(); // 00398668
    void enterAttack(); // 00398448
    void executeAttack(); // 003982CC
    void exitAttack(s32 next); // 00398434

    StateMachine<ShadowLinkHammer> mStateMachine; // 10
    ActorModel* mModel; // 34
    CollisionShapeSphere mShape; // 38
    Collider mCollider; // 94
    bool mHasHitGround; // F8
    bool mCanMakeShockWave; // F9
    bool mIsColliderOn; // FA
    u8 unkFB[0x1];
    s32 mHitJoint; // FC
};
