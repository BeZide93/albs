#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjMedusaDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class ObjMedusa;
struct S_00516118_2C;
struct S_ObjMedusa_414;
struct S_ObjMedusa_454;

// 0x4 bytes, as far as is known
struct S_ObjMedusa_414
{
    u8 unk0[0x4];
};

// 0x2 bytes, as far as is known
struct S_00516118_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_ObjMedusa_454
{
    u8 unk0[0x4];
};

// A Medusa statue: shoots a ball at the player at a fixed interval while it is in view; ice stops it for a while.
// 0x480 bytes
class ObjMedusa : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Stop = 1,
        cState_Recover = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjMedusa, Actor);
    ObjMedusa(ActorParam* param); // 005164EC
    ~ObjMedusa(); // 00516F20
    virtual void calc(); // 00516258 v1C
    bool onHit(ContactInfo* contact); // 00516118
    void enterWait(); // 0051614C
    void updateModel(); // 00516174
    void executeWait(); // 00516330
    void enterStop(); // 0014ED50
    void executeStop(); // 00516304
    void enterRecover(); // 00516218
    void executeRecover(); // 00515F40

    ActorModel* mModel; // 40C
    CollisionBody* mBody; // 410
    StateMachine<ObjMedusa> mStateMachine; // 414
    HitInfo* mHit; // 438
    ObjMedusaDelegate mHitDelegate; // 43C
    CollisionShape* mShape; // 44C
    Collider* mCollider; // 450
    Timer mShotTimer; // 454
    sead::Vector3f mShakeOffset; // 460
    Timer mRecoverTimer; // 46C
    s32 mShakeAngle; // 478
    f32 mShakeRate; // 47C
};

extern sead::Vector3f sObjMedusaShotOffset;
