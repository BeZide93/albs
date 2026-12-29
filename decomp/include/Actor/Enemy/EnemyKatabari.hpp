#pragma once

#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x940 bytes
class EnemyKatabari : public EnemyBiriBase
{
public:
    EnemyKatabari(ActorParam* param, EnemyParam* enemyParam) : EnemyBiriBase(param, enemyParam) {}
    SEAD_RTTI_OVERRIDE(EnemyKatabari, EnemyBiriBase);
    ~EnemyKatabari(); // 0021868C

};
