#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySoldierBombWalkKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyDamage;
class EnemyJointModel;
class RandomSelector;

// The soldier that throws bombs: it walks about near the player and grows a new bomb in its hand after each throw.
// 0xa30 bytes
class EnemySoldierBomb : public EnemyBase
{
public:
    enum State {
        cState_Fall = 0,
        cState_Walk = 1,
        cState_Wait = 2,
        cState_Throw = 3,
        cState_Reaction = 4,
        cState_Die = 5,
    };

    SEAD_RTTI_OVERRIDE(EnemySoldierBomb, EnemyBase);
    EnemySoldierBomb(ActorParam* param); // 002FA8BC
    ~EnemySoldierBomb(); // 002FAF6C
    virtual void calc(); // 002FA354 v1C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002FA2F0 v60
    EnemySoldierBombWalkKind chooseWalkKind(); // 002F9EB4
    void enterFall(); // 002F9FFC
    void executeFall(); // 002FA5F8
    void enterWalk(); // 002FA0EC
    void executeWalk(); // 002FA684
    void enterWait(); // 002FA060
    void executeWait(); // 002FA620
    void enterThrow(); // 002FA2AC
    void executeThrow(); // 002F9C74
    void enterReaction(); // 002FA2D8
    void executeReaction(); // 002FA200
    void enterDie(); // 002F9FC8
    void executeDie(); // 002FA5E8

    StateMachine<EnemySoldierBomb> mStateMachine; // 8BC
    Timer mStateTimer; // 8E0
    BlockedDirections mBlockedDirections; // 8EC
    bool mHasTouchedActor; // 9FC
    u8 unk9FD[0x3];
    RandomSelector* mDirectionSelector; // A00
    s32 mAirFrames; // A04
    s32 mHandJoint; // A08
    EnemyJointModel* mBomb; // A0C
    f32 mWalkSpeed; // A10
    EnemySoldierBombWalkKind mWalkKind; // A14
    u8 unkA15[0x3];
    s32 mWalkAngle; // A18
    bool mHasTurned; // A1C
    u8 unkA1D[0x3];
    Timer mBombTimer; // A20
    bool mDropsNoBomb; // A2C
    u8 unkA2D[0x3];
};
