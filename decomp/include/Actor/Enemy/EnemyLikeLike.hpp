#pragma once

#include "Actor/Enemy/EnemyLikeLikeStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// States: 0 Walk, 1 GoHome, 2 ChasePlayer, 3 AttackPlayer, 4 EatStart, 5 Eat, 6 Spit, 7 Run, 8 Reaction, 9 Die, 10 Swallow, 11 Belch.
// 0x918 bytes, as far as is known
class EnemyLikeLike : public EnemyLikeLikeStateBase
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
        cState_Swallow = 10,
        cState_Belch = 11,
    };

    SEAD_RTTI_OVERRIDE(EnemyLikeLike, EnemyLikeLikeStateBase);
    EnemyLikeLike(ActorParam* param); // 00219C60
    ~EnemyLikeLike(); // 0021A2C4
    void releasePlayer(bool clearsEater); // 002196D8
    void enterSwallow(); // 00219C08
    void executeSwallow(); // 00219B28
    void exitSwallow(s32 next); // 00219BD0
    void enterBelch(); // 00219B88
    void executeBelch(); // 00219AC0

};
