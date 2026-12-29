#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;
class EnemyParam;

// Only the type that sead::DynamicCast knows EnemyZoraBase by.
// 0x8bc bytes, as far as is known
class EnemyZoraType : public EnemyBase
{
public:
    EnemyZoraType(ActorParam* param, EnemyParam* enemyParam) : EnemyBase(param, enemyParam) {}
    SEAD_RTTI_OVERRIDE(EnemyZoraType, EnemyBase);
};
