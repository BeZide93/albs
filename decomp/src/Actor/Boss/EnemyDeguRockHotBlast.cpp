#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Enemy/AttackCollider.hpp"
#include "Types.hpp"

void EnemyDeguRock::exitHotBlastAttack(s32 next)
{
    mHotBlastAttack->disable();
}
