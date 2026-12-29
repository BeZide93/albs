#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjZoraFireDelegate.hpp"
#include "Actor/Object/ObjZoraFire_40C.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class ObjZoraFire;
struct S_00198A6C__34;
struct S_ObjZoraFire_420;

// 0x4 bytes, as far as is known
struct S_ObjZoraFire_420
{
    u8 unk0[0x4];
};

// 0x6 bytes, as far as is known
struct S_00198A6C__34
{
    u8 unk0[0x4];
    u16 unk4; // 4
};

// The fireball that a Zora spits.
// 0x47c bytes
class ObjZoraFire : public Actor, public ObjZoraFire_40C
{
public:
    enum State {
        cState_AttackPlayer = 0,
        cState_Erase = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjZoraFire, Actor);
    ObjZoraFire(ActorParam* param); // 00198AFC
    ~ObjZoraFire(); // 00199084
    virtual void calc(); // 001989F8 v1C
    virtual bool isInRange(); // 00198814 v34
    virtual bool onMoveContact(ContactInfo* contact); // v4C
    void enterAttackPlayer(); // 00198830
    void executeAttackPlayer(); // 00198730
    void enterErase(); // 001986E0
    void executeErase(); // 001986DC
    static void spawn(sead::Vector3f* position, s32 angle, s32 parentId, f32 groundHeight); // 00198834
    void checkMove(); // 001988CC
    bool onHit(ContactInfo* contact); // 00198A6C

    ContactListenerDelegate mMoveDelegate; // 410
    StateMachine<ObjZoraFire> mStateMachine; // 420
    Collider* mCollider; // 444
    CollisionShape* mShape; // 448
    ObjZoraFireDelegate mHitDelegate; // 44C
    sead::Vector3f mFirstPosition; // 45C
    sead::Vector3f mStep; // 468
    s32 mHitActorId; // 474
    f32 mTargetHeight; // 478
};

extern s32 cActorId_ObjZoraFire;
