#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Object/KinStaKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjKinStaContactDelegate.hpp"
#include "Actor/Object/ObjKinStaDelegate.hpp"
#include "Actor/Object/ObjKinSta_478.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class CurveWalk;
class EaseOutAngle;
class Event;
class ObjKinSta;
struct S_0037BB40_;
struct S_0037BB40__;
struct S_0037BB90_;
struct S_00513744_2C;
struct S_005137BC_4B4;
struct S_005137BC_4B4_14;
struct S_00513B74_;
struct S_00514AA0_2C;
struct S_ObjKinSta_48C;
struct S_ObjKinSta_4D0;
class Shadow;

// 0xc bytes, as far as is known
struct S_0037BB40_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Walks to a place in a curve: it sets off to one side, and turns to the target as the speed to the side goes down.
// 0x30 bytes, as far as is known
class CurveWalk
{
public:
    CurveWalk(); // 0037BCCC
    void start(sead::Vector3f* position, sead::Vector3f* target, s32 angle, f32 speed, f32 sideDamping); // 0037BB40
    void update(sead::Vector3f* outPosition, s32* outAngle); // 0037BB90
    bool isAtTarget(); // 00559B08

    sead::Vector3f mPosition; // 0
    sead::Vector3f mTarget; // C
    sead::Vector3f mSideDirection; // 18
    f32 mSpeed; // 24
    f32 mSideDamping; // 28
    f32 mSideSpeed; // 2C
};

// 0xc bytes, as far as is known
struct S_0037BB40__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0037BB90_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_ObjKinSta_48C
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_005137BC_4B4
{
    u8 unk0[0x14];
    S_005137BC_4B4_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_005137BC_4B4_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x74 bytes, as far as is known
struct S_ObjKinSta_4D0
{
    s32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u16 unk28; // 28
    u8 unk2A[0x2];
    s32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x3];
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    u16 unk54; // 54
    u8 unk56[0x2];
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    f32 unk70; // 70
};

// 0x8 bytes, as far as is known
struct S_00513B74_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x2 bytes, as far as is known
struct S_00513744_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x2 bytes, as far as is known
struct S_00514AA0_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// A lost Maiamai: it sits on a wall, under water or below a pillar of sand, squeaks, and goes with the player once it has fallen off. Also the ones that walk back to their mother (NpcShopManKinSta) and become part of her.
// 0x5d4 bytes
class ObjKinSta : public InteractActor, public ObjKinSta_478
{
public:
    enum State {
        cState_Fall = 0,
        cState_Stop = 1,
        cState_BrokeOut = 2,
        cState_SandFall = 3,
        cState_Bound = 4,
        cState_Wait = 5,
        cState_Harden = 6,
        cState_HardenHand = 7,
        cState_Water = 8,
        cState_GetDemo = 9,
        cState_WaitGetDemo = 10,
        cState_Erase = 11,
        cState_BoundWait = 12,
        cState_SandBound = 13,
        cState_MotherWalkIn = 14,
        cState_MotherWalkEnd = 15,
        cState_MotherJump = 16,
        cState_MotherAbsorb = 17,
    };

