#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyShotKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjEnemyFireBallDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class GuardContact;
class ObjEnemyFireBall;
struct S_003165A0_2C;
struct S_003167D4;
struct S_00664D94;
struct S_ObjEnemyFireBall_40C;
struct S_ObjEnemyFireBall_4BC;
class Shadow;

// 0x4 bytes, as far as is known
struct S_003167D4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_ObjEnemyFireBall_40C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_00664D94
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x2 bytes, as far as is known
struct S_003165A0_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_ObjEnemyFireBall_4BC
{
    u8 unk0[0x4];
};

// A ball of fire or ice that an enemy shoots straight ahead.
// 0x4cc bytes
class ObjEnemyFireBall : public Actor
{
public:
    enum State {
        cState_Shot = 0,
        cState_Delete = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjEnemyFireBall, Actor);
    ObjEnemyFireBall(ActorParam* param); // 00316CD0
    ~ObjEnemyFireBall(); // 00317340
    virtual void calc(); // 00316920 v1C
    virtual f32* getMatrix(); // v4C
    virtual sead::Vector3f* getScale(); // v50
    bool onHit(ContactInfo* contact); // 003165A0
    void executeDelete(); // 003165EC
    void exitShot(s32 next); // 003165F0
    void enterShot(); // 003165F4
    void exitDelete(s32 next); // 00316710
    void enterDelete(); // 00316714
    bool onMoveContact(ContactInfo* contact); // 0031688C
    bool onAttackContact(ContactInfo* contact); // 003169F0
    void executeShot(); // 00316A40

    StateMachine<ObjEnemyFireBall> mStateMachine; // 40C
    CollisionShape* mShape; // 430
    Collider* mCollider; // 434
    Shadow* mShadow; // 438
    s32 unk43C; // 43C
    u8 unk440[0x4];
    ObjEnemyFireBallDelegate mMoveDelegate; // 444
    ObjEnemyFireBallDelegate mAttackDelegate; // 454
    ObjEnemyFireBallDelegate mHitDelegate; // 464
    GuardContact* mGuardContact; // 474
    f32 mRadius; // 478
    EnemyShotKind mKind; // 47C
    sead::Vector3f mScale; // 480
    sead::Matrix34f mMatrix; // 48C
    Timer mTimer; // 4BC
    s32 mAngleX; // 4C8
};

inline ObjEnemyFireBall::~ObjEnemyFireBall()
{

}

void createEnemyShot(sead::Vector3f* position, s32 angle, s32* parentId, EnemyShotKind kind, s32 angleX); // 003167D4
