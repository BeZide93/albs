#include "Actor/Boss/EnemyTogegomaBossEvent.hpp"

#include "Actor/Boss/EnemyTogegoma.hpp"
#include "Types.hpp"

void EnemyTogegomaBossEvent::onDie()
{
    EnemyTogegoma* owner = sead::DynamicCast<EnemyTogegoma>(mOwner);
    if (owner == NULL) return;
    void (EnemyTogegoma::*dieFunction)() = (void (EnemyTogegoma::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
