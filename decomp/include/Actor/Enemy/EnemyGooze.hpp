#pragma once

#include "Actor/Enemy/EnemyGoozeBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xa0c bytes
class EnemyGooze : public EnemyGoozeBase
{
public:
    EnemyGooze(ActorParam* param) : EnemyGoozeBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyGooze, EnemyGoozeBase);
    ~EnemyGooze(); // 00126CC4

};
