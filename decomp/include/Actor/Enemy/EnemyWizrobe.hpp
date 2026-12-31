#pragma once

#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyWizrobeType.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyDamage;
class EnemyParam;
class EnemyWizrobe;
class HitInfo;
struct S_C_006DE4EC_8BC;
struct S_C_006DE4EC_8EC;
struct S_C_006DE4EC_8F8;

// 0x4 bytes, as far as is known
struct S_C_006DE4EC_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE4EC_8EC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE4EC_8F8
{
    u8 unk0[0x4];
};

// The wizards that appear at a random point of their rail, shoot at the player once and disappear again. The children differ only in what they shoot, fire or ice.
// 0x910 bytes
class EnemyWizrobe : public EnemyWizrobeType
{
public:
    enum State {
        cState_Stop = 0,
        cState_Start = 1,
        cState_Attack = 2,
        cState_Wait = 3,
        cState_DisAppear = 4,
        cState_Reaction = 5,
        cState_Die = 6,
    };

    EnemyWizrobe(ActorParam* param); // 002FC4CC
    ~EnemyWizrobe(); // 002FCA90
    virtual void calc(); // 002FC204 v1C
    virtual void postCalc(s32 result); // 002FBCAC v20
    virtual f32 getDamageRate(HitInfo* hit); // 002FBFC4 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002FC184 v5C
    void enterStop(); // 002FBDAC
    void executeStop(); // 002FC31C
    void enterStart(); // 002FBEF4
    void executeStart(); // 002FB9CC
    void enterAttack(); // 002FBFE0
    void executeAttack(); // 002FBB10
    void enterWait(); // 002FBE10
    void executeWait(); // 002FC480
    void enterDisAppear(); // 002FC00C
    void executeDisAppear(); // 002FBE7C
    void enterReaction(); // 002FB980
    void executeReaction(); // 002FBE44
    void enterDie(); // 002FBD80
    void executeDie(); // 002FC30C
    void disableContact(); // 002FB984
    void enableContact(); // 002FC1A8

    StateMachine<EnemyWizrobe> mStateMachine; // 8BC
    f32 mAlpha; // 8E0
    f32 unk8E4; // 8E4
    s32 unk8E8; // 8E8
    Timer mStopTimer; // 8EC
    Timer mWaitTimer; // 8F8
    s32 mRail; // 904
    s32 mRailPoint; // 908
    bool mWaitsForFlag; // 90C
    bool mHasShot; // 90D
    u8 unk90E[0x2];
};

inline EnemyWizrobe::~EnemyWizrobe()
{

}

extern s32 cActorId_EnemyWizrobeIce;
extern sead::Vector3f sEnemyWizrobeShotOffset;
extern EnemyParam sEnemyWizrobeParam;
