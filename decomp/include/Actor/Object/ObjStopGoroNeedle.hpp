#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjStopGoroNeedleDelegate.hpp"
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
class ObjStopGoroNeedle;
struct S_ObjStopGoroNeedle_458;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjStopGoroNeedle_458
{
    u8 unk0[0x4];
};

// A spiked iron ball that stands still until a rolling one pushes it: then it rolls on into a hole or lava.
// 0x4cc bytes
class ObjStopGoroNeedle : public Actor
{
public:
    enum State {
        cState_Stop = 0,
        cState_Move = 1,
        cState_Fall = 2,
        cState_Lava = 3,
    };

    SEAD_RTTI_OVERRIDE(ObjStopGoroNeedle, Actor);
    ObjStopGoroNeedle(ActorParam* param); // 0033FA2C
    ~ObjStopGoroNeedle(); // 003402A4
    virtual void calc(); // 0033F334 v1C
    void updateRotation(); // 0033EBEC
    void enterStop(); // 0033EDE8
    bool onMoveContact(ContactInfo* contact); // 0033EE60
    bool onHit(ContactInfo* contact); // 0033F118
    void move(); // 0033F55C
    void executeStop(); // 0033FA28
    void enterMove(); // 0015067C
    void executeMove(); // 0033F908
    void enterFall(); // 0033ED18
    void executeFall(); // 0033F830
    void enterLava(); // 0033ED1C
    void executeLava(); // 0033F8D4

    ActorModel* mModel; // 40C
    Shadow* mShadow; // 410
    Collider* mCollider; // 414
    CollisionShape* mShape; // 418
    HitInfo* mHit; // 41C
    CollisionShape* mBodyShape; // 420
    CollisionBody* mCollisionBody; // 424
    sead::Vector3f mShapeOffset; // 428
    f32 mRadius; // 434
    ObjStopGoroNeedleDelegate mHitDelegate; // 438
    ObjStopGoroNeedleDelegate mMoveDelegate; // 448
    StateMachine<ObjStopGoroNeedle> mStateMachine; // 458
    f32 unk47C; // 47C
    sead::Vector3f mLastMovePosition; // 480
    sead::Vector3f mGroundNormal; // 48C
    sead::Vector3f mWallNormal; // 498
    sead::Vector3f mRollDirection; // 4A4
    sead::Quatf mRotation; // 4B0
    s32 unk4C0; // 4C0
    s32 mHitCooldown; // 4C4
    f32 mLavaY; // 4C8
};

extern s32 cActorId_MojCubeBreak;
extern sead::Vector3f sObjStopGoroNeedleNoPush[2];
extern sead::Quatf sIdentityQuat;
