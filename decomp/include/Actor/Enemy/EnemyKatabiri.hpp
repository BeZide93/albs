#pragma once

#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x940 bytes
class EnemyKatabiri : public EnemyBiriBase
{
public:
    EnemyKatabiri(ActorParam* param, EnemyParam* enemyParam) : EnemyBiriBase(param, enemyParam) {}
    SEAD_RTTI_OVERRIDE(EnemyKatabiri, EnemyBiriBase);
    ~EnemyKatabiri(); // 002186A4

};
