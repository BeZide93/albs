#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojBeamosDelegate.hpp"
#include "Actor/Object/MojBeamosJointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class Collider;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojBeamos;
struct S_00507AE0;
struct S_00507AE0_2C;
struct S_00508D50;
struct S_005090DC;
struct S_005090DC_34;
struct S_MojBeamos_424;
struct S_MojBeamos_47C;
struct S_MojBeamos_488;
struct S_MojBeamos_494;
struct S_MojBeamos_4A0;
struct S_MojBeamos_4AC;
struct S_MojBeamos_510;

// 0x30 bytes, as far as is known
struct S_00507AE0
{
    u8 unk0[0x2c];
    S_00507AE0_2C* unk2C; // 2C
};

// 0x24 bytes, as far as is known
struct S_00508D50
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
    sead::Vector3f unk10; // 10
    u8 unk1C[0x4];
    u16 unk20; // 20
    u8 unk22[0x2];
};

// 0x4 bytes, as far as is known
struct S_MojBeamos_510
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
struct S_005090DC
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0xc];
    s32 unk28; // 28
    u8 unk2C[0x8];
    S_005090DC_34* unk34; // 34
};

// 0x2 bytes, as far as is known
struct S_00507AE0_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_MojBeamos_47C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojBeamos_488
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojBeamos_494
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojBeamos_4AC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojBeamos_4A0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_005090DC_34
{
    u8 unk0[0xa];
    u16 unkA; // A
};

// 0x64 bytes, as far as is known
struct S_MojBeamos_424
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    u8 unk30[0x31];
    u8 unk61; // 61
    u8 unk62[0x2];
};

// Stone eye that turns a beam in a full circle when the player comes near.
// 0x538 bytes
class MojBeamos : public Actor
{
public:
    enum State {
        cState_Stay = 0,
        cState_Ready = 1,
        cState_Shoot = 2,
        cState_ShiftStay = 3,
        cState_Freeze = 4,
        cState_Turn = 5,
    };

    SEAD_RTTI_OVERRIDE(MojBeamos, Actor);
    MojBeamos(ActorParam* param); // 005094E0
    ~MojBeamos(); // 00509E20
    virtual bool preCalc(); // 0050805C v18
    virtual void calc(); // 00508F5C v1C
    virtual void postCalc(s32 result); // 00508144 v20
    virtual bool isInRange(); // 005088A0 v34
    bool onHit(ContactInfo* contact); // 00507AE0
    void enterStay(); // 005084AC
    void registerCollisionBody(); // 00508758
    void updateBeam(); // 005088D0
    bool onBeamLineContact(ContactInfo* contact); // 00508D50
    bool onBeamContact(ContactInfo* contact); // 005090DC
    void executeStay(); // 0050929C
    void enterReady(); // 005084C0
    void executeReady(); // 00507CD8
    void enterShoot(); // 005085A8
    void executeShoot(); // 00507DA0
    void enterShiftStay(); // 00508864
    void executeShiftStay(); // 00508690
    void enterFreeze(); // 0050872C
    void executeFreeze(); // 005080A4
    void enterTurn(); // 005084BC
    void executeTurn(); // 005093DC
    bool isTurnDone(); // 0058C060

    ActorModel* mModel; // 40C
    ActorModel* mBeamModel; // 410
    Animator* mBeamAnimator; // 414
    Animator* mBeamMaterialAnimator; // 418
    CollisionShape* mBodyShape; // 41C
    CollisionShape* mBeamShape; // 420
    Collider* mBeamCollider; // 424
    CollisionBody* mCollisionBody; // 428
    sead::Vector3f mMoveOffset; // 42C
    s32 mHeadAngle; // 438
    s32 mBeamAngleY; // 43C
    s32 mBeamAngleX; // 440
    sead::Vector3f mBeamStart; // 444
    sead::Vector3f mBeamHitPosition; // 450
    sead::Vector3f mBeamEnd; // 45C
    f32 mBeamLength; // 468
    f32 mFadeStartAlpha; // 46C
    f32 mBeamAngleSin; // 470
    s32 mHeadJoint; // 474
    s32 mEffectJoint; // 478
    Timer mFadeTimer; // 47C
    Timer mTurnTimer; // 488
    Timer mFreezeTimer; // 494
    Timer mHitCooldown; // 4A0
    Timer mBlockTimer; // 4AC
    MojBeamosJointCallback mJointCallback; // 4B8
    MojBeamosDelegate mBeamDelegate; // 4C8
    MojBeamosDelegate mBeamLineDelegate; // 4D8
    MojBeamosDelegate mHitDelegate; // 4E8
    xlink::HandleELink mBeamEffect; // 4F8
    xlink::HandleELink mLaunchEffect; // 500
    xlink::HandleELink mFlashEffect; // 508
    StateMachine<MojBeamos> mStateMachine; // 510
    bool mIsTurnReversed; // 534
    bool mIsBeamBlocked; // 535
    bool mIsTurnUnfinished; // 536
    u8 unk537[0x1];
};

extern s32 sMojBeamosBeamAngle;
extern s32 sMojBeamosBeamLag;
extern sead::SafeString sMojBeamosAnimNames[1];
extern sead::SafeString sMojBeamosMaterialAnimNames[1];
