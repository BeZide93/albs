#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/ObjTurtleTurnDelegate.hpp"
#include "Actor/Object/ObjTurtleTurnFlowDelegate.hpp"
#include "Actor/Object/ObjTurtleTurnStartDelegate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Event/MessageEvent.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionShapeSphere;
class ContactInfo;
class Event;
class NpcTurtleMother;
class ObjTurtleTurn;
struct S_002521B8_4F8_14;
struct S_00252384_4F8_14;
struct S_002528FC_4F4_0;
struct S_ObjTurtleTurn_4FC;
struct S_ObjTurtleTurn_508;
struct S_ObjTurtleTurn_514;
struct S_ObjTurtleTurn_518;
struct S_ObjTurtleTurn_51C;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjTurtleTurn_4FC
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_002528FC_4F4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_ObjTurtleTurn_514
{
    f32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x40];
};

// 0x20 bytes, as far as is known
struct S_ObjTurtleTurn_508
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x20 bytes, as far as is known
struct S_002521B8_4F8_14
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

// 0x20 bytes, as far as is known
struct S_00252384_4F8_14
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

// 0x48 bytes, as far as is known
struct S_ObjTurtleTurn_51C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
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
};

// 0x48 bytes, as far as is known
struct S_ObjTurtleTurn_518
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// The small turtle that lies on its back: Link lifts it and throws it to the water, where it goes to its mother.
// 0x8d0 bytes
class ObjTurtleTurn : public CarryObject
{
public:
    enum State {
        cState_Wait = 0,
        cState_Lifted = 1,
        cState_Thrown = 2,
        cState_Hide = 3,
        cState_FallWater = 4,
        cState_ParentChase = 5,
        cState_StartEvent = 6,
        cState_GoUpWater = 7,
        cState_GoDownWater = 8,
    };

    SEAD_RTTI_OVERRIDE(ObjTurtleTurn, CarryObject);
    ObjTurtleTurn(ActorParam* param); // 00252C84
    ~ObjTurtleTurn(); // 00253530
    virtual void calc(); // 00252A14 v1C
    virtual void postCalc(s32 result); // 002520C8 v20
    virtual void onEventCalc(Event* event); // 002525F4 v28
    virtual s32 getAction(ActionInfo* info); // 00537568 v4C
    virtual bool onLift(s32 carrierId); // 00252B98 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 00252B6C v5C
    void enterWait(); // 00252124
    void executeParentChase(); // 002523FC
    void updateModel(); // 00252578
    bool onMoveContact(ContactInfo* contact); // 00252940
    void executeWait(); // 00252BC8
    void onFlowStart(); // 0030A1E0
    bool onFlowEvent(s32 kind); // 00251E4C
    void executeLifted(); // 00251F00
    void executeThrown(); // 00251F44
    void enterHide(); // 002520FC
    void executeFallWater(); // 00252160
    void executeGoUpWater(); // 002521B8
    void enterLifted(); // 0025224C
    void enterThrown(); // 00252288
    void executeStartEvent(); // 00252380
    void executeGoDownWater(); // 00252384
    void enterFallWater(); // 00252688
    void enterGoUpWater(); // 00252728
    void enterStartEvent(); // 002528C0
    void enterGoDownWater(); // 002528C4
    void enterParentChase(); // 002528FC
    void executeHide(); // 00252BC4

    ActorModel* mTurtleModel; // 4F4
    Animator* mAnimator; // 4F8
    StateMachine<ObjTurtleTurn> mStateMachine; // 4FC
    Shadow* mShadow; // 520
    s32 unk524; // 524
    sead::Vector3f mContactNormal; // 528
    sead::Vector3f mGroundMove; // 534
    sead::Vector3f mThrowTarget; // 540
    f32 mBaseY; // 54C
    f32 mModelScale; // 550
    CollisionShapeSphere* mShape; // 554
    ObjTurtleTurnDelegate mMoveDelegate; // 558
    s32 unk568; // 568
    u8 unk56C[0x4];
    s32 mAngleX; // 570
    NpcTurtleMother* mMother; // 574
    sead::Vector3f mRidePosition; // 578
    s32 mRideAngle; // 584
    MessageEvent mMessageEvent; // 588
    CollisionBody mBody; // 854
    sead::Vector3f mWaterPosition; // 89C
    bool mIsFlowEventDone; // 8A8
    u8 unk8A9[0x3];
    ObjTurtleTurnFlowDelegate mFlowDelegate; // 8AC
    ObjTurtleTurnStartDelegate mStartDelegate; // 8BC
    bool mIsMessageRequested; // 8CC
    u8 unk8CD[0x3];
};

void func_00520FA4(); // 00520FA4
