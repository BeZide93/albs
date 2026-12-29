#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyDamage;
class MiniGameRSPeace;
struct S_C_006DBE00_8BC;
struct S_C_006DBE00_8E8;

// 0x4 bytes, as far as is known
struct S_C_006DBE00_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DBE00_8E8
{
    u8 unk0[0x4];
};

// The crab of Octoball Derby, which walks from side to side; hitting it puts all the pots back.
// 0x8f8 bytes
class MiniGameRSPeace : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Reaction = 2,
        cState_Die = 3,
    };

    SEAD_RTTI_OVERRIDE(MiniGameRSPeace, EnemyBase);
    MiniGameRSPeace(ActorParam* param); // 002C4F30
    ~MiniGameRSPeace(); // 002C5530
    virtual void calc(); // 002C4CDC v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002C4C28 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002C4C00 v60
    void enterWait(); // 002C4B54
    void executeWait(); // 002C4ED8
    void enterMove(); // 002C4AC0
    void executeMove(); // 002C4E00
    void enterReaction(); // 002C4BFC
    void executeReaction(); // 002C4BC4
    void enterDie(); // 002C4AB8
    void executeDie(); // 002C4DD8

    StateMachine<MiniGameRSPeace> mStateMachine; // 8BC
    s32 mDirection; // 8E0
    s32 mMoveAngle; // 8E4
    Timer mWaitTimer; // 8E8
    f32 mSpeed; // 8F4
};
