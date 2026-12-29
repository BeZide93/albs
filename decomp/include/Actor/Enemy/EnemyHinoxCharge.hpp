#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/RandomSelector.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class EnemyDamage;

// The Hinox that only runs at the player. States: 0 Fall, 1 RunSt, 2 Walk, 3 RunEd, 4 Wait, 5 RotateWait, 6 Reaction, 7 Die, 8 RunEd_PreRotate, 9 Standby.
// 0xa80 bytes
class EnemyHinoxCharge : public EnemyBase
{
public:
    enum State {
        cState_Fall = 0,
        cState_RunSt = 1,
        cState_Walk = 2,
        cState_RunEd = 3,
        cState_Wait = 4,
        cState_RotateWait = 5,
        cState_Reaction = 6,
        cState_Die = 7,
        cState_RunEd_PreRotate = 8,
        cState_Standby = 9,
    };

    SEAD_RTTI_OVERRIDE(EnemyHinoxCharge, EnemyBase);
    EnemyHinoxCharge(ActorParam* param); // 002E6A38
    ~EnemyHinoxCharge(); // 002E7208
    virtual void calc(); // 002E6448 v1C
    virtual s32 onSignal(s32 signal); // 002E5DB8 v30
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002E642C v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002E6404 v60
    void setEnabled(bool isEnabled); // 004FD1A8
    void enterFall(); // 002E5F04
    void executeFall(); // 002E6674
    void enterRunSt(); // 002E616C
    void executeRunSt(); // 002E5D58
    void enterWalk(); // 002E6024
    void executeWalk(); // 002E678C
    void enterRunEd(); // 002E6120
    void executeRunEd(); // 002E5D30
    void enterWait(); // 002E5F88
    void executeWait(); // 002E669C
    void enterRotateWait(); // 002E6268
    void executeRotateWait(); // 002E61A8
    void enterReaction(); // 002E6250
    void executeReaction(); // 002E60E8
    void enterDie(); // 002E5D80
    void executeDie(); // 002E6664
    void enterRunEdPreRotate(); // 002E63B8
    void executeRunEdPreRotate(); // 002E6390
    void enterStandby(); // 002E624C
    void executeStandby(); // 002E5DB4

    StateMachine<EnemyHinoxCharge> mStateMachine; // 8BC
    s32 mDirection; // 8E0
    Timer mTimer; // 8E4
    BlockedDirections mBlockedDirections; // 8F0
    bool mHasHitActor; // A00
    u8 unkA01[0x3];
    RandomSelector mDirectionSelector; // A04
    s32 mAirFrames; // A1C
    s32 mStartAngle; // A20
    s32 mTargetAngle; // A24
    EaseOutAngle mEaseOutAngle; // A28
    sead::Vector3f mWalkVelocity; // A44
    s32 mWalkAnim; // A50
    f32 mTurnSpeed; // A54
    sead::Vector3f mWalkStartPosition; // A58
    sead::Vector3f mRunVelocity; // A64
    sead::Vector3f mTargetPosition; // A70
    Animator* mColorAnim; // A7C
};
