#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjCreepeeBombDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class ObjCreepeeBomb;
struct S_002862E4_;
struct S_ObjCreepeeBomb_40C;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjCreepeeBomb_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002862E4_
{
    s32 unk0; // 0
};

// The bomb that a Creepee throws.
// 0x464 bytes
class ObjCreepeeBomb : public Actor
{
public:
    enum State {
        cState_Move = 0,
        cState_Explosion = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjCreepeeBomb, Actor);
    ObjCreepeeBomb(ActorParam* param); // 00286658
    ~ObjCreepeeBomb(); // 00286BD8
    virtual bool preCalc(); // 0028610C v18
    virtual void calc(); // 002863A4 v1C
    void enterMove(); // 0028614C
    bool onMoveContact(ContactInfo* contact); // 00286388
    bool onAttackContact(ContactInfo* contact); // 002864D4
    void executeMove(); // 00286548
    void enterExplosion(); // 00286298
    void executeExplosion(); // 00286284

    StateMachine<ObjCreepeeBomb> mStateMachine; // 40C
    Collider* mCollider; // 430
    CollisionShape* mShape; // 434
    ObjCreepeeBombDelegate mAttackDelegate; // 438
    ObjCreepeeBombDelegate mMoveDelegate; // 448
    ActorModel* mModel; // 458
    Shadow* mShadow; // 45C
    bool mHasHitIron; // 460
    u8 unk461[0x3];
};

void spawnCreepeeBomb(sead::Vector3f* position, s32* angle, s32 parentId, bool isIce); // 002862E4

extern s32 cActorId_ObjCreepeeBomb;
extern s32 cActorId_ObjIceCreepeeBomb;
