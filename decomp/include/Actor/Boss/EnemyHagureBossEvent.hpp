#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyHagureBoss;
class EnemyHagureBossEvent;
struct S_C_006E722C_4;

// 0x4 bytes, as far as is known
struct S_C_006E722C_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyHagureBossEvent : public BossEvent
{
public:
    EnemyHagureBossEvent(ActorBase* owner, bool watchesLife, void (EnemyHagureBoss::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyHagureBoss::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 00675AFC v08

    s32 mDieFunction[2]; // 100
};
