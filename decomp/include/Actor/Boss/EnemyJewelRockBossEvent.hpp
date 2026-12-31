#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyJewelRock;
class EnemyJewelRockBossEvent;
struct S_C_006E7218_4;

// 0x4 bytes, as far as is known
struct S_C_006E7218_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyJewelRockBossEvent : public BossEvent
{
public:
    EnemyJewelRockBossEvent(ActorBase* owner, bool watchesLife, void (EnemyJewelRock::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyJewelRock::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 00675A3C v08

    s32 mDieFunction[2]; // 100
};
