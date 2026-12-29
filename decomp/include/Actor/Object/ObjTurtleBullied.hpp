#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjTurtleBulliedFlowDelegate.hpp"
#include "Actor/Object/ObjTurtleBulliedStartDelegate.hpp"
#include "Actor/Object/ObjTurtleBullied_40C.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Event/MessageEvent.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class Event;
class NpcTurtleMother;
class ObjTurtleBullied;
struct S_0031A164_444;
struct S_0031A164_444_14;
struct S_0031A2AC_444;
struct S_0031A2AC_444_14;
struct S_ObjTurtleBullied_420;
struct S_ObjTurtleBullied_42C;
struct S_ObjTurtleBullied_438;
struct S_ObjTurtleBullied_43C;
struct S_ObjTurtleBullied_440;

// 0x18 bytes, as far as is known
struct S_0031A164_444
{
    u8 unk0[0x14];
    S_0031A164_444_14* unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_0031A2AC_444
{
    u8 unk0[0x14];
    S_0031A2AC_444_14* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_ObjTurtleBullied_420
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_ObjTurtleBullied_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x48 bytes, as far as is known
struct S_ObjTurtleBullied_438
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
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
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x20 bytes, as far as is known
struct S_0031A164_444_14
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
struct S_0031A2AC_444_14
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
struct S_ObjTurtleBullied_440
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
struct S_ObjTurtleBullied_43C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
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
    s32 unk40; // 40
    s32 unk44; // 44
};

// The small turtle that is bullied: once its flag says that it is free, it jumps into the lake and goes to its mother.
// 0x7ec bytes
class ObjTurtleBullied : public Actor, public ObjTurtleBullied_40C
{
public:
    enum State {
        cState_Wait = 0,
        cState_Erase = 1,
        cState_JumpReturnLake = 2,
        cState_ParentChase = 3,
        cState_FallWater = 4,
        cState_StartEvent = 5,
        cState_GoUpWater = 6,
        cState_GoDownWater = 7,
        cState_EventWait = 8,
    };

    SEAD_RTTI_OVERRIDE(ObjTurtleBullied, Actor);
    ObjTurtleBullied(ActorParam* param); // 0031A96C
    ~ObjTurtleBullied(); // 0031B1E4
    virtual void calc(); // 0031A878 v1C
    virtual void postCalc(s32 result); // 0031A0A8 v20
    virtual void onEventCalc(Event* event); // 0031A498 v28
    void updateModel(); // 0031A208
    void executeParentChase(); // 0031A324
    void onFlowStart(); // 0031A0DC
    bool onFlowEvent(s32 kind); // 00319FA8
    void enterWait(); // 0031A0F4
    void executeWait(); // 0031A968
    void enterErase(); // 0031A1F8
    void executeErase(); // 00319FA4
    void enterJumpReturnLake(); // 0031A804
    void executeJumpReturnLake(); // 0031A710
    void enterParentChase(); // 0031A7E8
    void enterFallWater(); // 0031A524
    void executeFallWater(); // 0031A110
    void enterStartEvent(); // 0031A70C
    void executeStartEvent(); // 0031A204
    void enterGoUpWater(); // 0031A57C
    void executeGoUpWater(); // 0031A164
    void enterGoDownWater(); // 0031A7B0
    void executeGoDownWater(); // 0031A2AC
    void enterEventWait(); // 0031A520
    void executeEventWait(); // 0031A10C

    ContactListenerDelegate mListenerDelegate; // 410
    StateMachine<ObjTurtleBullied> mStateMachine; // 420
    Animator* mAnimator; // 444
    Timer unk448; // 448
    ActorModel* mModel; // 454
    sead::Vector3f mLakePosition; // 458
    NpcTurtleMother* mMother; // 464
    sead::Vector3f mRidePosition; // 468
    s32 mRideAngle; // 474
    f32 mModelScale; // 478
    MessageEvent mMessageEvent; // 47C
    CollisionBody mBody; // 748
    CollisionShape* mShape; // 790
    CurveWalk unk794; // 794
    bool mIsFlowEventDone; // 7C4
    u8 unk7C5[0x3];
    ObjTurtleBulliedFlowDelegate mFlowDelegate; // 7C8
    ObjTurtleBulliedStartDelegate mStartDelegate; // 7D8
    bool mIsMessageRequested; // 7E8
    u8 unk7E9[0x3];
};

extern sead::SafeString sObjTurtleBulliedAnimNames[7];
