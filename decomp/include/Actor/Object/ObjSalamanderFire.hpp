#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjSalamanderFireDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class HitInfo;
class ObjSalamanderFire;
struct S_ObjSalamanderFire_40C;
struct S_ObjSalamanderFire_450;

// 0x4 bytes, as far as is known
struct S_ObjSalamanderFire_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjSalamanderFire_450
{
    u8 unk0[0x4];
};

// Fire that a Salamander leaves: it burns until its time is over or until ice, a tornado or something else puts it out.
// 0x45c bytes
class ObjSalamanderFire : public Actor
{
public:
    enum State {
        cState_Fire = 0,
        cState_Erase = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjSalamanderFire, Actor);
    ObjSalamanderFire(ActorParam* param); // 0033E710
    ~ObjSalamanderFire(); // 0033EBE8
    virtual void calc(); // 0033E56C v1C
    bool onHit(ContactInfo* contact); // 0033E54C
    void enterFire(); // 0033E55C
    void executeFire(); // 0033E5E4
    void enterErase(); // 0033E560
    void executeErase(); // 0033E548

    StateMachine<ObjSalamanderFire> mStateMachine; // 40C
    Collider* mCollider; // 430
    CollisionShape* mHitShape; // 434
    CollisionShape* mAttackShape; // 438
    HitInfo* mHit; // 43C
    ObjSalamanderFireDelegate mHitDelegate; // 440
    Timer mLifeTimer; // 450
};
