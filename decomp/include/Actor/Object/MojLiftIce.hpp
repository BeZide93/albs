#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojLiftIceDelegate.hpp"
#include "Actor/Object/MojLiftIceTouchDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MojLiftIce;
class RailMover;
struct S_00139B44;
struct S_MojLiftIce_410;
struct S_MojLiftIce_41C;
struct S_MojLiftIce_41C_0;
struct S_MojLiftIce_428;
struct S_MojLiftIce_430;
struct S_MojLiftIce_468;
struct S_MojLiftIce_474;

// 0x4 bytes, as far as is known
struct S_00139B44
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_MojLiftIce_410
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_MojLiftIce_41C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_MojLiftIce_468
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojLiftIce_474
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_MojLiftIce_430
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojLiftIce_41C
{
    S_MojLiftIce_41C_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojLiftIce_428
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Floe of ice on a rail: fire makes it smaller and it grows back later.
// 0x4a4 bytes
class MojLiftIce : public Actor
{
public:
    enum State {
        cState_Wait = 0,
    };

    SEAD_RTTI_OVERRIDE(MojLiftIce, Actor);
    MojLiftIce(ActorParam* param); // 0013A340
    ~MojLiftIce(); // 0013AA34
    virtual void calc(); // 00139CF0 v1C
    void enterWait(); // 00139B24
    bool onHit(ContactInfo* contact); // 00139B28
    void onTouch(s32* actorId, bool isTouching); // 00139B44
    void executeWait(); // 0013A33C

    s32 unk40C; // 40C
    StateMachine<MojLiftIce> mStateMachine; // 410
    ActorModel* mModel; // 434
    RailMover* mRailMover; // 438
    CollisionBody* mCollisionBody; // 43C
    CollisionShape* mShape; // 440
    HitInfo* mHit; // 444
    MojLiftIceDelegate mHitDelegate; // 448
    MojLiftIceTouchDelegate mTouchDelegate; // 458
    Timer mGrowTimer; // 468
    Timer mMeltTimer; // 474
    f32 mRadius; // 480
    f32 mTargetRadius; // 484
    xlink::HandleELink mWaitEffect; // 488
    xlink::HandleELink mMeltEffect; // 490
    xlink::HandleELink mRevivalEffect; // 498
    bool mIsHitByFire; // 4A0
    bool mIsMelting; // 4A1
    bool mIsHitByIce; // 4A2
    u8 unk4A3[0x1];
};
