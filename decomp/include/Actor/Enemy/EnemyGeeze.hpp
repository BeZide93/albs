#pragma once

#include "Actor/Enemy/EnemyGoozeBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xa0c bytes
class EnemyGeeze : public EnemyGoozeBase
{
public:
    EnemyGeeze(ActorParam* param) : EnemyGoozeBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyGeeze, EnemyGoozeBase);
    ~EnemyGeeze(); // 00123DC8

};
