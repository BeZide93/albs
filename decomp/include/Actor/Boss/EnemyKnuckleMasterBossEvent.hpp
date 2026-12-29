#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyKnuckleMaster;
class EnemyKnuckleMasterBossEvent;
struct S_C_006E7268_4;

// 0x4 bytes, as far as is known
struct S_C_006E7268_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyKnuckleMasterBossEvent : public BossEvent
{
public:
    EnemyKnuckleMasterBossEvent(ActorBase* owner, bool watchesLife, void (EnemyKnuckleMaster::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyKnuckleMaster::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 00675D3C v08

    s32 mDieFunction[2]; // 100
};
