#pragma once

#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// Only its type and its destructor are its own, the rest is EnemyBiri's.
// 0x940 bytes
class EnemyGigabari : public EnemyBiriBase
{
public:
    EnemyGigabari(ActorParam* param, EnemyParam* enemyParam) : EnemyBiriBase(param, enemyParam) {}
    SEAD_RTTI_OVERRIDE(EnemyGigabari, EnemyBiriBase);
    ~EnemyGigabari(); // 00212AC4

};
