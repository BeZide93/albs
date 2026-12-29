#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjTurtleWallDelegate.hpp"
#include "Actor/Object/ObjTurtleWallFlowDelegate.hpp"
#include "Actor/Object/ObjTurtleWallStartDelegate.hpp"
#include "Actor/Object/ObjTurtleWall_40C.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Event/MessageEvent.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class CollisionShapeSphere;
class ContactInfo;
class EaseOutAngle;
class Event;
class NpcTurtleMother;
class ObjTurtleWall;
struct S_00253AA8_444_14;
struct S_00254068_488_0;
struct S_ObjTurtleWall_420;
struct S_ObjTurtleWall_42C;
struct S_ObjTurtleWall_438;
struct S_ObjTurtleWall_43C;
struct S_ObjTurtleWall_440;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjTurtleWall_420
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_00254068_488_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x20 bytes, as far as is known
struct S_ObjTurtleWall_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x58 bytes, as far as is known
struct S_ObjTurtleWall_438
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x8];
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
};

// 0x20 bytes, as far as is known
struct S_00253AA8_444_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x58 bytes, as far as is known
struct S_ObjTurtleWall_440
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x8];
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
};

// 0x58 bytes, as far as is known
struct S_ObjTurtleWall_43C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x8];
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
};

// The small turtle that is stuck in a wall: comes out when Link comes out of the wall where it is.
// 0x81c bytes
class ObjTurtleWall : public Actor, public ObjTurtleWall_40C
{
public:
    enum State {
        cState_Fall = 0,
        cState_Stop = 1,
        cState_BrokeOut = 2,
        cState_Wait = 4,
        cState_FallWater = 5,
        cState_ParentChase = 6,
        cState_StartEvent = 7,
        cState_Erase = 8,
        cState_GoUpWater = 9,
        cState_GoDownWater = 10,
    };

    SEAD_RTTI_OVERRIDE(ObjTurtleWall, Actor);
    ObjTurtleWall(ActorParam* param); // 002543D0
    ~ObjTurtleWall(); // 00254DDC
    virtual void calc(); // 002541D4 v1C
    virtual void postCalc(s32 result); // 0025362C v20
    virtual void onEventCalc(Event* event); // 00253D78 v28
    void updateModel(); // 002539C8
    void executeParentChase(); // 00253B20
    void executeErase(); // 0025357C
    bool onFlowEvent(s32 kind); // 00253580
    void onFlowStart(); // 00253660
    void executeBrokeOut(); // 0025367C
    void enterFall(); // 00253884
    void enterStop(); // 002538A4
    void enterWait(); // 002538C4
    void executeFallWater(); // 002538C8
    void executeGoUpWater(); // 00253924
    void enterErase(); // 002539B8
    void executeStartEvent(); // 002539C4
    void executeGoDownWater(); // 00253AA8
    void enterBrokeOut(); // 00253C8C
    void enterFallWater(); // 00253E08
    void enterGoUpWater(); // 00253E94
    void enterStartEvent(); // 0025402C
    void enterGoDownWater(); // 00254030
    void enterParentChase(); // 00254068
    bool onMoveContact(ContactInfo* contact); // 002540A4
    bool onHit(ContactInfo* contact); // 002542A8
    void executeFall(); // 002542D8
    void executeStop(); // 0025433C
    void executeWait(); // 002543A4

    ContactListenerDelegate mListenerDelegate; // 410
    StateMachine<ObjTurtleWall> mStateMachine; // 420
    Animator* mAnimator; // 444
    s32 unk448; // 448
    Timer unk44C; // 44C
    s32 mAngleX; // 458
    CollisionShapeSphere* mShape; // 45C
    ObjTurtleWallDelegate mHitDelegate; // 460
    ObjTurtleWallDelegate mMoveDelegate; // 470
    bool mIsPlayerBehind; // 480
    u8 unk481[0x3];
    EaseOutAngle* mTurnEase; // 484
    ActorModel* mModel; // 488
    Shadow* mShadow; // 48C
    sead::Vector3f mContactNormal; // 490
    sead::Vector3f mGroundMove; // 49C
    sead::Vector3f mLastNormal; // 4A8
    f32 mModelScale; // 4B4
    f32 mBaseY; // 4B8
    NpcTurtleMother* mMother; // 4BC
    sead::Vector3f mRidePosition; // 4C0
    s32 mRideAngle; // 4CC
    MessageEvent mMessageEvent; // 4D0
    CollisionBody mBody; // 79C
    CollisionShape* mBodyShape; // 7E4
    sead::Vector3f mWaterPosition; // 7E8
    bool mIsFlowEventDone; // 7F4
    u8 unk7F5[0x3];
    ObjTurtleWallFlowDelegate mFlowDelegate; // 7F8
    ObjTurtleWallStartDelegate mStartDelegate; // 808
    bool mIsMessageRequested; // 818
    u8 unk819[0x3];
};
