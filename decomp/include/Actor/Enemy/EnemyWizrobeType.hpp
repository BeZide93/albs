#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;
class EnemyParam;

// What the code compares the type of an EnemyWizrobe with; nothing of its own.
// 0x8bc bytes, as far as is known
class EnemyWizrobeType : public EnemyBase
{
public:
    EnemyWizrobeType(ActorParam* param, EnemyParam* enemyParam) : EnemyBase(param, enemyParam) {}
    SEAD_RTTI_OVERRIDE(EnemyWizrobeType, EnemyBase);
};
