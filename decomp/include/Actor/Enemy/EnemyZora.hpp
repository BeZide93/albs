#pragma once

#include "Actor/Enemy/EnemyZoraBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// The one in Hyrule.
// 0xaa0 bytes
class EnemyZora : public EnemyZoraBase
{
public:
    EnemyZora(ActorParam* param) : EnemyZoraBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyZora, EnemyZoraBase);
    ~EnemyZora(); // 00502700

};
