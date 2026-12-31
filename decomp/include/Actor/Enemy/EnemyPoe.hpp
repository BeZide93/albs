#pragma once

#include "Actor/Enemy/EnemyPoeDelegate.hpp"
#include "Actor/Enemy/EnemyPoeJointCallback.hpp"
#include "Actor/Enemy/EnemyPoeType.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyDamage;
class EnemyPoe;
struct S_001AD558;
struct S_C_006CE9D0_8BC;

// 0x4 bytes, as far as is known
struct S_C_006CE9D0_8BC
{
    u8 unk0[0x4];
};

// 0x5a0 bytes, as far as is known
struct S_001AD558
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// Base of the Poes, Hyus and Ghinis: hides, appears and floats around the player.
// 0x9c4 bytes
class EnemyPoe : public EnemyPoeType
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_MoveWait = 2,
        cState_RandomMove = 3,
        cState_EventWait = 4,
        cState_ShuffleTurn0 = 5,
        cState_ShuffleMove = 6,
        cState_ShuffleTurn1 = 7,
        cState_RoundMove = 8,
        cState_TargetMove = 9,
        cState_TargetWait = 10,
        cState_Reaction = 11,
        cState_Die = 12,
    };

    EnemyPoe(ActorParam* param); // 001AD594
    ~EnemyPoe(); // 001AE2DC
    virtual void init(); // 004F5008 v14
    virtual void calc(); // 001AD140 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001AD084 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001ACF08 v60
    void enterHide(); // 001ABBC0
    void executeHide(); // 001AD568
    void enterAppear(); // 001ABDE0
    void executeAppear(); // 001AB7E8
    void enterMoveWait(); // 001AC370
    void executeMoveWait(); // 001ABC4C
    void enterRandomMove(); // 001AC794
    void executeRandomMove(); // 001ABE78
    void enterEventWait(); // 001AC4CC
    void executeEventWait(); // 001ABCB8
    void enterShuffleTurn0(); // 001ACE40
    void executeShuffleTurn0(); // 001AC42C
    void enterShuffleMove(); // 001ACB24
    void executeShuffleMove(); // 001AC1D8
    void enterShuffleTurn1(); // 001ACEA4
    void executeShuffleTurn1(); // 001AC47C
    void enterRoundMove(); // 001AC6B0
    void executeRoundMove(); // 001ABCBC
    void enterTargetMove(); // 001AC92C
    void executeTargetMove(); // 001AC0AC
    void enterTargetWait(); // 001ACB00
    void executeTargetWait(); // 001AC1D4
    void enterReaction(); // 001AC3E0
    void executeReaction(); // 001ABC80
    void enterDie(); // 001ABB68
    void executeDie(); // 001AD558
    bool isInLight(); // 001AB87C
    bool onEvent(s32 event); // 001AB9C8

    StateMachine<EnemyPoe> mStateMachine; // 8BC
    EnemyPoeJointCallback mJointCallback; // 8E0
    s32 mFloatAngle; // 8F0
    s32 mTargetAngle; // 8F4
    sead::Vector3f mCurveEnd; // 8F8
    sead::Vector3f mCurveControl; // 904
    sead::Vector3f mCurveStart; // 910
    f32 mCurveRate; // 91C
    Timer mMoveTimer; // 920
    Timer mShuffleCounter; // 92C
    Timer mTurnTimer; // 938
    Timer mAppearTimer; // 944
    s32 mRoundSpeed; // 950
    s32 mRoundAngle; // 954
    f32* mTargetOffsets; // 958
    s32 mSlots[8]; // 95C
    s32 mMemberIds[8]; // 97C
    s32 mShuffleSeed; // 99C
    s32 mShuffleLevel; // 9A0
    s32 mShuffleFrames; // 9A4
    EnemyPoeDelegate mEventDelegate; // 9A8
    f32 mAlpha; // 9B8
    s32 mEyeAngle; // 9BC
    bool mWaitsHidden; // 9C0
    u8 unk9C1[0x3];
};

inline EnemyPoe::~EnemyPoe()
{

}

extern s32 cActorId_EnemyForestPoe;
extern s32 cActorId_EnemyLightGhini;
extern s32 sEnemyPoeSideAngle;
