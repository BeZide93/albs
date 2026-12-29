#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyCrowly;
struct S_C_006C817C_8BC;
struct S_C_006C817C_8E0;
struct S_C_006C817C_91C;

// 0x4 bytes, as far as is known
struct S_C_006C817C_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C817C_91C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C817C_8E0
{
    u8 unk0[0x4];
};

// Crow that takes off when the player comes near and dives at them. The Kyune (actor 518) is made of the same class.
// 0x924 bytes
class EnemyCrowly : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Hovering = 1,
        cState_Attack = 2,
        cState_GoHome = 3,
        cState_Reaction = 4,
        cState_Die = 5,
    };

    SEAD_RTTI_OVERRIDE(EnemyCrowly, EnemyBase);
    EnemyCrowly(ActorParam* param); // 001569E8
    ~EnemyCrowly(); // 00156F88
    virtual void calc(); // 001566F4 v1C
    void updateBodySize(); // 00156528
    void extendBody(); // 001566B4
    void enterWait(); // 00155F20
    void executeWait(); // 001568CC
    void enterHovering(); // 001563C4
    void executeHovering(); // 00155DC4
    void enterAttack(); // 00156024
    void executeAttack(); // 0015593C
    void enterGoHome(); // 0015626C
    void executeGoHome(); // 00155BCC
    void enterReaction(); // 001563F8
    void executeReaction(); // 00155F30
    void enterDie(); // 00155DBC
    void executeDie(); // 001568BC

    StateMachine<EnemyCrowly> mStateMachine; // 8BC
    Timer mDiveTimer; // 8E0
    f32 unk8EC; // 8EC
    f32 unk8F0; // 8F0
    f32 unk8F4; // 8F4
    sead::Vector3f mTargetDirection; // 8F8
    sead::Vector3f mNormalBodySize; // 904
    f32 mClimbAcceleration; // 910
    f32 mMovedDistanceSq; // 914
    f32 mGroundHeight; // 918
    s32 mStep; // 91C
    u16 mWallClimbFrames; // 920
    u16 mBodyCheckWaitFrames; // 922
};
