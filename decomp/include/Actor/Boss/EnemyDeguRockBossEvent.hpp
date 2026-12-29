#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyDeguRock;
class EnemyDeguRockBossEvent;
struct S_C_006E71C8_4;

// 0x4 bytes, as far as is known
struct S_C_006E71C8_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyDeguRockBossEvent : public BossEvent
{
public:
    EnemyDeguRockBossEvent(ActorBase* owner, bool watchesLife, void (EnemyDeguRock::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyDeguRock::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 0067573C v08

    s32 mDieFunction[2]; // 100
};
