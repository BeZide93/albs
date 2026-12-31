#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyCoppiFallState.hpp"
#include "Actor/Enemy/EnemyCoppiShootState.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyCoppi;
class EnemyDamage;
class EnemyParam;
struct S_00122EF8_;
struct S_00122EF8__;
struct S_C_006C580C_8BC;
struct S_C_006C580C_908;

// 0x4 bytes, as far as is known
struct S_00122EF8__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00122EF8_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006C580C_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C580C_908
{
    u8 unk0[0x4];
};

// Moves as the player moves the stick, but mirrored. It shoots when the player looks at it, unless it is the slow kind.
// 0x90c bytes
class EnemyCoppi : public EnemyBase
{
public:
    enum State {
        cState_Walk = 0,
        cState_Reaction = 1,
        cState_Die = 2,
    };

    SEAD_RTTI_OVERRIDE(EnemyCoppi, EnemyBase);
    EnemyCoppi(const char* a1); // 00123768
    ~EnemyCoppi(); // 00123DB0
    virtual void calc(); // 00123070 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00123058 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00122FC8 v60
    void enterWalk(); // 00122E64
    void executeWalk(); // 00123190
    void enterReaction(); // 00122EE4
    void executeReaction(); // 00122EAC
    void enterDie(); // 004F8630
    void executeDie(); // 00123180
    void readStick(sead::Vector2f* stick, f32* outLength, s32* outAngle, s32* outRawAngle); // 00122EF8

    StateMachine<EnemyCoppi> mStateMachine; // 8BC
    f32 mStickX; // 8E0
    f32 mStickZ; // 8E4
    bool mIsSlow; // 8E8
    bool mWasPlayerFacing; // 8E9
    EnemyCoppiShootState mShootState; // 8EA
    u8 mShootTimer; // 8EB
    s32 mTargetAngle; // 8EC
    s32 mStickIgnoreFrames; // 8F0
    s32 mStickRampFrames; // 8F4
    s32 mStickRampDuration; // 8F8
    f32 mStickLength; // 8FC
    s32 mStickAngle; // 900
    EnemyCoppiFallState mFallState; // 904
    u8 unk905[0x3];
    s32 mAirFrames; // 908
};

extern EnemyParam sEnemyCoppiParam;
