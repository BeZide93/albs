#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalfosBoneDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;

// The bone that a Stalfos throws. It hurts the player, or flies off when it is hit.
// 0x914 bytes
class EnemyStalfosBone : public EnemyBase
{
public:
    enum State {
        cState_Move = 0,
        cState_Free = 1,
        cState_Die = 2,
    };

    SEAD_RTTI_OVERRIDE(EnemyStalfosBone, EnemyBase);
    EnemyStalfosBone(ActorParam* param); // 002FB544
    ~EnemyStalfosBone(); // 002FB968
    virtual void calc(); // 002FB140 v1C
    void executeMove(); // 002FB4EC
    void enterMove(); // 002FB0FC
    void enterFree(); // 002FB054
    void executeFree(); // 002FB33C
    void enterDie(); // 002FB00C
    void executeDie(); // 002FB32C
    bool onAttackContact(ContactInfo* contact); // 002FAF84
    bool onWallContact(ContactInfo* contact); // 002FB310

    StateMachine<EnemyStalfosBone> mStateMachine; // 8BC
    EnemyStalfosBoneDelegate mCollideDelegate; // 8E0
    EnemyStalfosBoneDelegate mGuardContactDelegate; // 8F0
    sead::Vector3f mBounceDirection; // 900
    f32 mBounceHeight; // 90C
    bool mIsHit; // 910
    u8 unk911[0x3];
};
