#pragma once

#include "Actor/Enemy/EnemyPoe.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9c4 bytes
class EnemyGraveyardPoe : public EnemyPoe
{
public:
    EnemyGraveyardPoe(ActorParam* param) : EnemyPoe(param) {}
    SEAD_RTTI_OVERRIDE(EnemyGraveyardPoe, EnemyPoe);
    ~EnemyGraveyardPoe(); // 0032F470

};
