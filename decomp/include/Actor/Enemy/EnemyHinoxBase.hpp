#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/EnemyHinoxType.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EaseOutAngle;
class EnemyDamage;
class EnemyHinoxBase;
class EnemyJointModel;
class EnemyParam;
class RandomSelector;
struct S_00263620;
struct S_00263620_8E4;
struct S_0026376C;
struct S_0026376C_420;
struct S_002637C8;
struct S_002637C8_A14;
struct S_00263920;
struct S_00263A08;
struct S_00263A08_420;
struct S_00263A08_A14;
struct S_002640D4;
struct S_002642B0;
struct S_002642B0_A14;
struct S_C_006D7304_8BC;
struct S_C_006D7304_A08;
struct S_C_006D7304_A44;
struct S_C_006D7304_A44_18;

// 0xa5c bytes, as far as is known
struct S_0026376C
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x38];
    S_0026376C_420* unk420; // 420
    u8 unk424[0x634];
    u8 unkA58; // A58
    u8 unkA59[0x3];
};

// 0x32 bytes, as far as is known
struct S_0026376C_420
{
    u8 unk0[0x22];
    u8 unk22; // 22
    u8 unk23[0xd];
    u16 unk30; // 30
};

// 0xa58 bytes, as far as is known
struct S_002637C8
{
    u8 unk0[0x3dc];
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d5];
    u8 unk8C1; // 8C1
    u8 unk8C2[0x14a];
    s32 unkA0C; // A0C
    s32 unkA10; // A10
    S_002637C8_A14* unkA14; // A14
    s32 unkA18; // A18
    s32 unkA1C; // A1C
    s32 unkA20; // A20
    s32 unkA24; // A24
    f32 unkA28; // A28
    u8 unkA2C[0x1c];
    u8 unkA48; // A48
    u8 unkA49[0x3];
    sead::Vector3f unkA4C; // A4C
};

// 0xa40 bytes, as far as is known
struct S_00263920
{
    u8 unk0[0x3dc];
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d0];
    StateMachine<EnemyHinoxBase> unk8BC; // 8BC
    u8 unk8E0[0x130];
    s32 unkA10; // A10
    EaseOutAngle* unkA14; // A14
    s32 unkA18; // A18
    s32 unkA1C; // A1C
    u8 unkA20[0x8];
    f32 unkA28; // A28
    u8 unkA2C[0xc];
    s32 unkA38; // A38
    s32 unkA3C; // A3C
};

// 0xa58 bytes, as far as is known
struct S_00263A08
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x34];
    S_00263A08_420* unk420; // 420
    u8 unk424[0x49d];
    u8 unk8C1; // 8C1
    u8 unk8C2[0x14a];
    s32 unkA0C; // A0C
    s32 unkA10; // A10
    S_00263A08_A14* unkA14; // A14
    s32 unkA18; // A18
    s32 unkA1C; // A1C
    s32 unkA20; // A20
    s32 unkA24; // A24
    f32 unkA28; // A28
    u8 unkA2C[0x1c];
    u8 unkA48; // A48
    u8 unkA49[0x3];
    sead::Vector3f unkA4C; // A4C
};

// 0x23 bytes, as far as is known
struct S_00263A08_420
{
    u8 unk0[0x22];
    u8 unk22; // 22
};

// 0x4 bytes, as far as is known
struct S_C_006D7304_A08
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D7304_8BC
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_C_006D7304_A44
{
    u8 unk0[0x18];
    S_C_006D7304_A44_18* unk18; // 18
};

// 0x5a0 bytes, as far as is known
struct S_002640D4
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0xa58 bytes, as far as is known
struct S_00263620
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d0];
    StateMachine<EnemyHinoxBase> unk8BC; // 8BC
    s8 unk8E0; // 8E0
    u8 unk8E1[0x3];
    S_00263620_8E4* unk8E4; // 8E4
    s32 unk8E8; // 8E8
    f32 unk8EC; // 8EC
    BlockedDirections unk8F0; // 8F0
    u8 unkA00[0xc];
    s32 unkA0C; // A0C
    s32 unkA10; // A10
    u8 unkA14[0x10];
    s32 unkA24; // A24
    u8 unkA28[0x20];
    u8 unkA48; // A48
    u8 unkA49[0x3];
    sead::Vector3f unkA4C; // A4C
};

