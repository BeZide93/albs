#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyWirtBody;
class EnemyWirtBodyBossEvent;
struct S_C_006E7204_4;

// 0x4 bytes, as far as is known
struct S_C_006E7204_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyWirtBodyBossEvent : public BossEvent
{
public:
    EnemyWirtBodyBossEvent(ActorBase* owner, bool watchesLife, void (EnemyWirtBody::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyWirtBody::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 0067597C v08

    s32 mDieFunction[2]; // 100
};
