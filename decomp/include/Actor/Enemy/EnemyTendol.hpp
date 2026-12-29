#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyDamage;
class EnemyTendol;
struct S_00165614;
struct S_C_006C87D4_8BC;

// 0x4 bytes, as far as is known
struct S_C_006C87D4_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00165614
{
    u8 unk0[0x4];
};

// Rises when the player comes near, circles above the place the camera looks at and dives at the player.
// 0x914 bytes
class EnemyTendol : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Surface = 1,
        cState_Fly = 2,
        cState_Attack = 3,
        cState_Hover = 4,
        cState_Reaction = 5,
        cState_Die = 6,
    };

    SEAD_RTTI_OVERRIDE(EnemyTendol, EnemyBase);
    EnemyTendol(ActorParam* param); // 001657FC
    ~EnemyTendol(); // 00165D6C
    virtual void calc(); // 00165470 v1C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00165420 v60
    void enterWait(); // 00165204
    void executeWait(); // 001657B8
    void enterSurface(); // 0016540C
    void executeSurface(); // 001651B0
    void enterFly(); // 001650DC
    void executeFly(); // 00165614
    void enterAttack(); // 0016535C
    void executeAttack(); // 00164CF4
    void enterHover(); // 00165290
    void executeHover(); // 00164C14
    void enterReaction(); // 0016541C
    void executeReaction(); // 00165214
    void enterDie(); // 001650D4
    void executeDie(); // 00165604
    void circleCamera(bool keepsAngle); // 00164B08
    void moveToTarget(f32 rate); // 00164FFC

    StateMachine<EnemyTendol> mStateMachine; // 8BC
    sead::Vector3f mTargetPosition; // 8E0
    s32 mCircleAngle; // 8EC
    s32 mRollAngle; // 8F0
    u8 unk8F4[0x8];
    f32 mLandingSpeed; // 8FC
    f32 mFollowRate; // 900
    Timer mTimer; // 904
    bool mIsPlayerNear; // 910
    u8 unk911[0x3];
};
