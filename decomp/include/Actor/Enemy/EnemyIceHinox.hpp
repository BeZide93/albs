#pragma once

#include "Actor/Enemy/EnemyHinoxBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xa5c bytes
class EnemyIceHinox : public EnemyHinoxBase
{
public:
    EnemyIceHinox(ActorParam* param) : EnemyHinoxBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyIceHinox, EnemyHinoxBase);
    ~EnemyIceHinox(); // 00217960

};
