#include "Actor/Boss/EnemyKnuckleMasterBossEvent.hpp"

#include "Actor/Boss/EnemyKnuckleMaster.hpp"
#include "Types.hpp"

void EnemyKnuckleMasterBossEvent::onDie()
{
    EnemyKnuckleMaster* owner = sead::DynamicCast<EnemyKnuckleMaster>(mOwner);
    if (owner == NULL) return;
    void (EnemyKnuckleMaster::*dieFunction)() = (void (EnemyKnuckleMaster::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
