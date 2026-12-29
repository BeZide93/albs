#pragma once

#include "Actor/Boss/BossEvent.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyBlackShueyes;
class EnemyBlackShueyesBossEvent;
struct S_C_006E7254_4;

// 0x4 bytes, as far as is known
struct S_C_006E7254_4
{
    s32* unk0; // 0
};

// 0x108 bytes, as far as is known
class EnemyBlackShueyesBossEvent : public BossEvent
{
public:
    EnemyBlackShueyesBossEvent(ActorBase* owner, bool watchesLife, void (EnemyBlackShueyes::*dieFunction)() = NULL) : BossEvent(owner, watchesLife) { (void (EnemyBlackShueyes::*&)())mDieFunction = dieFunction; }
    virtual void onDie(); // 00675C7C v08

    s32 mDieFunction[2]; // 100
};
