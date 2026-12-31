#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyOctorokDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyOctorok;
class EnemyParam;
struct S_001AAE38;
struct S_001AAE38_940;
struct S_C_006CE8E8_904;
struct S_C_006CE8E8_92C;
struct S_C_006CE8E8_93C;

// 0x4 bytes, as far as is known
struct S_C_006CE8E8_904
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE8E8_93C
{
    u8 unk0[0x4];
};

// 0x968 bytes, as far as is known
struct S_001AAE38
{
    u8 unk0[0x374];
    f32 unk374; // 374
    f32 unk378; // 378
    f32 unk37C; // 37C
    u8 unk380[0x584];
    StateMachine<EnemyOctorok> unk904; // 904
    u8 unk928[0x18];
    S_001AAE38_940* unk940; // 940
    u8 unk944[0x20];
    u8 unk964; // 964
    u8 unk965[0x3];
};

// 0x4 bytes, as far as is known
struct S_001AAE38_940
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE8E8_92C
{
    u8 unk0[0x4];
};

// Octorok and Slarok: walks around its start position and spits rocks.
// 0x968 bytes
class EnemyOctorok : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Turn = 1,
        cState_Walk = 2,
        cState_AttackNormal = 3,
        cState_AttackEight = 4,
        cState_CreateRock = 5,
        cState_AttackTurn = 6,
        cState_Stiff = 7,
        cState_Reaction = 8,
        cState_Die = 9,
    };

    SEAD_RTTI_OVERRIDE(EnemyOctorok, EnemyBase);
    EnemyOctorok(ActorParam* param); // 001AB038
    ~EnemyOctorok(); // 001AB7D0
    virtual bool preCalc(); // 001AA410 v18
    virtual void calc(); // 001AAD14 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001AACFC v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001AACF8 v60
    void requestRock(); // 00288CAC
    void enterWait(); // 001AA68C
    void executeWait(); // 001AAF08
    void enterTurn(); // 001AA41C
    void executeTurn(); // 001AAEBC
    void enterWalk(); // 001AA6BC
    void executeWalk(); // 001AAF3C
    void enterAttackNormal(); // 001AACB4
    void executeAttackNormal(); // 001AAA5C
    void enterAttackEight(); // 001AAC40
    void executeAttackEight(); // 001AA9C4
    void enterCreateRock(); // 0014EB38
    void executeCreateRock(); // 001AA86C
    void enterAttackTurn(); // 001AAC14
    void executeAttackTurn(); // 001AA810
    void enterStiff(); // 001AA800
    void executeStiff(); // 001AA3EC
    void enterReaction(); // 001AAC10
    void executeReaction(); // 001AA78C
    void enterDie(); // 001AA414
    void executeDie(); // 001AAE28
    bool onCollide(ContactInfo* contact); // 001AAE38

    sead::ListImpl mRocks; // 8BC
    void* mFreeRocks; // 8C8
    void* mRockWork; // 8CC
    s32 mRockNumMax; // 8D0
    u8 unk8D4[0x30];
    StateMachine<EnemyOctorok> mStateMachine; // 904
    s32 mTargetAngle; // 928
    Timer mWalkTimer; // 92C
    s32 mMouthJoint; // 938
    s32 mShotCount; // 93C
    s32 mWallCount; // 940
    f32 mRangeSq; // 944
    Timer mReturnTimer; // 948
    EnemyOctorokDelegate mOwnCollisionDelegate; // 954
    bool mHasHitWall; // 964
    bool mTurnsLeft; // 965
    bool mReturnsHome; // 966
    u8 unk967[0x1];
};

extern s32 sEnemyOctorokTurnSpeed;
extern sead::SafeString sEnemyOctorokAnimNames[9];
extern EnemyParam sEnemyOctorokParam;
