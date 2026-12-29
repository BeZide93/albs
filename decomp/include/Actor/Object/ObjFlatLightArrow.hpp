#pragma once

#include "Actor/Actor.hpp"
#include "Actor/ActorHeap.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjFlatLightArrowDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class ObjFlatLightArrow;
struct S_005527F8;
struct S_005527F8_;
struct S_005527F8__;
struct S_005528F0;
struct S_005528F0_;
struct S_ObjFlatLightArrow_40C;
struct S_ObjFlatLightArrow_474;
struct S_ObjFlatLightArrow_520;
class WallTracer;
namespace xlink { class EventELink; }

// 0x4 bytes, as far as is known
struct S_ObjFlatLightArrow_40C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_005527F8_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_005527F8__
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x4010 bytes, as far as is known
struct S_005527F8
{
    f32 unk0; // 0
    f32 unk4; // 4
    sead::Vector3f unk8; // 8
    xlink::EventELink* unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    S_005527F8_ unk40; // 40
    sead::Vector3f unk4C; // 4C
    sead::Vector3f unk58; // 58
    u8 unk64[0xc];
    sead::Vector3f unk70; // 70
    sead::Vector3f unk7C; // 7C
    S_005527F8__ unk88; // 88
    u8 unk94[0x3f7c];
};

// 0xc bytes, as far as is known
struct S_005528F0_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_ObjFlatLightArrow_474
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjFlatLightArrow_520
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_005528F0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// The arrow of light that flies along the wall in the last fight.
// 0x52c bytes
class ObjFlatLightArrow : public Actor
{
public:
    enum State {
        cState_PreShot = 0,
        cState_Shot = 1,
        cState_Hit = 2,
        cState_Balance = 3,
        cState_Reflect = 4,
        cState_Delete = 5,
    };

    SEAD_RTTI_OVERRIDE(ObjFlatLightArrow, Actor);
    ObjFlatLightArrow(ActorParam* param); // 0033D494
    ~ObjFlatLightArrow(); // 0033DB2C
    virtual void calc(); // 0033D074 v1C
    void executeDelete(); // 0033BB30
    void executeBalance(); // 0033BB44
    void exitHit(s32 next); // 0033BBB0
    void enterHit(); // 0033BBB4
    void executePreShot(); // 0033BBD8
    void executeReflect(); // 0033BC78
    void exitShot(s32 next); // 0033BE60
    void enterShot(); // 0033BEDC
    void exitDelete(s32 next); // 0033C270
    void enterDelete(); // 0033C274
    void exitBalance(s32 next); // 0033C290
    void exitPreShot(s32 next); // 0033C370
    void exitReflect(s32 next); // 0033C374
    void enterBalance(); // 0033C394
    void enterPreShot(); // 0033C444
    void enterReflect(); // 0033C504
    void moveOnWall(); // 0033C524
    void placeEffect(xlink::HandleELink* effect, f32 degreesAhead); // 0033CA24
    void createModels(); // 0033CB1C
    void executeHit(); // 0033D338
    bool filterHit(ContactInfo* contact); // 0033D35C
    void executeShot(); // 0033D3A4
    void getWallPoint(sead::Vector3f* outPosition, sead::Vector3f* outNormal, sead::Vector3f* outDirection); // 005527F8
    void getRingPoint(sead::Vector3f* outPosition, sead::Vector3f* outNormal, sead::Vector3f* outDirection, f32 degreesAhead); // 005528F0
    bool hit(); // 0033BA80
    bool startBalance(); // 0033C188
    bool reflect(); // 0033C1B4
    bool endEvent(); // 0033CF78
    bool startEvent(); // 0033CF40
    f32 getWallSpeed(); // 00552C88
    static void spawn(sead::Vector3f* position, sead::Vector3f* direction); // 0033CFB0

    StateMachine<ObjFlatLightArrow> mStateMachine; // 40C
    ActorHeap mModelHeap; // 430
    ActorHeap mTracerHeap; // 434
    Animator* mLineAnimator; // 438
    ActorModel* mModel; // 43C
    WallTracer* mWallTracer; // 440
    sead::Vector3f mWallPosition; // 444
    sead::Vector3f mPrevWallPosition; // 450
    bool mIsOnWall; // 45C
    bool mIsStarted; // 45D
    u8 unk45E[0x2];
    f32 unk460; // 460
    sead::Vector3f mDirection; // 464
    bool mJittersTrace; // 470
    u8 unk471[0x3];
    Timer mStateTimer; // 474
    CollisionShape* mShape; // 480
    Collider mCollider; // 484
    ObjFlatLightArrowDelegate mHitDelegate; // 4E8
    s32 mBossId; // 4F8
    xlink::HandleELink mLocusEffect; // 4FC
    xlink::HandleELink mGuardEffect; // 504
    s32 mSpinAngle; // 50C
    s32 mSpinSpeed; // 510
    bool mIsReflected; // 514
    u8 unk515[0x3];
    f32 mBalanceSpeed; // 518
    f32 mBalanceSpeedY; // 51C
    Timer mRiseTimer; // 520
};

extern s32 cActorId_EnemyMediumGanon;
