#pragma once

#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyZoraType.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EaseOutAngle;
class EnemyDamage;
class EnemyParam;
class EnemyZoraBase;
class HitInfo;
class Rail;
struct S_C_006D3964_8BC;
struct S_C_006D3964_8BC_28;
struct S_C_006D3964_8BC_28_0;
struct S_C_006D3964_8C4;
struct S_C_006D3964_A68;
struct S_C_006D3964_A7C;

// 0x4 bytes, as far as is known
struct S_C_006D3964_A7C
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_C_006D3964_A68
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_006D3964_8C4
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_C_006D3964_8BC
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_C_006D3964_8BC_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_006D3964_8BC_28
{
    S_C_006D3964_8BC_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_C_006D3964_8BC_28_0
{
    u8 unk0[0x18];
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// What spits fire out of the water: the Zora in Hyrule and the Ku in Lorule differ in nothing but model and sounds. It comes up at the point of its rail nearest to the player.
// 0xaa0 bytes
class EnemyZoraBase : public EnemyZoraType
{
public:
    enum State {
        cState_PreWait = 0,
        cState_Wait = 1,
        cState_Appear = 2,
        cState_Rotate = 3,
        cState_ReRotate = 4,
        cState_Attack = 5,
        cState_AttackWait = 6,
        cState_Disappear = 7,
        cState_Reaction = 8,
        cState_Die = 9,
    };

    EnemyZoraBase(ActorParam* param); // 0022F198
    ~EnemyZoraBase(); // 0022F9FC
    virtual void calc(); // 0022F014 v1C
    virtual f32 getDamageRate(HitInfo* hit); // 0022E91C v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0022EF30 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0022EDD8 v60
    void enterPreWait(); // 0022EB28
    void executePreWait(); // 0022E54C
    void enterWait(); // 0022E728
    void executeWait(); // 0022F15C
    void enterAppear(); // 0022E978
    void executeAppear(); // 0022E14C
    void enterRotate(); // 0022EA84
    void executeRotate(); // 0022E3B4
    void enterReRotate(); // 0022EB6C
    void executeReRotate(); // 0022E7E0
    void enterAttack(); // 0022EA74
    void executeAttack(); // 0022E220
    void enterAttackWait(); // 0022EDC8
    void executeAttackWait(); // 0022E954
    void enterDisappear(); // 0022ED24
    void executeDisappear(); // 0022E87C
    void enterReaction(); // 0022EC10
    void executeReaction(); // 0022E844
    void enterDie(); // 0022E458
    void executeDie(); // 0022F14C

    Rail* mRail; // 8BC
    s32 mPointIndex; // 8C0
    s32 mPointNum; // 8C4
    sead::Vector3f mPoints[32]; // 8C8
    s32 mTargetAngle; // A48
    s32 mMouthJoint; // A4C
    f32 mShadowSize; // A50
    s32 mFirstWaitFrames; // A54
    bool mIsFirstWait; // A58
    u8 unkA59[0x3];
    Timer mWaitTimer; // A5C
    EaseOutAngle* mEase; // A68
    bool mHasTargetPoint; // A6C
    bool mTargetsPlayer; // A6D
    u8 unkA6E[0x2];
    sead::Vector3f mTargetPoint; // A70
    StateMachine<EnemyZoraBase> mStateMachine; // A7C
};

inline EnemyZoraBase::~EnemyZoraBase()
{

}

extern sead::SafeString sEnemyZoraMouthJointName;
extern sead::SafeString sEnemyZoraAnimNames[11];
extern EnemyParam sEnemyZoraParam;
