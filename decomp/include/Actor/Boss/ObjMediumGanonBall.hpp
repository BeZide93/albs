#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Boss/ObjMediumGanonBallDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class ObjMediumGanonBall;
struct S_00360954_434;
struct S_00360954_438;
struct S_00360954__34;
struct S_ObjMediumGanonBall_40C;
struct S_ObjMediumGanonBall_484;
struct S_ObjMediumGanonBall_4A8;
struct S_ObjMediumGanonBall_4B4;
struct S_ObjMediumGanonBall_4C0;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonBall_40C
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_00360954_434
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
};

// 0x30 bytes, as far as is known
struct S_00360954_438
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonBall_484
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonBall_4B4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonBall_4C0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00360954__34
{
    u8 unk0[0xa];
    u16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonBall_4A8
{
    u8 unk0[0x4];
};

// The ball of light that Yuga Ganon and the player hit back and forth. mArgs[1] is its place in the boss's mBallIds, mArgs[2] is 1 if two come at once.
// 0x524 bytes
class ObjMediumGanonBall : public Actor
{
public:
    enum State {
        cState_Parent = 0,
        cState_MoveToPlayer = 1,
        cState_MoveToGanon = 2,
        cState_ReflectFail = 3,
        cState_Idle = 4,
        cState_HitGanon = 5,
        cState_Delete = 6,
    };

    SEAD_RTTI_OVERRIDE(ObjMediumGanonBall, Actor);
    ObjMediumGanonBall(ActorParam* param); // 00360C94
    ~ObjMediumGanonBall(); // 003613CC
    virtual void calc(); // 00360670 v1C
    void updateShapes(); // 00360B48
    void enterParent(); // 0035F25C
    void executeParent(); // 0035EBD0
    void enterMoveToPlayer(); // 003601FC
    void executeMoveToPlayer(); // 0035F7B4
    void enterMoveToGanon(); // 0035FA4C
    void executeMoveToGanon(); // 0035F330
    void enterReflectFail(); // 0035FF54
    void executeReflectFail(); // 0035F5FC
    void enterIdle(); // 0035ECD0
    void executeIdle(); // 00360B44
    void exitIdle(s32 next); // 0035ECC0
    void enterHitGanon(); // 0035F734
    void executeHitGanon(); // 0035ECC4
    void exitHitGanon(s32 next); // 0035F730
    void enterDelete(); // 0035F158
    void executeDelete(); // 0035EBC4
    void exitDelete(s32 next); // 0035F154
    bool hitBack(); // 0035EFF8
    bool shoot(); // 00360AD0
    f32 getRallyRate(); // 00556764
    bool onSwordContact(ContactInfo* contact); // 0035EA04
    bool onEarlySwing(ContactInfo* contact); // 0035EF44
    bool onAttackContact(ContactInfo* contact); // 00360954
    bool hitByPlayer(); // 0035ECD4

    StateMachine<ObjMediumGanonBall> mStateMachine; // 40C
    u8 unk430[0x4];
    Collider* mCollider; // 434
    CollisionShape* mAttackShape; // 438
    CollisionShape* mSwordShape; // 43C
    CollisionShape* mEarlySwingShape; // 440
    Shadow* mShadow; // 444
    ObjMediumGanonBallDelegate mSwordDelegate; // 448
    ObjMediumGanonBallDelegate mEarlySwingDelegate; // 458
    ObjMediumGanonBallDelegate mAttackDelegate; // 468
    u8 unk478[0x4];
    xlink::HandleELink mEffect; // 47C
    Timer mSpeedTimer; // 484
    Timer mGuardTimer; // 490
    Timer unk49C; // 49C
    Timer mEarlySwingTimer; // 4A8
    Timer unk4B4; // 4B4
    Timer mMoveSoundTimer; // 4C0
    sead::Vector3f mCollisionOffset; // 4CC
    sead::Vector3f mAcceleration; // 4D8
    sead::Vector3f mMoveStart; // 4E4
    sead::Color4f mColor; // 4F0
    s32 mRallyNum; // 500
    s32 mLevel; // 504
    s32 mColorLevel; // 508
    s32 mHitChance; // 50C
    bool mCanReflect; // 510
    bool mHitsGanon; // 511
    bool mIsPair; // 512
    bool mIsConstructing; // 513
    f32 mSpeed; // 514
    f32 mGanonHeight; // 518
    f32 mPlayerHeight; // 51C
    f32 mStartHeight; // 520
};

void spawnMediumGanonBallChild(ObjMediumGanonBall* ball, s32 angle); // 003AD0E4

extern s32 data_0070AD50;
