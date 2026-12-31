#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EaseOutAngle;
class EnemyDamage;
class EnemyGapura;
class RandomSelector;
struct S_00157DFC;
struct S_C_006C8264_8BC;
struct S_C_006C8264_A34;

// 0x4 bytes, as far as is known
struct S_C_006C8264_8BC
{
    u8 unk0[0x4];
};

// 0x5a0 bytes, as far as is known
struct S_00157DFC
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0x4 bytes, as far as is known
struct S_C_006C8264_A34
{
    u8 unk0[0x4];
};

// Armored guard that patrols in four directions and rams the player. States: 0 WalkSt, 1 WalkMd, 2 WalkEd, 3 Wait, 4 AttackPlayerSt, 5 AttackPlayerMd, 6 AttackPlayerEd, 7 RotateSt, 8 Rotate, 9 Reaction, 10 Die.
// 0xa4c bytes
class EnemyGapura : public EnemyBase
{
public:
    enum State {
        cState_WalkSt = 0,
        cState_WalkMd = 1,
        cState_WalkEd = 2,
        cState_Wait = 3,
        cState_AttackPlayerSt = 4,
        cState_AttackPlayerMd = 5,
        cState_AttackPlayerEd = 6,
        cState_RotateSt = 7,
        cState_Rotate = 8,
        cState_Reaction = 9,
        cState_Die = 10,
    };

    SEAD_RTTI_OVERRIDE(EnemyGapura, EnemyBase);
    EnemyGapura(ActorParam* param); // 0015807C
    ~EnemyGapura(); // 00158888
    virtual void calc(); // 00157BF0 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00157B50 v5C
    void enterWalkSt(); // 00157744
    void executeWalkSt(); // 0015736C
    void enterWalkMd(); // 0015762C
    void executeWalkMd(); // 00157038
    void enterWalkEd(); // 001575B8
    void executeWalkEd(); // 00156FF4
    void enterWait(); // 001573C8
    void executeWait(); // 00157E0C
    void enterAttackPlayerSt(); // 00157AF0
    void executeAttackPlayerSt(); // 0015793C
    void enterAttackPlayerMd(); // 00157A24
    void executeAttackPlayerMd(); // 001578B8
    void enterAttackPlayerEd(); // 00157964
    void executeAttackPlayerEd(); // 00157890
    void enterRotateSt(); // 001577F8
    void executeRotateSt(); // 00157534
    void enterRotate(); // 0015755C
    void executeRotate(); // 00156FA0
    void enterReaction(); // 00157764
    void executeReaction(); // 0015749C
    void enterDie(); // 00157394
    void executeDie(); // 00157DFC
    bool canAttackPlayer(); // 00521A50

    StateMachine<EnemyGapura> mStateMachine; // 8BC
    s8 mDirection; // 8E0
    u8 unk8E1[0x3];
    Timer mTimer; // 8E4
    BlockedDirections mBlockedDirections; // 8F0
    bool mHasHitActor; // A00
    u8 unkA01[0x3];
    RandomSelector* mDirectionSelector; // A04
    sead::Vector3f mLastPosition; // A08
    sead::Vector3f mHomePosition; // A14
    s32 mTargetAngle; // A20
    EaseOutAngle* mEaseOutAngle; // A24
    bool mIsApproachingPlayer; // A28
    bool mTurnsRight; // A29
    u8 unkA2A[0x2];
    s32 mNextState; // A2C
    bool mIsFirstWait; // A30
    u8 unkA31[0x3];
    Timer mAttackWaitTimer; // A34
    f32 mAttackSpeed; // A40
    u8 unkA44[0x4];
    f32 mModelHeight; // A48
};
