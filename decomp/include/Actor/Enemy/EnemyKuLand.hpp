#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKuLandDelegate.hpp"
#include "Actor/Enemy/EnemyKuLandJointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyKuLand;
class HitInfo;
struct S_00158D0C;
struct S_C_006C834C_8BC;
struct S_C_006C834C_8E4;
struct S_C_006C834C_8F4;
struct S_C_006C834C_900;

// 0x8fc bytes, as far as is known
struct S_00158D0C
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x518];
    s32 unk8F4; // 8F4
    s32 unk8F8; // 8F8
};

// 0x4 bytes, as far as is known
struct S_C_006C834C_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C834C_8F4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C834C_900
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C834C_8E4
{
    u8 unk0[0x4];
};

// The Ku that has come out of the water and walks after the player. It tries to stay at the player's side until its time is nearly up.
// 0x940 bytes
class EnemyKuLand : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_ToFieldSt = 1,
        cState_ToFieldEd = 2,
        cState_Chase = 3,
        cState_Reaction = 4,
        cState_Die = 5,
    };

    SEAD_RTTI_OVERRIDE(EnemyKuLand, EnemyBase);
    EnemyKuLand(ActorParam* param); // 00159374
    ~EnemyKuLand(); // 00159968
    virtual void calc(); // 00158FCC v1C
    virtual f32 getDamageRate(HitInfo* hit); // 00158CD4 v54
    void enterWait(); // 00158AF0
    void executeWait(); // 001591E4
    void enterToFieldSt(); // 00158F84
    void executeToFieldSt(); // 00158C98
    void enterToFieldEd(); // 00158F48
    void executeToFieldEd(); // 00158C70
    void enterChase(); // 00158BE4
    void executeChase(); // 001588A0
    void enterReaction(); // 00158EB4
    void executeReaction(); // 00158BAC
    void enterDie(); // 00158ABC
    void executeDie(); // 001591D4
    F3 chooseTargetOffset(); // 00158D0C

    StateMachine<EnemyKuLand> mStateMachine; // 8BC
    u8 unk8E0; // 8E0
    u8 unk8E1[0x3];
    Timer mWaitTimer; // 8E4
    f32 mSpeed; // 8F0
    Timer mChaseTimer; // 8F4
    Timer mTargetTimer; // 900
    sead::Vector3f mTargetOffset; // 90C
    f32 unk918; // 918
    EnemyKuLandDelegate mDelegate; // 91C
    EnemyKuLandJointCallback mJointCallback; // 92C
    s32 mTargetHeadAngle; // 93C
};