    SEAD_RTTI_OVERRIDE(ObjKinSta, InteractActor);
    ObjKinSta(ActorParam* param); // 00514DC0
    ~ObjKinSta(); // 00515F18
    virtual void calc(); // 005148C8 v1C
    virtual void onEventCalc(Event* event); // 00514224 v28
    virtual s32 getAction(ActionInfo* info); // 0058D200 v4C
    virtual s32 startAction(ActionInfo* info); // 00512C00 v50
    void onGetDemoEnd(); // 005136F4
    bool onHit(ContactInfo* contact); // 00513744
    void executeMotherJump(); // 005138B8
    void updateModel(); // 00513A3C
    void updateHitShape(); // 00513BE0
    void initLandingPoint(); // 00513DB4
    void executeMotherAbsorb(); // 0051408C
    void executeMotherWalkIn(); // 00514118
    void executeMotherWalkEnd(); // 005142F8
    void enterMotherJump(); // 00514344
    void enterMotherAbsorb(); // 005143D8
    void enterMotherWalkEnd(); // 005145CC
    void updateInteractShape(); // 00514604
    bool onTouch(ContactInfo* contact); // 00514AA0
    void enterFall(); // 005132E4
    void executeFall(); // 00514B30
    void enterStop(); // 00513304
    void executeStop(); // 00514B9C
    void enterBrokeOut(); // 00513E50
    void executeBrokeOut(); // 0051318C
    void enterSandFall(); // 0051402C
    void executeSandFall(); // 0051335C
    void enterBound(); // 00513424
    void executeBound(); // 00512C0C
    void enterWait(); // 00513324
    void executeWait(); // 00514D0C
    void enterHarden(); // 00513880
    void executeHarden(); // 00512D50
    void enterHardenHand(); // 0051430C
    void executeHardenHand(); // 00513848
    void enterWater(); // 00513514
    void executeWater(); // 00512CB8
    void enterGetDemo(); // 00513CD4
    void executeGetDemo(); // 00513144
    void enterWaitGetDemo(); // 00514348
    void executeWaitGetDemo(); // 00513CFC
    void enterErase(); // 00513508
    void executeErase(); // 00512CB4
    void enterBoundWait(); // 00514274
    void executeBoundWait(); // 00513400
    void enterSandBound(); // 00514278
    void executeSandBound(); // 00513588
    void enterMotherWalkIn(); // 005143DC
    void chirp(); // 00512FA4
    bool onMoveContact(ContactInfo* contact); // 00514798
    void startAbsorb(); // 005137BC
    void startAbsorbWithPlayer(); // 0051434C
    void startJump(sead::Vector3f* target, s32 delay, s32 frames); // 00513B74
    s32 collideWithGround(); // 00512E74
    F3 getBackPosition(); // 00513D68
    void startBound(); // 00513148
    void breakOut(); // 00512F80

    ContactListenerDelegate mListenerDelegate; // 47C
    StateMachine<ObjKinSta> mStateMachine; // 48C
    Animator* mAnimator; // 4B0
    Animator* mMaterialAnimator; // 4B4
    Timer mTimer; // 4B8
    s32 mAngleX; // 4C4
    bool mWantsGetDemo; // 4C8
    u8 unk4C9[0x3];
    CollisionShape* mTouchShape; // 4CC
    CollisionShape* mHitShape; // 4D0
    ObjKinStaContactDelegate mTouchDelegate; // 4D4
    ObjKinStaContactDelegate mHitDelegate; // 4E4
    ObjKinStaContactDelegate mMoveDelegate; // 4F4
    ObjKinStaDelegate mGetDemoDelegate; // 504
    bool mIsPulledOff; // 514
    u8 unk515[0x3];
    EaseOutAngle* mFallAngle; // 518
    ActorModel* mModel; // 51C
    Shadow* mShadow; // 520
    sead::Vector3f mNormalSum; // 524
    sead::Vector3f mGroundMove; // 530
    sead::Vector3f mContactNormal; // 53C
    KinStaKind mKind; // 548
    u8 unk549[0xf];
    bool mIsHit; // 558
    bool mChirpsReversed; // 559
    u8 unk55A[0x2];
    bool mHasLandingPoint; // 55C
    u8 unk55D[0x3];
    sead::Vector3f mLandingPoint; // 560
    f32 mScaleRate; // 56C
    f32 mStartHeight; // 570
    sead::Vector3f mWalkTarget; // 574
    s32 unk580; // 580
    s32 unk584; // 584
    s32 unk588; // 588
    f32 unk58C; // 58C
    s32 mJumpFrames; // 590
    s32 mJumpDelay; // 594
    f32 mWalkInScale; // 598
    CurveWalk mWalk; // 59C
    xlink::HandleELink mDiveEffect; // 5CC
};

extern u8 data_006F0F64[];
extern sead::SafeString sObjKinStaWaterAnimNames[1];
extern sead::SafeString sObjKinStaWaterMaterialAnimNames[1];
extern sead::SafeString sObjKinStaAnimNames[11];
extern sead::SafeString sObjKinStaMaterialAnimNames[2];
