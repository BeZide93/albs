#pragma once

#include "Actor/Enemy/EnemyPeaceBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x910 bytes
class EnemyGoo : public EnemyPeaceBase
{
public:
    EnemyGoo(ActorParam* param) : EnemyPeaceBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyGoo, EnemyPeaceBase);
    ~EnemyGoo(); // 004CCFC0

};
