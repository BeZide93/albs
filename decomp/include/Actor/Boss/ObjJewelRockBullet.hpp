#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Boss/ObjJewelRockBulletDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class ObjJewelRockBullet;
struct S_0035E240;
struct S_0035E240_;
struct S_0035E240__;
struct S_ObjJewelRockBullet_40C;
class Shadow;

// 0xc bytes, as far as is known
struct S_0035E240
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0035E240_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0035E240__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_ObjJewelRockBullet_40C
{
    u8 unk0[0x4];
};

// A splinter that EnemyJewelRock shoots at the player.
// 0x458 bytes
class ObjJewelRockBullet : public Actor
{
public:
    enum State {
        cState_Move = 0,
        cState_Erase = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjJewelRockBullet, Actor);
    ObjJewelRockBullet(ActorParam* param); // 0035E484
    ~ObjJewelRockBullet(); // 0035E954
    virtual void calc(); // 0035E2E4 v1C
    void executeErase(); // 0035E004
    void exitMove(s32 next); // 0035E010
    void enterMove(); // 0035E020
    void enterErase(); // 0035E1F8
    bool onHit(ContactInfo* contact); // 0035E210
    void move(); // 0035E368
    void executeMove(); // 0035E40C

    StateMachine<ObjJewelRockBullet> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionShape* mShape; // 434
    Collider* mCollider; // 438
    Shadow* mShadow; // 43C
    s32 mAngleX; // 440
    f32 mMinHeight; // 444
    ObjJewelRockBulletDelegate mHitDelegate; // 448
};

void spawnJewelRockBullet(sead::Vector3f* position, s32* angle, s32* parentId); // 0035E240

extern s32 cActorId_EnemyJewelRock;
extern s32 sJewelRockBulletMaxPitch;
