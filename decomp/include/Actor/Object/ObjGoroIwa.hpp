#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjGoroIwaDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Collider;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class ObjGoroIwa;
class ObjGoroIwaParam;
class Rail;
class RailPoint;
struct S_0013EA58;
struct S_0013F1D0;
struct S_0013F9C0_40C_28;
struct S_0013F9C0_4F8;
struct S_0013FE38_428;
struct S_00140A60;
struct S_00140A60_;
struct S_00140ED8_2A0;
struct S_ObjGoroIwa_40C_28;
struct S_ObjGoroIwa_460;
struct S_ObjGoroIwa_4F8;
struct S_ObjGoroIwa_504;
class Shadow;
namespace sead { class BoundBox3f; }
namespace sead { class Heap; }

// How one kind of boulder rolls; the boulder's kind picks the row.
// 0x28 bytes, as far as is known
class ObjGoroIwaParam
{
public:
    f32 mRollRate; // 0
    f32 mGravity; // 4
    f32 mMaxFallSpeed; // 8
    f32 mMaxAcceleration; // C
    f32 mAccelerationStep; // 10
    f32 mMaxSpeed; // 14
    f32 mStartSpeed; // 18
    f32 mPushZ; // 1C
    f32 mBounceRate; // 20
    f32 mReachDistance; // 24
};

// 0x4 bytes, as far as is known
struct S_ObjGoroIwa_4F8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjGoroIwa_460
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0013F9C0_4F8
{
    u8 unk0[0x4];
};

// 0x420 bytes, as far as is known
struct S_00140A60
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x40];
    s32 unk41C; // 41C
};

// 0x24 bytes, as far as is known
struct S_0013EA58
{
    u8 unk0[0x1d];
    u8 unk1D; // 1D
    u8 unk1E; // 1E
    u8 unk1F[0x4];
    u8 unk23; // 23
};

// 0x8 bytes, as far as is known
struct S_0013F1D0
{
    u8 unk0[0x4];
    S_0013F1D0* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_ObjGoroIwa_40C_28
{
    RailPoint* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_ObjGoroIwa_504
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0013F9C0_40C_28
{
    RailPoint* unk0; // 0
};

// 0x45 bytes, as far as is known
struct S_0013FE38_428
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x8 bytes, as far as is known
struct S_00140ED8_2A0
{
    u8 unk0[0x1];
    S_ObjGoroIwa_4F8 unk1; // 1
    u8 unk5[0x3];
};

// 0x28 bytes, as far as is known
struct S_00140A60_
{
    u8 unk0[0x4];
    sead::SafeString* unk4; // 4
    u8 unk8[0xc];
    sead::Heap* unk14; // 14
    u8 unk18[0xc];
    s32 unk24; // 24
};

// Boulder or iron ball that rolls along a rail, then starts again.
// 0x524 bytes
class ObjGoroIwa : public Actor
{
public:
    enum State {
        cState_RailTrail = 0,
        cState_Free = 1,
        cState_Wait = 2,
        cState_Wait2 = 3,
        cState_Invisible = 4,
        cState_Fall = 5,
        cState_Lava = 6,
    };

    SEAD_RTTI_OVERRIDE(ObjGoroIwa, Actor);
    ObjGoroIwa(ActorParam* param); // 00140ED8
    ~ObjGoroIwa(); // 00141A38
    virtual void calc(); // 001403BC v1C
    virtual bool calcOutOfRange(); // 0013F6E0 v38
    void endTwinkle(bool isFading); // 0013F1D0
    void startTwinkle(); // 0013F428
    void createCollisionBody(); // 0013F614
    void move(); // 0014064C
    void enterRailTrail(); // 0013FB00
    void executeRailTrail(); // 0013F54C
    void enterFree(); // 0013F2BC
    void executeFree(); // 00140B94
    void enterWait(); // 0013F34C
    void executeWait(); // 00140E68
    void exitWait(s32 next); // 0013F2AC
    void enterWait2(); // 0013F4F4
    void executeWait2(); // 0013EA00
    void exitWait2(s32 next); // 0013F4E8
    void enterInvisible(); // 0013F18C
    void executeInvisible(); // 0013ED48
    void enterFall(); // 0013F2B8
    void executeFall(); // 00140AA0
    void exitFall(s32 next); // 0013F288
    void enterLava(); // 0013F2C0
    void executeLava(); // 00140DE4
    void updateRoll(); // 0013EA58
    bool moveAlongRail(); // 0013ED4C
    void dropRupees(Actor* actor); // 0013EF04
    void bounceOffWall(); // 0013F7C4
    bool goToNextPoint(); // 0013F9C0
    void restart(); // 0013FC48
    void breakApart(); // 0013FD5C
    bool onMoveContact(ContactInfo* contact); // 0013FE38
    bool onHit(ContactInfo* contact); // 00140194

    Rail* mRail; // 40C
    ActorModel* mModel; // 410
    Shadow* mShadow; // 414
    Collider* mCollider; // 418
    CollisionShape* mShape; // 41C
    HitInfo* mHit; // 420
    CollisionShape* mBodyShape; // 424
    CollisionBody* mCollisionBody; // 428
    ObjGoroIwaParam* mRollParam; // 42C
    sead::Vector3f mShapeOffset; // 430
    f32 mRadius; // 43C
    ObjGoroIwaDelegate mHitDelegate; // 440
    ObjGoroIwaDelegate mMoveDelegate; // 450
    StateMachine<ObjGoroIwa> mStateMachine; // 460
    sead::Vector3f mPrevRollPosition; // 484
    sead::Vector3f mLastMovePosition; // 490
    sead::Vector3f mGroundNormal; // 49C
    sead::Vector3f mWallNormal; // 4A8
    sead::Vector3f mRailDirection; // 4B4
    sead::Vector3f mSegmentStart; // 4C0
    sead::Vector3f mSegmentEnd; // 4CC
    sead::Quatf mRotation; // 4D8
    s32 mRailAngle; // 4E8
    xlink::HandleELink mTwinkleEffect; // 4EC
    s32 mHitCooldown; // 4F4
    s32 mPointIndex; // 4F8
    f32 mAcceleration; // 4FC
    f32 mPendingFall; // 500
    s32 mCounter; // 504
    s32 mTwinkleState; // 508
    s32 mStartDelay; // 50C
    f32 mLavaY; // 510
    f32 mModelScale; // 514
    f32 mShrinkRate; // 518
    bool mIsGoingDown; // 51C
    bool mIsVisible; // 51D
    bool mIsOutOfRange; // 51E
    bool mMovesThisFrame; // 51F
    bool mIsWallHit; // 520
    bool mIsStopped; // 521
    bool mIsStill; // 522
    bool mWaitsForPlayer; // 523
};

extern s32 cActorId_ObjGoroIwa;
extern s32 cActorId_ObjGoroIron;
extern s32 cActorId_ObjGoroNeedle;
extern sead::BoundBox3f sObjGoroIwaEmptyBox;
