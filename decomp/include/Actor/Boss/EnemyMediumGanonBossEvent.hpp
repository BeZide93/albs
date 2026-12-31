#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyMediumGanon;
class EnemyMediumGanonBossEvent;
struct S_C_006E7240_4;

// 0x4 bytes, as far as is known
struct S_C_006E7240_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyMediumGanonBossEvent : public BossEvent
{
public:
    EnemyMediumGanonBossEvent(ActorBase* owner, bool watchesLife, void (EnemyMediumGanon::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyMediumGanon::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 00675BBC v08

    s32 mDieFunction[2]; // 100
};
