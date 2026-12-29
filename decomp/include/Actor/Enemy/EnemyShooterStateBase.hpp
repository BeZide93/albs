#pragma once

#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShooterStateBaseDelegate.hpp"
#include "Actor/Enemy/EnemyShooterStateBaseModelDelegate.hpp"
#include "Actor/Enemy/EnemySoldierBase.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyShooter;

// The states that all soldiers have (waiting, walking about, looking around, finding the player, appearing), as the template makes them for EnemyShooter.
// 0x994 bytes, as far as is known
class EnemyShooterStateBase : public EnemySoldierBase
{
public:
    EnemyShooterStateBase(ActorParam* param, s32 stateNum, EnemyShooter* owner); // 006733C4
    ~EnemyShooterStateBase(); // 0038778C
    virtual void calc(); // 00672C38 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00672968 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00672890 v60
    void exitFind(s32 next); // 004F8898
    void executeAppear(); // 00671F04
    void executeSearch(); // 00672028
    void enterDie(); // 0067206C
    void exitWalk(s32 next); // 00672080
    void enterFind(); // 006720B4
    void enterWait(); // 00672174
    void enterWalk(); // 00672198
    void executeReaction(); // 00672284
    void exitAppear(s32 next); // 006723CC
    void enterAppear(); // 00672404
    void enterSearch(); // 00672514
    void executeAppearAfter(); // 00672588
    void executeGrassAppear(); // 00672688
    void enterReaction(); // 0067277C
    void exitAppearAfter(s32 next); // 006727DC
    void exitGrassAppear(s32 next); // 00672820
    void enterAppearAfter(); // 00672838
    void enterGrassAppear(); // 00672850
    bool onBodyContact(ContactInfo* contact); // 00672EF0
    void executeDie(); // 006730C4
    void executeFind(); // 006730D4
    void executeWait(); // 006731FC
    void executeWalk(); // 00673280
    bool onWallContact(ContactInfo* contact); // 00672A28
    void updateModelAndShadow(); // 00672780

    StateMachine<EnemyShooter> mStateMachine; // 90C
    EnemyShooterStateBaseDelegate mGuardContactDelegate; // 930
    EnemyShooterStateBaseDelegate mCollideDelegate; // 940
    EnemyShooterStateBaseModelDelegate mUpdateModelDelegate; // 950
    sead::Vector3f mHitWallNormal; // 960
    s32 mOnFound[2]; // 96C
    s32 mOnReactionEnd[2]; // 974
    s32 mWaitFrames; // 97C
    s32 mAttackWaitFrames; // 980
    s32 mAppearAnim; // 984
    s32 mStuckFrames; // 988
    bool mIsUpdated; // 98C
    bool mIsBlocked; // 98D
    bool mIsAppearing; // 98E
    bool mTurnsFast; // 98F
    bool mIsStuck; // 990
    u8 unk991[0x3];
};

inline EnemyShooterStateBase::~EnemyShooterStateBase()
{

}
