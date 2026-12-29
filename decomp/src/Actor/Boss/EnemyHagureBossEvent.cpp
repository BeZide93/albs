#include "Actor/Boss/EnemyHagureBossEvent.hpp"

#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Types.hpp"

void EnemyHagureBossEvent::onDie()
{
    EnemyHagureBoss* owner = sead::DynamicCast<EnemyHagureBoss>(mOwner);
    if (owner == NULL) return;
    void (EnemyHagureBoss::*dieFunction)() = (void (EnemyHagureBoss::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
