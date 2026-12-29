#pragma once

#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x940 bytes
class EnemyBiri : public EnemyBiriBase
{
public:
    EnemyBiri(ActorParam* param, EnemyParam* enemyParam) : EnemyBiriBase(param, enemyParam) {}
    SEAD_RTTI_OVERRIDE(EnemyBiri, EnemyBiriBase);
    ~EnemyBiri(); // 004FDDCC

};
