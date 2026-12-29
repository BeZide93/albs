#pragma once

#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyRupeeLikeStateBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class EnemyDamage;
class HitAttr;

// A Like Like that lies there as a rupee until the player comes close. States: 0 to 9 as EnemyLikeLike, 10 RupeeWait, 11 ChangeLike, 12 Erase.
// 0x930 bytes, as far as is known
class EnemyRupeeLike : public EnemyRupeeLikeStateBase
{
public:
    enum State {
        cState_Walk = 0,
        cState_GoHome = 1,
        cState_ChasePlayer = 2,
        cState_AttackPlayer = 3,
        cState_EatStart = 4,
        cState_Eat = 5,
        cState_Spit = 6,
        cState_Run = 7,
        cState_Reaction = 8,
        cState_Die = 9,
        cState_RupeeWait = 10,
        cState_ChangeLike = 11,
        cState_Erase = 12,
    };

    SEAD_RTTI_OVERRIDE(EnemyRupeeLike, EnemyRupeeLikeStateBase);
    EnemyRupeeLike(ActorParam* param); // 0026D488
    ~EnemyRupeeLike(); // 0026DE2C
    virtual void init(); // 0026CE6C v14
    virtual void calc(); // 0026D3D8 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0026D3AC v5C
    void enterRupeeWait(); // 0026CFE0
    void executeRupeeWait(); // 0026CF28
    void enterChangeLike(); // 0026D1BC
    void executeChangeLike(); // 0026CF5C
    void exitChangeLike(s32 next); // 0026D170
    void enterErase(); // 0026CEE4
    void executeErase(); // 0026CE60
    void showLikeLike(); // 0026D1E0
    void createRupeeAnim(const sead::SafeString& name, s32 modelIndex); // 0026D050
    void exitRupeeWait(s32 next); // 0026CF80

    HitAttr* mRupeeHitAttr; // 918
    ActorModel* mRupeeModel; // 91C
    Animator* mRupeeColorAnim; // 920
    Animator* mRupeeAnim; // 924
    s32 mRupeeJoint; // 928
    u8 mRupeeKind; // 92C
    u8 unk92D[0x3];
};
