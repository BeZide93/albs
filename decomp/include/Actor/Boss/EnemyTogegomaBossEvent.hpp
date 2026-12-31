#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyTogegoma;
class EnemyTogegomaBossEvent;
struct S_C_006E71F0_4;

// 0x4 bytes, as far as is known
struct S_C_006E71F0_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyTogegomaBossEvent : public BossEvent
{
public:
    EnemyTogegomaBossEvent(ActorBase* owner, bool watchesLife, void (EnemyTogegoma::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyTogegoma::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 006758BC v08

    s32 mDieFunction[2]; // 100
};
