#pragma once

#include "Actor/Actor.hpp"
#include "Actor/ActorHeap.hpp"
#include "Actor/Object/MojNeedleRollerDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShapeOrientedBox;
class ContactInfo;
class MojNeedleRoller;
class MojNeedleRollerSegment;
struct S_002C6DCC_2C;
struct S_MojNeedleRoller_40C;
struct S_MojNeedleRoller_46C;
struct S_MojNeedleRoller_474;

// 0x4 bytes, as far as is known
struct S_MojNeedleRoller_46C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojNeedleRoller_474
{
    s32 unk0; // 0
};

// One of the models that make up the length of a MojNeedleRoller.
// 0x18 bytes, as far as is known
class MojNeedleRollerSegment
{
public:
    MojNeedleRollerSegment(); // 002C7348

    sead::Vector3f mPosition; // 0
    sead::Vector3f mPrevPosition; // C
};

// 0x4 bytes, as far as is known
struct S_MojNeedleRoller_40C
{
    u8 unk0[0x4];
};

// 0x2 bytes, as far as is known
struct S_002C6DCC_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// A spiked roller that rolls to and fro between walls and that ice stops for a while.
// 0x4f8 bytes
class MojNeedleRoller : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Ice = 2,
        cState_Vibration = 3,
    };

    SEAD_RTTI_OVERRIDE(MojNeedleRoller, Actor);
    MojNeedleRoller(ActorParam* param); // 002C7794
    ~MojNeedleRoller(); // 002C812C
    virtual void calc(); // 002C734C v1C
    bool onHit(ContactInfo* contact); // 002C6DCC
    void enterWait(); // 002C6E7C
    void checkWalls(); // 002C6F50
    void updateSegments(); // 002C713C
    bool onWallContact(ContactInfo* contact); // 002C7520
    void executeWait(); // 002C7768
    void enterMove(); // 002C6E78
    void executeMove(); // 002C76B8
    void enterIce(); // 002C6E08
    void executeIce(); // 002C74DC
    void enterVibration(); // 002C7338
    void executeVibration(); // 002C6E80

    StateMachine<MojNeedleRoller> mStateMachine; // 40C
    f32 mAngleCos; // 430
    f32 mAngleSin; // 434
    s32 mRollAngle; // 438
    CollisionShapeOrientedBox* mShape; // 43C
    CollisionShapeOrientedBox* mAttackShape; // 440
    CollisionBody* mCollisionBody; // 444
    MojNeedleRollerDelegate mWallDelegate; // 448
    s32 mLength; // 458
    f32 mSpeed; // 45C
    u16 mIceTimer; // 460
    s16 mWallCheckTimer; // 462
    s16 mRestTimer; // 464
    u16 mRestFrames; // 466
    bool mIsReversed; // 468
    bool mHasHitWall; // 469
    bool mIsHitByIce; // 46A
    bool mIsSolid; // 46B
    sead::PtrArray<ActorModel> mModels; // 46C
    sead::Buffer<MojNeedleRollerSegment> mSegments; // 478
    Collider mCollider; // 480
    MojNeedleRollerDelegate mHitDelegate; // 4E4
    ActorHeap mModelHeap; // 4F4
};
