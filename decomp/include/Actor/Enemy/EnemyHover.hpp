#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyHover;
class EnemyParam;
struct S_C_006C5E64_8BC;

// 0x4 bytes, as far as is known
struct S_C_006C5E64_8BC
{
    u8 unk0[0x4];
};

// A Hover, which glides over the water in one of eight directions: toward the player when near, else by chance or away from a wall.
// 0x8f0 bytes
class EnemyHover : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Reaction = 2,
        cState_Die = 3,
    };

    SEAD_RTTI_OVERRIDE(EnemyHover, EnemyBase);
    EnemyHover(ActorParam* param); // 001273A4
    ~EnemyHover(); // 00127984
    virtual void calc(); // 00127178 v1C
    virtual void postCalc(s32 result); // 00126CF4 v20
    void placeOnWater(); // 00127004
    void enterWait(); // 00126D4C
    void executeWait(); // 00127284
    void enterWalk(); // 00126F68
    void executeWalk(); // 00127308
    void enterReaction(); // 00127174
    void executeReaction(); // 00126FCC
    void enterDie(); // 00126D44
    void executeDie(); // 00127274
    s32 getDirectionAngle(s32 direction); // 0012710C

    StateMachine<EnemyHover> mStateMachine; // 8BC
    s32 mTargetAngle; // 8E0
    f32 mSpeed; // 8E4
    s32 mWaitFrames; // 8E8
    u8 mDirection; // 8EC
    bool mHitWall; // 8ED
    u8 unk8EE[0x2];
};

extern EnemyParam sEnemyHoverParam;
