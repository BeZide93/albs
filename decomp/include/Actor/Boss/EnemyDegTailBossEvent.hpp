#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyDegTail;
class EnemyDegTailBossEvent;
struct S_C_006E71B4_4;

// 0x4 bytes, as far as is known
struct S_C_006E71B4_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyDegTailBossEvent : public BossEvent
{
public:
    EnemyDegTailBossEvent(ActorBase* owner, bool watchesLife, void (EnemyDegTail::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyDegTail::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 0067567C v08

    s32 mDieFunction[2]; // 100
};
