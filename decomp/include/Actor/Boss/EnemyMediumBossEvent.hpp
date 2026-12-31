#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyMedium;
class EnemyMediumBossEvent;
struct S_C_006E71A0_4;

// 0x4 bytes, as far as is known
struct S_C_006E71A0_4
{
    s32* unk0; // 0
};

// What follows when an EnemyMedium has lost all its life; it tells its owner by calling a function of it.
// 0x108 bytes, as far as is known
class EnemyMediumBossEvent : public BossEvent
{
public:
    EnemyMediumBossEvent(ActorBase* owner, bool watchesLife, void (EnemyMedium::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyMedium::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 006755BC v08

    s32 mDieFunction[2]; // 100
};