// 0x40c bytes, as far as is known
struct S_002642B0
{
    u8 unk0[0x3d0];
    S_003241A4_ unk3D0; // 3D0
    sead::Matrix34f unk3DC; // 3DC
};

// 0x1c bytes, as far as is known
struct S_002637C8_A14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_00263A08_A14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x168 bytes, as far as is known
struct S_C_006D7304_A44_18
{
    u8 unk0[0x74];
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    u8 unk80[0xe4];
    s32 unk164; // 164
};

// 0x4 bytes, as far as is known
struct S_00263620_8E4
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_002642B0_A14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
};

// A one-eyed giant that runs at the player and throws bombs, more of them when it is angry. States: 0 Fall, 1 RunSt, 2 Walk, 3 RunEd, 4 Wait, 5 RotateWait, 6 Throw, 7 Reaction, 8 Die, 9 RunEdPreRotate, 10 RotateForThrow, 11 AngryThrow.
// 0xa5c bytes
class EnemyHinoxBase : public EnemyHinoxType
{
public:
    enum State {
        cState_Fall = 0,
        cState_RunSt = 1,
        cState_Walk = 2,
        cState_RunEd = 3,
        cState_Wait = 4,
        cState_RotateWait = 5,
        cState_Throw = 6,
        cState_Reaction = 7,
        cState_Die = 8,
        cState_RunEd_PreRotate = 9,
        cState_RotateForThrow = 10,
        cState_AngryThrow = 11,
    };

    EnemyHinoxBase(ActorParam* param); // 0026463C
    ~EnemyHinoxBase(); // 00264FA0
    virtual void calc(); // 00263E4C v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00263D84 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00263C08 v60
    void enterFall(); // 00262EBC
    void executeFall(); // 002640E4
    void enterRunSt(); // 002631E4
    void executeRunSt(); // 00262CF4
    void enterWalk(); // 00262FF8
    void executeWalk(); // 002642B0
    void enterRunEd(); // 00263180
    void executeRunEd(); // 00262CBC
    void enterWait(); // 00262F44
    void executeWait(); // 0026410C
    void enterRotateWait(); // 002637C8
    void executeRotateWait(); // 00263548
    void enterThrow(); // 00263220
    void executeThrow(); // 00262D1C
    void enterReaction(); // 002635FC
    void executeReaction(); // 00263124
    void enterDie(); // 00262E88
    void executeDie(); // 002640D4
    void enterRunEdPreRotate(); // 00263BBC
    void executeRunEdPreRotate(); // 002639E0
    void enterRotateForThrow(); // 00263A08
    void executeRotateForThrow(); // 00263920
    void enterAngryThrow(); // 0026376C
    void executeAngryThrow(); // 0026324C
    s32 chooseDirection(bool* isTowardPlayer); // 00263620
    bool isPlayerInFront(); // 0053A254

    StateMachine<EnemyHinoxBase> mStateMachine; // 8BC
    s8 mDirection; // 8E0
    u8 unk8E1[0x3];
    Timer mTimer; // 8E4
    BlockedDirections mBlockedDirections; // 8F0
    bool mHasHitActor; // A00
    u8 unkA01[0x3];
    RandomSelector* mDirectionSelector; // A04
    s32 mAirFrames; // A08
    s32 mStartAngle; // A0C
    s32 mTargetAngle; // A10
    EaseOutAngle* mEaseOutAngle; // A14
    sead::Vector3f mWalkVelocity; // A18
    s32 mWalkAnim; // A24
    f32 mTurnSpeed; // A28
    sead::Vector3f mWalkStartPosition; // A2C
    s32 mBombNum; // A38
    s32 mBombsLeft; // A3C
    s32 mBombJoint; // A40
    EnemyJointModel* mBombModel; // A44
    bool mIsRunning; // A48
    u8 unkA49[0x3];
    sead::Vector3f mRunVelocity; // A4C
    bool mHasPlayerComeNear; // A58
    u8 unkA59[0x3];
};

inline EnemyHinoxBase::~EnemyHinoxBase()
{

}

extern sead::SafeString sEnemyHinoxBombJointName;
extern sead::SafeString sEnemyHinoxAnimNames[15];
extern EnemyParam sEnemyIceHinoxParam;
