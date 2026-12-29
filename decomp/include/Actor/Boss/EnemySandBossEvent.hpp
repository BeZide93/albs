#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemySandBoss;
class EnemySandBossEvent;
struct S_C_006E71DC_4;

// 0x4 bytes, as far as is known
struct S_C_006E71DC_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemySandBossEvent : public BossEvent
{
public:
    EnemySandBossEvent(ActorBase* owner, bool watchesLife, void (EnemySandBoss::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemySandBoss::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 006757FC v08

    s32 mDieFunction[2]; // 100
};
