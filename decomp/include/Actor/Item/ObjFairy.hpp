#pragma once

#include "Actor/Item/ObjFairyContactDelegate.hpp"
#include "Actor/Item/ObjFairyKind.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class EnemyShadowLink;
class Event;
class ObjFairy;
struct S_004E7460;
struct S_0066AA1C;
struct S_ObjFairy_4E4;
struct S_ObjFairy_518;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjFairy_4E4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004E7460
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0066AA1C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_ObjFairy_518
{
    u8 unk0[0x4];
};

// mArgs[1] is an ObjFairyKind and mArgs[2] how far it flies about; mArgs[3] is 1 if it heals a Shadow Link instead of the player.
// 0x578 bytes
class ObjFairy : public PickupItem
{
public:
    enum State {
        cState_Fly = 0,
        cState_Remedy = 1,
        cState_Appear = 2,
        cState_Revival = 3,
        cState_FlyAway = 4,
        cState_Carry = 5,
    };

    SEAD_RTTI_OVERRIDE(ObjFairy, PickupItem);
    ObjFairy(ActorParam* param); // 004E7B14
    ~ObjFairy(); // 004E8598
    virtual void calc(); // 004E763C v1C
    virtual void postCalc(s32 result); // 004E6674 v20
    virtual void onEventCalc(Event* event); // 004E71B0 v28
    virtual bool onPlayerTouch(s32 hitKind); // 004E75A0 v4C
    virtual bool onShadowLinkTouch(EnemyShadowLink* shadowLink); // 004E6F78 v50
    virtual void onPullStart(); // 004E77DC v54
    virtual void onPullEnd(); // 004E6338 v58
    void enterFly(); // 004E6814
    bool onContact(ContactInfo* info); // 004E69DC
    void updateModelMatrix(); // 004E6E60
    void chooseGoal(); // 004E7200
    void executeFly(); // 004E7878
    void enterRemedy(); // 004E6BFC
    void executeRemedy(); // 004E6420
    void enterAppear(); // 004E6AD8
    void executeAppear(); // 004E635C
    void enterRevival(); // 004E70AC
    void executeRevival(); // 004E6970
    void enterFlyAway(); // 004E702C
    void executeFlyAway(); // 004E6744
    void enterCarry(); // 004E6AD4
    void executeCarry(); // 004E6318
    static void spawn(sead::Vector3f* position, s32* angle, ObjFairyKind kind, s16 room); // 004E74E8
    static void spawnForShadowLink(s32* shadowLinkId); // 004E7460

    ActorModel* mFairyModel; // 4D4
    Animator* mAnimator; // 4D8
    CollisionShape* mFairyShape; // 4DC
    Shadow* mFairyShadow; // 4E0
    StateMachine<ObjFairy> mStateMachine; // 4E4
    s32 mTargetId; // 508
    s32 mCatcherId; // 50C
    s32 mModelAngle; // 510
    s32 mCircleSpeed; // 514
    Timer mGoalTimer; // 518
    f32 mShapeHalfHeight; // 524
    sead::Vector3f mGoalPosition; // 528
    sead::Vector3f mMovement; // 534
    f32 mHeightOffset; // 540
    f32 mDepthOffset; // 544
    f32 mRange; // 548
    f32 mGoalRange; // 54C
    f32 mTurnRange; // 550
    f32 mCircleRadius; // 554
    f32 mCircleShrinkSpeed; // 558
    bool mIsAlongWall; // 55C
    bool mWasAlongWall; // 55D
    bool mIsNetted; // 55E
    bool mTurnsClockwise; // 55F
    bool mKeepsTurnDirection; // 560
    bool mHasRevivedPlayer; // 561
    bool mIsFlyingAway; // 562
    bool mIsForShadowLink; // 563
    bool mIsInCrossBattle; // 564
    u8 unk565[0x3];
    ObjFairyContactDelegate mOwnContactDelegate; // 568
};

extern s32 cActorId_ObjBoomerang;
extern s32 cActorId_ObjBoomerangRental;
extern s32 cActorId_ObjFairy;
extern s32 sObjFairyTurnSpeed;
extern s32 sObjFairyReturnTurnSpeed;
extern s32 sObjFairyCircleSpeedStart;
extern sead::SafeString sObjFairyAnimNames[2];
