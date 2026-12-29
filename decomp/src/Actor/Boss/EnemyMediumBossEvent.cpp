#include "Actor/Boss/EnemyMediumBossEvent.hpp"

#include "Actor/Boss/EnemyMedium.hpp"
#include "Types.hpp"

void EnemyMediumBossEvent::onDie()
{
    EnemyMedium* owner = sead::DynamicCast<EnemyMedium>(mOwner);
    if (owner == NULL) return;
    void (EnemyMedium::*dieFunction)() = (void (EnemyMedium::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
