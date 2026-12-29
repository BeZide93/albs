#pragma once

#include "Actor/Enemy/EnemyWizrobe.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x910 bytes
class EnemyWizrobeFire : public EnemyWizrobe
{
public:
    EnemyWizrobeFire(ActorParam* param) : EnemyWizrobe(param) {}
    SEAD_RTTI_OVERRIDE(EnemyWizrobeFire, EnemyWizrobe);
    ~EnemyWizrobeFire(); // 002FCAA8

};
