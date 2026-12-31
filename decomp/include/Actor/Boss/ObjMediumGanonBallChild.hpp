#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Boss/ObjMediumGanonBallChildDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class ObjMediumGanonBallChild;
struct S_003AD394;
struct S_003AD394_;
struct S_ObjMediumGanonBallChild_40C;
struct S_ObjMediumGanonBallChild_454;
struct S_ObjMediumGanonBallChild_460;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonBallChild_40C
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_003AD394_
{
    u8 unk0[0x24];
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x430 bytes, as far as is known
struct S_003AD394
{
    u8 unk0[0x50];
    s32 unk50; // 50
    u8 unk54[0x3b8];
    StateMachine<ObjMediumGanonBallChild> unk40C; // 40C
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonBallChild_460
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonBallChild_454
{
    u8 unk0[0x4];
};

// One of the five small balls that a ball of Yuga Ganon breaks into when it hits the boss.
// 0x4c0 bytes
class ObjMediumGanonBallChild : public Actor
{
public:
    enum State {
        cState_Attack = 0,
        cState_Delete = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjMediumGanonBallChild, Actor);
    ObjMediumGanonBallChild(ActorParam* param); // 003AD40C
    ~ObjMediumGanonBallChild(); // 003ADA28
    virtual void calc(); // 003AD198 v1C
    void enterAttack(); // 003ACFC8
    void executeAttack(); // 003ACDD8
    void exitAttack(s32 next); // 003ACFC0
    void enterDelete(); // 003AD048
    void executeDelete(); // 003ACFB4
    void exitDelete(s32 next); // 003ACFC4
    bool onContact(ContactInfo* contact); // 003AD394

    StateMachine<ObjMediumGanonBallChild> mStateMachine; // 40C
    s32 mIsTimeUp; // 430
    Collider* mCollider; // 434
    CollisionShape* mShape; // 438
    Shadow* mShadow; // 43C
    ObjMediumGanonBallChildDelegate mOwnContactDelegate; // 440
    u8 unk450[0x4];
    Timer mLifeTimer; // 454
    Timer mSlowdownTimer; // 460
    Timer unk46C; // 46C
    sead::Vector3f mCollisionOffset; // 478
    sead::Vector3f unk484; // 484
    sead::Vector3f mShadowScale; // 490
    sead::Color4f mColor; // 49C
    xlink::HandleELink mBallEffect; // 4AC
    f32 mSpeed; // 4B4
    f32 mPlayerHeight; // 4B8
    bool mHasHitWall; // 4BC
    u8 unk4BD[0x3];
};

extern f32 cColorElementMax;
extern f32 cColorElementMin;
