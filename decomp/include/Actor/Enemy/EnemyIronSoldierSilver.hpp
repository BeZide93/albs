#pragma once

#include "Actor/Enemy/EnemyIronSoldierBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xb5c bytes
class EnemyIronSoldierSilver : public EnemyIronSoldierBase
{
public:
    EnemyIronSoldierSilver(ActorParam* param) : EnemyIronSoldierBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyIronSoldierSilver, EnemyIronSoldierBase);
    ~EnemyIronSoldierSilver(); // 003A240C

};
