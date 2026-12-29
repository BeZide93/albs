#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/JumpStandDownStep.hpp"
#include "Actor/Object/JumpStandRise.hpp"
#include "Actor/Object/MojJumpStandDelegate.hpp"
#include "Actor/Object/MojJumpStandTouchDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MojJumpStandBase;
class RailMover;
struct S_00305DC8;
struct S_006649C8;
struct S_C_006DF0D8_410;
struct S_C_006DF0D8_4B4;
struct S_C_006DF0D8_4BC;

// 0x4 bytes, as far as is known
struct S_00305DC8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006DF0D8_410
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DF0D8_4B4
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_006649C8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006DF0D8_4BC
{
    u8 unk0[0x4];
};

// A stand that sinks when the hammer hits it, and throws the player or a bomb up when it comes back. The kinds with Lift in their name ride on a rail.
// 0x4cc bytes
class MojJumpStandBase : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_GoDown = 1,
        cState_Down = 2,
        cState_Pushing = 3,
    };

    SEAD_RTTI_OVERRIDE(MojJumpStandBase, Actor);
    MojJumpStandBase(ActorParam* param); // 00306CE0
    ~MojJumpStandBase(); // 00307CD8
    virtual void calc(); // 00306564 v1C
    bool onHit(ContactInfo* contact); // 00305BC8
    bool onModelBodyHit(ContactInfo* contact); // 00305BE4
    void onTouch(s32* actorId, bool isTouching); // 00305DC8
    void onModelBodyTouch(s32* otherId); // 00305EC8
    void enterWait(); // 00306160
    void executeWait(); // 00306BBC
    void enterGoDown(); // 0030623C
    void executeGoDown(); // 00305C00
    void enterDown(); // 00306148
    void executeDown(); // 00306AA0
    void enterPushing(); // 003063EC
    void executePushing(); // 00305F0C

    JumpStandDownStep mDownStep; // 40C
    StateMachine<MojJumpStandBase> mStateMachine; // 410
    ActorModel* mModel; // 434
    Animator* mAnimator; // 438
    Animator* mMaterialAnimator; // 43C
    RailMover* mRailMover; // 440
    CollisionBody* mBody; // 444
    CollisionBody* mModelBody; // 448
    CollisionShape* mShape; // 44C
    CollisionShape* mHitShape; // 450
    HitInfo* mHit; // 454
    HitInfo* mModelBodyHit; // 458
    MojJumpStandDelegate mHitDelegate; // 45C
    MojJumpStandDelegate mModelBodyHitDelegate; // 46C
    MojJumpStandTouchDelegate mTouchDelegate; // 47C
    MojJumpStandTouchDelegate mModelBodyTouchDelegate; // 48C
    sead::Vector3f mLinkOffset; // 49C
    bool mIsBig; // 4A8
    bool mWaitsForFlag; // 4A9
    u8 unk4AA[0x2];
    f32 mHeight; // 4AC
    f32 mHeightMax; // 4B0
    s32 mPlayerFrames; // 4B4
    JumpStandRise mRise; // 4B8
    u8 unk4B9[0x3];
    Timer mMoveTimer; // 4BC
    bool mIsPushing; // 4C8
    u8 unk4C9[0x3];
};

inline MojJumpStandBase::~MojJumpStandBase()
{

}
