#pragma once

#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x940 bytes
class EnemyBari : public EnemyBiriBase
{
public:
    EnemyBari(ActorParam* param, EnemyParam* enemyParam) : EnemyBiriBase(param, enemyParam) {}
    SEAD_RTTI_OVERRIDE(EnemyBari, EnemyBiriBase);
    ~EnemyBari(); // 004F48D8

};
