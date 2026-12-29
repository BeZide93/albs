#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyStalDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class HitInfo;

// A skull that pretends to be an ordinary one until somebody touches it, then hops after the player.
// 0x8f4 bytes
class EnemyStal : public EnemyBase
{
public:
    enum State {
        cState_Fake = 0,
        cState_Move = 1,
        cState_Attack = 2,
        cState_Reaction = 3,
        cState_Die = 4,
    };

    SEAD_RTTI_OVERRIDE(EnemyStal, EnemyBase);
    EnemyStal(ActorParam* param); // 0050109C
    ~EnemyStal(); // 00501504
    virtual void calc(); // 00500ED8 v1C
    virtual f32 getDamageRate(HitInfo* hit); // 00500E60 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00500EC8 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00500EA0 v60
    void enterFake(); // 00500D58
    void executeFake(); // 00500FF4
    void enterMove(); // 00500D90
    void executeMove(); // 00501010
    void enterAttack(); // 00500E7C
    void executeAttack(); // 00500C48
    void enterReaction(); // 00500E9C
    void executeReaction(); // 00500DCC
    void enterDie(); // 00500D50
    void executeDie(); // 00500FE4
    bool onWakeContact(ContactInfo* contact); // 00500E24

    StateMachine<EnemyStal> mStateMachine; // 8BC
    EnemyStalDelegate mWakeDelegate; // 8E0
    f32 mSpeed; // 8F0
};
