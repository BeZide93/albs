#pragma once

#include "Types.hpp"

enum EnemyHagureBossState
{
    cEnemyHagureBossState_DosunWait = 0,
    cEnemyHagureBossState_Move = 1,
    cEnemyHagureBossState_Seek = 2,
    cEnemyHagureBossState_Find = 3,
    cEnemyHagureBossState_BackStep = 4,
    cEnemyHagureBossState_Warp = 5,
    cEnemyHagureBossState_WarpS = 6,
    cEnemyHagureBossState_Attack = 7,
    cEnemyHagureBossState_Attack2 = 8,
    cEnemyHagureBossState_Attack3 = 9,
    cEnemyHagureBossState_Attack4 = 10,
    cEnemyHagureBossState_Attack5 = 11,
    cEnemyHagureBossState_Attack6 = 12,
    cEnemyHagureBossState_Blaze = 13,
    cEnemyHagureBossState_OffShieldDemo = 14,
    cEnemyHagureBossState_SeparationDemo = 15,
    cEnemyHagureBossState_Reaction = 16,
    cEnemyHagureBossState_ReactionWait = 17,
    cEnemyHagureBossState_Die = 18,
};
