#pragma once

#include "Actor/Object/MojPushPullDelegate.hpp"
#include "Actor/Object/PushPullActor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojPushPull;
struct S_0054EA0C_0;
struct S_MojPushPull_504;
class Shadow;

// 0x4 bytes, as far as is known
struct S_MojPushPull_504
{
    u8 unk0[0x4];
};

// 0x7c bytes, as far as is known
struct S_0054EA0C_0
{
    u8 unk0[0x78];
    s32 unk78; // 78
};

// A statue that can be pushed and pulled; one that falls into a chasm comes back at its start position.
// 0x564 bytes
class MojPushPull : public PushPullActor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Revert = 2,
        cState_Valley = 3,
        cState_Appear = 4,
        cState_Slope = 5,
    };

    SEAD_RTTI_OVERRIDE(MojPushPull, PushPullActor);
    MojPushPull(ActorParam* param); // 00335DA4
    ~MojPushPull(); // 0033653C
    virtual void calc(); // 00335798 v1C
    virtual void postCalc(s32 result); // 00334FC0 v20
    virtual s32 getAction(ActionInfo* info); // 00551970 v4C
    virtual bool canMove(s32 direction); // 00325CF0 v58
    virtual bool canMoveTo(sead::Vector3f* position); // 00335748 v5C
    virtual bool isPushHeightWrong(f32 groundHeight, f32 height, f32 tolerance); // 0054EA6C v60
    bool onHit(ContactInfo* contact); // 0033507C
    void exitWait(s32 next); // 00335128
    void enterMove(); // 00335138
    void enterWait(); // 003351A8
    bool onSweepContact(ContactInfo* contact); // 00335224
    bool onBodyContact(ContactInfo* contact); // 003353A0
    void executeMove(); // 00335BB8
    void executeWait(); // 00335C50
    void enterRevert(); // 00325294
    void executeRevert(); // 00334ECC
    void enterValley(); // 00335358
    void executeValley(); // 00334F28
    void enterAppear(); // 00335340
    void executeAppear(); // 00334DF0
    void enterSlope(); // 003352C4
    void executeSlope(); // 00334DB4

    ActorModel* mModel; // 4F0
    Animator* mAnimator; // 4F4
    Shadow* mShadow; // 4F8
    CollisionBody* mTopBody; // 4FC
    CollisionShape* mTopShape; // 500
    StateMachine<MojPushPull> mStateMachine; // 504
    s32 mCurrentRoom; // 528
    s16 mHitCooldown; // 52C
    bool mIsFalling; // 52E
    bool mHasAppeared; // 52F
    bool mIsFallSoundPending; // 530
    bool mIsFallSoundPlayed; // 531
    u8 unk532[0x2];
    MojPushPullDelegate mHitDelegate; // 534
    MojPushPullDelegate mBodyDelegate; // 544
    MojPushPullDelegate mOwnSweepDelegate; // 554
};

extern s32 cActorId_MojPushPullStatue;
extern s32 cActorId_MojPushPullLowralStatue;
extern s32 sMojPushPullMaxAxisAngle;
