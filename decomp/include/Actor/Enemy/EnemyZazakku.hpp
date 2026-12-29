#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyZazakkuDelegate.hpp"
#include "Actor/Enemy/EnemyZazakkuJointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class ContactInfo;
class EnemyDamage;

// A Zazak, a blue or a red one: walks about, chases the player and the one who follows the player through the dungeon, and catches that one.
// 0xa20 bytes
class EnemyZazakku : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_FindPlayer = 2,
        cState_ChasePlayer = 3,
        cState_FindNpc = 4,
        cState_ChaseNpc = 5,
        cState_CatchNpc = 6,
        cState_Reaction = 7,
        cState_Die = 8,
        cState_Hide = 9,
        cState_Appear = 10,
    };

    SEAD_RTTI_OVERRIDE(EnemyZazakku, EnemyBase);
    EnemyZazakku(ActorParam* param); // 001B5E00
    ~EnemyZazakku(); // 001B6804
    virtual void calc(); // 001B5794 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001B567C v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001B5598 v60
    virtual void onFocusStart(); // 001B5670 v6C
    virtual void onFocusEnd(); // 001B5664 v70
    void enterWait(); // 001B4CBC
    void executeWait(); // 001B5A20
    void enterWalk(); // 001B4D70
    void executeWalk(); // 001B5AF4
    void enterFindPlayer(); // 001B537C
    void executeFindPlayer(); // 001B4EF4
    void enterChasePlayer(); // 001B5404
    void executeChasePlayer(); // 001B5018
    void enterFindNpc(); // 001B5200
    void executeFindNpc(); // 001B4850
    void enterChaseNpc(); // 001B52B8
    void executeChaseNpc(); // 001B48E8
    void enterCatchNpc(); // 001B523C
    void executeCatchNpc(); // 001B48C4
    void enterReaction(); // 001B5378
    void executeReaction(); // 001B4E2C
    void enterDie(); // 001B48BC
    void executeDie(); // 001B59C8
    void enterHide(); // 001B4C88
    void executeHide(); // 001B59D8
    void enterAppear(); // 001B4F58
    void executeAppear(); // 001B4598
    bool catchNpc(s32* npcId); // 001B53B8
    s32 chooseDirection(); // 001B47B0
    void avoidOthers(); // 001B546C
    void walkToward(sead::Vector3f* target, s32 maxTurn, f32 speed); // 001B55BC
    bool onCollide(ContactInfo* contact); // 001B5684
    bool canSee(sead::Vector3f* position, f32 extraRange); // 005291BC
    Actor* getTargetNpc(); // 005292FC

    StateMachine<EnemyZazakku> mStateMachine; // 8BC
    EnemyZazakkuJointCallback mJointCallback; // 8E0
    EnemyZazakkuDelegate mAttackDelegate; // 910
    EnemyZazakkuDelegate mCollideDelegate; // 920
    Timer mStateTimer; // 930
    s32 mWalkStep; // 93C
    s32 mCatchJoint; // 940
    s32 mNpcTimer; // 944
    f32 mMinNpcDistanceSq; // 948
    f32 mPlayerAvoidDistance; // 94C
    f32 mSpeed; // 950
    s32 mTargetAngle; // 954
    u16 mDirectionTimers[4]; // 958
    Timer mBlockedTimer; // 960
    sead::Vector3f mContactNormal; // 96C
    sead::Vector3f mAppearPosition; // 978
    bool mIsBlocked; // 984
    bool mHasFoundOthers; // 985
    bool mIsFocused; // 986
    bool mTouchesWall; // 987
    s32 mTargetNpcId; // 988
    sead::PtrArrayImpl mOtherIds; // 98C
    void* mFreeIds; // 998
    void* mIdWork; // 99C
    s32 mIdBuffer[16]; // 9A0
    void* mOtherIdBuffer[16]; // 9E0
};
