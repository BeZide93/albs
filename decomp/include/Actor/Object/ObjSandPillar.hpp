#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjSandPillarDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CameraEvent;
class CollisionBody;
class CollisionShape;
class ObjSandPillar;
struct S_0049F6DC_8;
struct S_ObjSandPillar_41C;
struct S_ObjSandPillar_468;
struct S_ObjSandPillar_474;
struct S_ObjSandPillar_4A4;

// 0x4 bytes, as far as is known
struct S_ObjSandPillar_4A4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjSandPillar_41C
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_ObjSandPillar_468
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_0049F6DC_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjSandPillar_474
{
    u8 unk0[0x4];
};

// A pillar of sand that rises from the ground, stands for a while and breaks.
// 0x4a8 bytes
class ObjSandPillar : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Exist = 1,
        cState_DestroyWait = 2,
        cState_Destroy = 3,
    };

    SEAD_RTTI_OVERRIDE(ObjSandPillar, Actor);
    ObjSandPillar(ActorParam* param); // 00250DD4
    ~ObjSandPillar(); // 0025189C
    virtual void calc(); // 00250BD0 v1C
    virtual bool onContact(); // 00250BC8 v4C
    void setUpBody(CollisionBody* body, CollisionShape* shape, s32 code); // 0024FC98
    void removeBodies(); // 0024FED0
    void updateModel(); // 002500F4
    void removeBodiesUnderOwner(); // 002507E0
    void enterWait(); // 0024FE8C
    void executeWait(); // 00250C60
    void enterExist(); // 0024FF24
    void executeExist(); // 0024FB38
    void enterDestroyWait(); // 002506A4
    void executeDestroyWait(); // 0025053C
    void enterDestroy(); // 00250588
    void executeDestroy(); // 0024FD74
    void destroy(); // 0024FE90
    static s32 create(s32 rodId, sead::Vector3f* position, s32 delay, s32 isLong, f32 sizeX, f32 sizeZ, f32 sizeY); // 00250A30
    void releaseBodies(bool isPlayers); // 002507AC
    bool isStanding(); // 00537270
    bool contains(sead::Vector3f* position); // 005373A0
    bool requestBreak(); // 002508EC
    void addActorsTo(CameraEvent* event); // 002506A8

    ObjSandPillarDelegate mBodyDelegate; // 40C
    StateMachine<ObjSandPillar> mStateMachine; // 41C
    sead::Vector3f mSize; // 440
    sead::Vector3f mRodPosition; // 44C
    s32 mRodAngle; // 458
    CollisionBody* mBody; // 45C
    CollisionShape* mShape; // 460
    CollisionShape* mBreakShape; // 464
    CollisionBody* mRiseBody; // 468
    CollisionShape* mRiseShape; // 46C
    s32 mRodId; // 470
    Timer mStartTimer; // 474
    ActorModel* mModel; // 480
    Animator* mRiseAnimator; // 484
    Animator* mAnimator; // 488
    bool mIsRiseMeshVisible; // 48C
    u8 unk48D[0x1];
    bool mHasBody; // 48E
    bool mHasRiseBody; // 48F
    bool mIsBroken; // 490
    bool mIsBreakRequested; // 491
    bool mIsBreaking; // 492
    bool mIsRisen; // 493
    bool mIsLong; // 494
    bool mIsPlayers; // 495
    u8 unk496[0x2];
    f32 mRiseBodyRate; // 498
    bool mIsUnderPlayer; // 49C
    u8 unk49D; // 49D
    bool mIsInterrupted; // 49E
    u8 unk49F[0x1];
    s32 mOwnerId; // 4A0
    s32 mFrameCounter; // 4A4
};

void insertListNodeFirst(sead::ListImpl* list, sead::ListNode* node); // 0049F6DC
