#include "Actor/Boss/EnemySandBossEvent.hpp"

#include "Actor/Boss/EnemySandBoss.hpp"
#include "Types.hpp"

void EnemySandBossEvent::onDie()
{
    EnemySandBoss* owner = sead::DynamicCast<EnemySandBoss>(mOwner);
    if (owner == NULL) return;
    void (EnemySandBoss::*dieFunction)() = (void (EnemySandBoss::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
