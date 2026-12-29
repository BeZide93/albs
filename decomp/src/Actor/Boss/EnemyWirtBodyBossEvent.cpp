#include "Actor/Boss/EnemyWirtBodyBossEvent.hpp"

#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Types.hpp"

void EnemyWirtBodyBossEvent::onDie()
{
    EnemyWirtBody* owner = sead::DynamicCast<EnemyWirtBody>(mOwner);
    if (owner == NULL) return;
    void (EnemyWirtBody::*dieFunction)() = (void (EnemyWirtBody::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
