#pragma once

#include "Actor/Enemy/EnemyLikeLikeBase.hpp"
#include "Actor/Enemy/LikeLikeBaseState.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyParam;
class EnemyRupeeLike;
class EnemyRupeeLikeStateBase;
struct S_00655F34;
struct S_006561E0;
struct S_C_006E1588_8F0;

// 0x4 bytes, as far as is known
struct S_C_006E1588_8F0
{
    u8 unk0[0x4];
};

// 0x5a0 bytes, as far as is known
struct S_00655F34
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0x914 bytes, as far as is known
struct S_006561E0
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
    StateMachine<EnemyRupeeLikeStateBase> unk8F0; // 8F0
};

// The same states as those of EnemyLikeLikeStateBase, built a second time for EnemyRupeeLike.
// 0x918 bytes, as far as is known
class EnemyRupeeLikeStateBase : public EnemyLikeLikeBase
{
public:
    SEAD_RTTI_OVERRIDE(EnemyRupeeLikeStateBase, EnemyLikeLikeBase);
    EnemyRupeeLikeStateBase(ActorParam* param, bool isRupeeLike, EnemyParam* enemyParam); // 00656370
    ~EnemyRupeeLikeStateBase(); // 0032FAE4
    virtual void calc(); // 00655D90 v1C
    void enterWalk(); // 00655890
    void executeWalk(); // 00656274
    void enterGoHome(); // 00655970
    void executeGoHome(); // 00655414
    void enterChasePlayer(); // 00655D04
    void executeChasePlayer(); // 00655988
    void enterAttackPlayer(); // 00655D28
    void executeAttackPlayer(); // 00655B0C
    void enterEatStart(); // 00655C4C
    void executeEatStart(); // 00655724
    void exitEatStart(LikeLikeBaseState next); // 00655BF0
    void enterEat(); // 006556A8
    void executeEat(); // 00655F44
    void exitEat(LikeLikeBaseState next); // 00655504
    void enterSpit(); // 00655838
    void executeSpit(); // 006561E0
    void enterRun(); // 006556E0
    void executeRun(); // 00656120
    void enterReaction(); // 00655CB8
    void executeReaction(); // 006558F8
    void enterDie(); // 00655658
    void executeDie(); // 00655F34
    void exitRun(LikeLikeBaseState next); // 0065558C

    StateMachine<EnemyRupeeLike> mStateMachine; // 8F0
    u8 mStateAfterEat; // 914
    u8 mStateAfterRun; // 915
    bool mIsHoldingPlayer; // 916
    u8 unk917[0x1];
};

inline EnemyRupeeLikeStateBase::~EnemyRupeeLikeStateBase()
{

}
