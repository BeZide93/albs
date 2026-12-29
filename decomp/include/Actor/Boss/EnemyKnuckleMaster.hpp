#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/EnemyKnuckleMasterBossEvent.hpp"
#include "Actor/Boss/EnemyKnuckleMasterDelegate.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ContactInfo;
class EnemyDamage;
class HitAttr;
class HitInfo;
class Shadow;

// Knucklemaster, the boss of Skull Woods: a big glove that slaps from above and flies at Link with its fist. When its life is low it goes to a second round (cState_LevelUp) with new life.
// 0xbac bytes, as far as is known
class EnemyKnuckleMaster : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_FAppear = 1,
        cState_Appear = 2,
        cState_Wait = 3,
        cState_Reaction = 4,
        cState_Disappear = 5,
        cState_SlapAttack = 6,
        cState_KnuckleAttack = 7,
        cState_Down = 8,
        cState_Die = 9,
        cState_LevelUp = 10,
    };

    SEAD_RTTI_OVERRIDE(EnemyKnuckleMaster, EnemyBase);
    EnemyKnuckleMaster(ActorParam* param); // 00356E8C
    ~EnemyKnuckleMaster(); // 00357CC0
    virtual void calc(); // 00356760 v1C
    virtual void postCalc(s32 result); // 00352F0C v20
    virtual bool isInRange(); // 003560A0 v34
    virtual f32 getDamageRate(HitInfo* hit); // 00354558 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 003562BC v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00356224 v60
    void enterHide(); // 00353FB8
    void executeHide(); // 00356D80
    void enterFAppear(); // 00354FD4
    void executeFAppear(); // 00353254
    void exitFAppear(s32 next); // 00354F64
    void enterAppear(); // 003545FC
    void executeAppear(); // 00352B0C
    void exitAppear(s32 next); // 003545C4
    void enterWait(); // 00354068
    void executeWait(); // 00356DE0
    void enterReaction(); // 00355308
    void executeReaction(); // 003540D8
    void enterDisappear(); // 00355334
    void executeDisappear(); // 003543B0
    void enterSlapAttack(); // 0035591C
    void executeSlapAttack(); // 00354998
    void exitSlapAttack(s32 next); // 00355898
    void enterKnuckleAttack(); // 0035610C
    void executeKnuckleAttack(); // 003553C8
    void exitKnuckleAttack(s32 next); // 003560B0
    void enterDown(); // 00353DC4
    void executeDown(); // 00356ABC
    void exitDown(s32 next); // 00353C7C
    void enterDie(); // 00353714
    void executeDie(); // 003569E8
    void enterLevelUp(); // 0035522C
    void executeLevelUp(); // 00353848
    void enableAttacks(s32 next); // 00354FB8
    void follow(sead::Vector3f* target, bool movesSideways, f32 height); // 0035394C
    void keepDistance(sead::Vector3f* target, f32 height, f32 distance); // 00355D0C
    void getTargetPosition(sead::Vector3f* out); // 003541E4
    void keepInArea(sead::Vector3f* position); // 00354280
    void updateShadow(); // 00355C50
    void startDie(); // 00356560
    bool onCollide(ContactInfo* contact); // 00356578

    ActorHeap mAnimHeap; // 8BC
    HitAttr* mDownHitAttr; // 8C0
    HitAttr* mKnuckleHitAttr; // 8C4
    EnemyKnuckleMasterBossEvent mBossEvent; // 8C8
    f32 mStateValue; // 9D0
    f32 mFollowRate; // 9D4
    f32 mMaxFollowSpeed; // 9D8
    f32 mGravity; // 9DC
    f32 mTurnRate; // 9E0
    s32 mDownStartLife; // 9E4
    u16 mStep; // 9E8
    bool mIsAttacking; // 9EA
    bool mWasBlocked; // 9EB
    u8 unk9EC[0x1];
    bool mHasPlayerFallen; // 9ED
    bool mWasPlayerInWall; // 9EE
    u8 mSlapRepeats; // 9EF
    bool mIsLeveledUp; // 9F0
    u8 unk9F1[0x3];
    s32 mCenterJoint; // 9F4
    Timer mStateTimer; // 9F8
    Timer mFadeTimer; // A04
    Timer mAppearTimer; // A10
    Timer mAttackTimer; // A1C
    Timer mDownTimer; // A28
    Timer mFireTimer; // A34
    Timer mBlockedTimer; // A40
    Timer mFollowStartTimer; // A4C
    s32 mTargetAngle; // A58
    StateMachine<EnemyKnuckleMaster> mStateMachine; // A5C
    xlink::HandleELink mStunEffect; // A80
    Shadow* mFistShadow; // A88
    sead::Vector3f mFollowPosition; // A8C
    sead::Vector3f mPlayerPosition; // A98
    sead::Vector3f mCameraTarget; // AA4
    u8 unkAB0[0x30];
    sead::PtrArrayImpl mSlapPoints; // AE0
    void* mFreeSlapPoint; // AEC
    void* mSlapPointWork; // AF0
    sead::Vector3f mSlapPointBuffer[8]; // AF4
    void* mSlapPointPtrs[8]; // B54
    sead::Vector3f mContactNormal; // B74
    sead::Vector3f mFocusPosition; // B80
    f32 mFocusRate; // B8C
    EnemyKnuckleMasterDelegate mCollideDelegate; // B90
    ActorModel* mShadowModel; // BA0
    s32 mShadowJointNum; // BA4
    s16* mShadowJoints; // BA8
};
