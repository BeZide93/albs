#include "Actor/Boss/EnemyDegTailBossEvent.hpp"

#include "Actor/Boss/EnemyDegTail.hpp"
#include "Types.hpp"

void EnemyDegTailBossEvent::onDie()
{
    EnemyDegTail* owner = sead::DynamicCast<EnemyDegTail>(mOwner);
    if (owner == NULL) return;
    void (EnemyDegTail::*dieFunction)() = (void (EnemyDegTail::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
