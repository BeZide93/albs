#pragma once

#include "Actor/Enemy/EnemyWizrobe.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x910 bytes
class EnemyWizrobeIce : public EnemyWizrobe
{
public:
    EnemyWizrobeIce(ActorParam* param) : EnemyWizrobe(param) {}
    SEAD_RTTI_OVERRIDE(EnemyWizrobeIce, EnemyWizrobe);
    ~EnemyWizrobeIce(); // 002BE8C4

};
