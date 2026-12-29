#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGibdoDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/GibdoMode.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
namespace xlink { class EventELink; }

// A Gibdo, the mummy in bandages: walks in steps of a quarter turn after the player, and fire turns it into a Stalfos.
// 0x95c bytes
class EnemyGibdo : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Search = 1,
        cState_Turn = 2,
        cState_TurnAtWall = 3,
        cState_SearchBranch = 4,
        cState_Walk = 5,
        cState_Transform = 6,
        cState_WatchStalfos = 7,
        cState_Reaction = 8,
        cState_Die = 9,
    };

    SEAD_RTTI_OVERRIDE(EnemyGibdo, EnemyBase);
    EnemyGibdo(ActorParam* param); // 0012507C
    ~EnemyGibdo(); // 00125794
    virtual void calc(); // 00124C40 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00124780 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001246D4 v60
    void enterHide(); // 00124108
    void executeHide(); // 00124E60
    void exitHide(s32 next); // 001240F4
    void enterSearch(); // 004FC06C
    void executeSearch(); // 00123FBC
    void enterTurn(); // 0012411C
    void executeTurn(); // 00124E8C
    void enterTurnAtWall(); // 0012458C
    void executeTurnAtWall(); // 001243CC
    void enterSearchBranch(); // 00124694
    void executeSearchBranch(); // 00124418
    void enterWalk(); // 00124194
    void executeWalk(); // 00124EE8
    void enterTransform(); // 0012455C
    void executeTransform(); // 00124258
    void enterWatchStalfos(); // 001246C4
    void executeWatchStalfos(); // 00124498
    void enterReaction(); // 00124414
    void executeReaction(); // 001241EC
    void enterDie(); // 001240EC
    void executeDie(); // 00124D84
    bool onCollide(ContactInfo* contact); // 00124A4C
    bool filterPush(ContactInfo* contact); // 00124D94
    bool onHit(ContactInfo* contact); // 00123EC4
    bool isWayBlocked(); // 00123DF8

    StateMachine<EnemyGibdo> mStateMachine; // 8BC
    sead::Vector3f mToTarget; // 8E0
    s32 mTargetAngle; // 8EC
    f32 mTurnSpeed; // 8F0
    GibdoMode mMode; // 8F4
    f32 mWalkFrames; // 8F8
    s32 mStalfosId; // 8FC
    EnemyGibdoDelegate mOwnHitDelegate; // 900
    EnemyGibdoDelegate mOwnCollisionDelegate; // 910
    EnemyGibdoDelegate mOwnPushFilterDelegate; // 920
    sead::Vector3f mBlockedForward; // 930
    u8 mBlockedDirection; // 93C
    u8 unk93D[0x3];
    s32 mBranchCheckFrames; // 940
    Timer mIgnoreHitTimer; // 944
    xlink::EventELink* mTransformEffect; // 950
    s32 mTransformEffectId; // 954
    bool mIsBlockedAgain; // 958
    bool mIgnoresHits; // 959
    bool mWillTransform; // 95A
    u8 unk95B[0x1];
};
