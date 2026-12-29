#pragma once

#include "Actor/Enemy/EnemyPoe.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9c4 bytes
class EnemyForestPoe : public EnemyPoe
{
public:
    EnemyForestPoe(ActorParam* param) : EnemyPoe(param) {}
    SEAD_RTTI_OVERRIDE(EnemyForestPoe, EnemyPoe);
    ~EnemyForestPoe(); // 00261C84

};
