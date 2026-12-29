#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyCreepee;
class EnemyParam;
struct S_C_006CE290_8BC;
struct S_C_006CE290_8F4;

// 0x4 bytes, as far as is known
struct S_C_006CE290_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE290_8F4
{
    u8 unk0[0x4];
};

// A Creepee: flies in circles around the player and drops a bomb from its mouth. Actor 589 is the normal one, 590 the one with ice bombs.
// 0x908 bytes
class EnemyCreepee : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Chase = 1,
        cState_AttackSt = 2,
        cState_Attack = 3,
        cState_AttackWait = 4,
        cState_Hovering = 5,
        cState_GoHome = 6,
        cState_Reaction = 7,
        cState_Die = 8,
    };

    SEAD_RTTI_OVERRIDE(EnemyCreepee, EnemyBase);
    EnemyCreepee(ActorParam* param); // 0019E4D4
    ~EnemyCreepee(); // 0019EBD8
    virtual void calc(); // 0019E218 v1C
    void enterWait(); // 0019DDD8
    void executeWait(); // 0019E3EC
    void enterChase(); // 0019DE20
    void executeChase(); // 0019D3C8
    void enterAttackSt(); // 0019E144
    void executeAttackSt(); // 0019DB78
    void enterAttack(); // 0019DF20
    void executeAttack(); // 0019D808
    void enterAttackWait(); // 0019E1E8
    void executeAttackWait(); // 0019DEF8
    void enterHovering(); // 0019E178
    void executeHovering(); // 0019DD5C
    void exitHovering(s32 next); // 0019E138
    void enterGoHome(); // 0019DF4C
    void executeGoHome(); // 0019DA20
    void enterReaction(); // 0019E1E4
    void executeReaction(); // 0019DDE8
    void enterDie(); // 0019DB70
    void executeDie(); // 0019E3DC
    s32 getCircleAngle(f32* outDistance, bool isNewSwing); // 0019D5C4
    s32 getAttackAngle(f32* speed, bool* outIsNear, bool* outIsFar); // 0019DF7C

    StateMachine<EnemyCreepee> mStateMachine; // 8BC
    s32 mSpeedPhase; // 8E0
    s32 mBobPhase; // 8E4
    s32 mDistancePhase; // 8E8
    f32 mSpeed; // 8EC
    f32 mBaseHeight; // 8F0
    Timer mChaseTimer; // 8F4
    s32 mMouthJoint; // 900
    bool mIsClockwise; // 904
    u8 unk905[0x3];
};

extern s32 cActorId_EnemyCreepee;
extern sead::SafeString sEnemyCreepeeAnimNames[5];
extern EnemyParam sEnemyCreepeeParam;
extern EnemyParam sEnemyIceCreepeeParam;
