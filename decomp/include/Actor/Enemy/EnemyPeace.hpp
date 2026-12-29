#pragma once

#include "Actor/Enemy/EnemyPeaceBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x910 bytes
class EnemyPeace : public EnemyPeaceBase
{
public:
    EnemyPeace(ActorParam* param) : EnemyPeaceBase(param) {}
    SEAD_RTTI_OVERRIDE(EnemyPeace, EnemyPeaceBase);
    ~EnemyPeace(); // 0012C688

};
