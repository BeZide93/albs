#pragma once

#include "Actor/Enemy/EnemyLikeLikeBase.hpp"
#include "Actor/Enemy/LikeLikeBaseState.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyLikeLike;
class EnemyLikeLikeStateBase;
class EnemyParam;
struct S_00654F80;
struct S_0065522C;
struct S_C_006E14A0_8F0;
struct S_C_006E14A0_8FC;
struct S_C_006E14A0_908;
struct S_C_006E14A0_90C;
struct S_C_006E14A0_910;

// 0x20 bytes, as far as is known
struct S_C_006E14A0_8FC
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x60 bytes, as far as is known
struct S_C_006E14A0_908
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
};

// 0x4 bytes, as far as is known
struct S_C_006E14A0_8F0
{
    u8 unk0[0x4];
};

// 0x5a0 bytes, as far as is known
struct S_00654F80
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0x914 bytes, as far as is known
struct S_0065522C
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x4];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4];
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x4cc];
    sead::Vector3f unk8BC; // 8BC
    u8 unk8C8[0x10];
    s32 unk8D8; // 8D8
    u8 unk8DC[0x14];
    StateMachine<EnemyLikeLikeStateBase> unk8F0; // 8F0
};

// 0x60 bytes, as far as is known
struct S_C_006E14A0_90C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
};

// 0x60 bytes, as far as is known
struct S_C_006E14A0_910
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    s32 unk58; // 58
    f32 unk5C; // 5C
};

// The states that EnemyLikeLike adds its own to.
// 0x918 bytes, as far as is known
class EnemyLikeLikeStateBase : public EnemyLikeLikeBase
{
public:
    SEAD_RTTI_OVERRIDE(EnemyLikeLikeStateBase, EnemyLikeLikeBase);
    EnemyLikeLikeStateBase(ActorParam* param, bool isRupeeLike, EnemyParam* enemyParam); // 006553BC
    ~EnemyLikeLikeStateBase(); // 0032FACC
    virtual void calc(); // 00654DDC v1C
    void enterWalk(); // 006548DC
    void executeWalk(); // 006552C0
    void enterGoHome(); // 006549BC
    void executeGoHome(); // 00654460
    void enterChasePlayer(); // 00654D50
    void executeChasePlayer(); // 006549D4
    void enterAttackPlayer(); // 00654D74
    void executeAttackPlayer(); // 00654B58
    void enterEatStart(); // 00654C98
    void executeEatStart(); // 00654770
    void exitEatStart(LikeLikeBaseState next); // 00654C3C
    void enterEat(); // 006546F4
    void executeEat(); // 00654F90
    void exitEat(LikeLikeBaseState next); // 00654550
    void enterSpit(); // 00654884
    void executeSpit(); // 0065522C
    void enterRun(); // 0065472C
    void executeRun(); // 0065516C
    void enterReaction(); // 00654D04
    void executeReaction(); // 00654944
    void enterDie(); // 006546A4
    void executeDie(); // 00654F80
    void exitRun(LikeLikeBaseState next); // 006545D8

    StateMachine<EnemyLikeLike> mStateMachine; // 8F0
    u8 mStateAfterEat; // 914
    u8 mStateAfterRun; // 915
    bool mIsHoldingPlayer; // 916
    u8 unk917[0x1];
};

inline EnemyLikeLikeStateBase::~EnemyLikeLikeStateBase()
{

}
