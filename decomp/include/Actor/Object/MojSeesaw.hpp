#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSeesawDelegate.hpp"
#include "Actor/Object/MojSeesawJointCallback.hpp"
#include "Actor/Object/MojSeesawTouchDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShapeOrientedBox;
class ContactInfo;
class MojSeesaw;
struct S_0050BCA0_2C;
struct S_0050BE40_2C;
struct S_0066B6C4;
struct S_MojSeesaw_44C;
namespace sead { class Heap; }

// 0x4 bytes, as far as is known
struct S_MojSeesaw_44C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0066B6C4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x2 bytes, as far as is known
struct S_0050BCA0_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0x2 bytes, as far as is known
struct S_0050BE40_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// A seesaw that tips to the side where the player stands or an ice shot hits it; ice on its middle freezes it for a while.
// 0x4b0 bytes
class MojSeesaw : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Freeze = 1,
        cState_Recover = 2,
    };

    SEAD_RTTI_OVERRIDE(MojSeesaw, Actor);
    MojSeesaw(ActorParam* param); // 0050C740
    ~MojSeesaw(); // 0050D450
    virtual void calc(); // 0050C29C v1C
    bool onHit(ContactInfo* contact); // 0050BCA0
    bool isIceContact(ContactInfo* contact); // 0050BE40
    void updateTilt(); // 0050BE88
    void enterWait(); // 0050C200
    void updateShapes(); // 0050C3B4
    void onTouch(s32* actorId, bool isTouching); // 0050C4B0
    void executeWait(); // 0050C678
    void enterFreeze(); // 0050C204
    void executeFreeze(); // 0050BE64
    void enterRecover(); // 0050C638
    void executeRecover(); // 0050BFE0
    void exitRecover(s32 next); // 0050C600

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    CollisionBody* mBody; // 414
    CollisionBody* mModelBody; // 418
    CollisionShapeOrientedBox* mShape; // 41C
    CollisionShapeOrientedBox* mHitShape; // 420
    s32 mTargetAngle; // 424
    bool mHasReachedTarget; // 428
    bool mHasBounced; // 429
    bool mIsAtRest; // 42A
    u8 unk42B[0x1];
    sead::Vector3f mShakeOffset; // 42C
    Timer mRecoverTimer; // 438
    s32 mShakeAngle; // 444
    f32 mShakeRate; // 448
    StateMachine<MojSeesaw> mStateMachine; // 44C
    MojSeesawJointCallback mJointCallback; // 470
    MojSeesawDelegate mHitDelegate; // 480
    MojSeesawDelegate mHitFilter; // 490
    MojSeesawTouchDelegate mTouchDelegate; // 4A0
};

extern s32 sMojSeesawTiltAngle;
extern s32 sMojSeesawTiltSpeedMax;
extern s32 sMojSeesawTiltSpeedMin;
extern s32 sMojSeesawBounceAngle;
extern s32 sMojSeesawBounceSpeedMax;
extern s32 sMojSeesawBounceSpeedMin;
extern s32 sMojSeesawShakeSpeed;
extern sead::SafeString sMojSeesawMaterialAnimNames[2];
extern sead::Vector3f sMojSeesawShapeOffset;
extern sead::Vector3f sMojSeesawShapeSize;
extern sead::Heap* data_0075D524;
extern f32 data_0075D528;
extern sead::Vector3f sMojSeesawHitShapeOffset;
extern sead::Vector3f sMojSeesawHitShapeSize;
extern sead::Heap* data_0075D53C;
extern f32 data_0075D540;
