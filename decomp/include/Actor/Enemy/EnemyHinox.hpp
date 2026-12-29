#pragma once

#include "Actor/Enemy/EnemyHinoxBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xa5c bytes
class EnemyHinox : public EnemyHinoxBase
{
public:
    EnemyHinox(ActorParam* param) : EnemyHinoxBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyHinox, EnemyHinoxBase);
    ~EnemyHinox(); // 00126CDC

};
