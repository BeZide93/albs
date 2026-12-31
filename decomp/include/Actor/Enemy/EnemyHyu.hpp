#pragma once

#include "Actor/Enemy/EnemyPoe.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9c4 bytes
class EnemyHyu : public EnemyPoe
{
public:
    EnemyHyu(ActorParam* param) : EnemyPoe(param) {}
    SEAD_RTTI_OVERRIDE(EnemyHyu, EnemyPoe);
    ~EnemyHyu(); // 004CCFD8

};
