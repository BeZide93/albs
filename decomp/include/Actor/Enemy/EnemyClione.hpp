#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyClioneJointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyClione;
class EnemyParam;
struct S_001551C4;
struct S_C_006C8094_8BC;
struct S_C_006C8094_910;
struct S_C_006C8094_91C;

// 0x4 bytes, as far as is known
struct S_C_006C8094_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C8094_910
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C8094_91C
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_001551C4
{
    u8 unk0[0x4];
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// Floats above the player's reach, circles the player in swimming strokes and lays three bombs at a time.
// 0x930 bytes
class EnemyClione : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_Wait = 2,
        cState_Chase = 3,
        cState_BombSt = 4,
        cState_BombEd = 5,
        cState_GoHome = 6,
        cState_Reaction = 7,
        cState_Die = 8,
    };

    SEAD_RTTI_OVERRIDE(EnemyClione, EnemyBase);
    EnemyClione(ActorParam* param); // 001551C4
    ~EnemyClione(); // 00155924
    virtual void calc(); // 00154F1C v1C
    void enterHide(); // 00154BC8
    void executeHide(); // 001550CC
    void enterAppear(); // 00154D38
    void executeAppear(); // 00154918
    void exitAppear(s32 next); // 00154D28
    void enterWait(); // 00154C18
    void executeWait(); // 001550F8
    void enterChase(); // 00154C60
    void executeChase(); // 00154460
    void enterBombSt(); // 00154EB8
    void executeBombSt(); // 001549D4
    void enterBombEd(); // 00154DA8
    void executeBombEd(); // 001549AC
    void enterGoHome(); // 00154EE8
    void executeGoHome(); // 001549FC
    void enterReaction(); // 00154F18
    void executeReaction(); // 00154C28
    void enterDie(); // 00154BC0
    void executeDie(); // 001550BC
    s32 chooseMoveAngle(bool isNewStroke); // 001546BC

    StateMachine<EnemyClione> mStateMachine; // 8BC
    EnemyClioneJointCallback mJointCallback; // 8E0
    s32 mStrokePhase; // 8F8
    s32 mFloatPhase; // 8FC
    s32 mDistancePhase; // 900
    s32 unk904; // 904
    f32 mStrokeSpeed; // 908
    f32 mGroundHeight; // 90C
    Timer mChaseTimer; // 910
    Timer mAppearTimer; // 91C
    s32 unk928; // 928
    bool mIsCirclingBackward; // 92C
    u8 unk92D[0x3];
};

extern sead::SafeString sEnemyClioneAnimNames[6];
extern sead::Vector3f sEnemyClioneExtraSphereOffset;
extern EnemyParam sEnemyClioneParam;
