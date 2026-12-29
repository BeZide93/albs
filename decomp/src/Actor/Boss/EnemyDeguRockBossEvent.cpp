#include "Actor/Boss/EnemyDeguRockBossEvent.hpp"

#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Types.hpp"

void EnemyDeguRockBossEvent::onDie()
{
    EnemyDeguRock* owner = sead::DynamicCast<EnemyDeguRock>(mOwner);
    if (owner == NULL) return;
    void (EnemyDeguRock::*dieFunction)() = (void (EnemyDeguRock::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
