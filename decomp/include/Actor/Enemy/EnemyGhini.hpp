#pragma once

#include "Actor/Enemy/EnemyPoe.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9c4 bytes
class EnemyGhini : public EnemyPoe
{
public:
    EnemyGhini(ActorParam* param) : EnemyPoe(param) {}
    SEAD_RTTI_OVERRIDE(EnemyGhini, EnemyPoe);
    ~EnemyGhini(); // 00123DE0

};
