#pragma once

#include "Actor/Enemy/EnemyPoe.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9c4 bytes
class EnemyLightGhini : public EnemyPoe
{
public:
    EnemyLightGhini(ActorParam* param) : EnemyPoe(param) {}
    SEAD_RTTI_OVERRIDE(EnemyLightGhini, EnemyPoe);
    ~EnemyLightGhini(); // 002AAD7C

};
