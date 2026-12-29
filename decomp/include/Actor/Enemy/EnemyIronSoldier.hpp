#pragma once

#include "Actor/Enemy/EnemyIronSoldierBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xb5c bytes
class EnemyIronSoldier : public EnemyIronSoldierBase
{
public:
    EnemyIronSoldier(ActorParam* param) : EnemyIronSoldierBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyIronSoldier, EnemyIronSoldierBase);
    ~EnemyIronSoldier(); // 002E7220

};
