#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyRopaJointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyParam;
class EnemyRopa;
struct S_C_006EDEA0_8BC;

// 0x4 bytes, as far as is known
struct S_C_006EDEA0_8BC
{
    u8 unk0[0x4];
};

// A Ropa: it waits a little and then jumps toward the player.
// 0x934 bytes
class EnemyRopa : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Jump = 1,
        cState_Reaction = 2,
        cState_Die = 3,
    };

    SEAD_RTTI_OVERRIDE(EnemyRopa, EnemyBase);
    EnemyRopa(ActorParam* param); // 00500540
    ~EnemyRopa(); // 00500C18
    virtual void calc(); // 00500070 v1C
    void enterWait(); // 004FFF80
    void executeWait(); // 005004F0
    void enterJump(); // 004FFC28
    void executeJump(); // 0050023C
    void enterReaction(); // 00500034
    void executeReaction(); // 004FFFDC
    void enterDie(); // 004FFC20
    void executeDie(); // 0050022C

    StateMachine<EnemyRopa> mStateMachine; // 8BC
    f32 mSpeed; // 8E0
    f32 mBaseChaseRadius; // 8E4
    f32 mChaseRadius; // 8E8
    s32 mMoveAngle; // 8EC
    EnemyRopaJointCallback mJointCallback; // 8F0
    s32 mTiltStep; // 920
    Timer mJumpTimer; // 924
    s32 mWaitLoopNum; // 930
};

extern s32 sEnemyRopaFallTilt;
extern sead::Vector3f sEnemyRopaSphereOffset;
extern EnemyParam sEnemyRopaParam;
