#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjOctorokRockDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class ObjOctorokRock;
struct S_00289120;
struct S_ObjOctorokRock_40C;
struct S_ObjOctorokRock_46C;

// 0x4 bytes, as far as is known
struct S_ObjOctorokRock_40C
{
    u8 unk0[0x4];
};

// 0x430 bytes, as far as is known
struct S_00289120
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x20];
    StateMachine<ObjOctorokRock> unk40C; // 40C
};

// 0x4 bytes, as far as is known
struct S_ObjOctorokRock_46C
{
    u8 unk0[0x4];
};

// The rock that an Octorok spits.
// 0x488 bytes
class ObjOctorokRock : public Actor
{
public:
    enum State {
        cState_Move = 0,
        cState_Break = 1,
        cState_Idle = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjOctorokRock, Actor);
    ObjOctorokRock(ActorParam* param); // 002898AC
    ~ObjOctorokRock(); // 00289F0C
    virtual bool preCalc(); // 00288D68 v18
    virtual void calc(); // 002892AC v1C
    bool onHit(ContactInfo* contact); // 00288C80
    void enterMove(); // 00288EAC
    bool onAttackContact(ContactInfo* contact); // 00289404
    void executeMove(); // 00289734
    void enterBreak(); // 002890E4
    void executeBreak(); // 00288C88
    void enterIdle(); // 00288E4C
    void executeIdle(); // 00289658
    void exitIdle(s32 next); // 00288E24
    bool shoot(sead::Vector3f* position, s32 angle, s32 ownerId); // 00289120

    StateMachine<ObjOctorokRock> mStateMachine; // 40C
    Collider* mCollider; // 430
    CollisionShape* mShape; // 434
    ObjOctorokRockDelegate mHitDelegate; // 438
    ObjOctorokRockDelegate mAttackDelegate; // 448
    ActorModel* mModel; // 458
    s32 mRollAngle; // 45C
    Timer mTimer; // 460
    Timer mIdleTimer; // 46C
    sead::Vector3f mMoveOffset; // 478
    bool mStartsInWall; // 484
    u8 unk485[0x3];
};

void addOctorokRock(sead::ListImpl* rocks, ObjOctorokRock* rock); // 003AE524

extern s32 cActorId_ObjOctorokRock;
