#pragma once

#include "Types.hpp"

enum EnemyWirtBodyState
{
    cEnemyWirtBodyState_Hide = 0,
    cEnemyWirtBodyState_AppearPre = 1,
    cEnemyWirtBodyState_AppearMain = 2,
    cEnemyWirtBodyState_AppearPost = 3,
    cEnemyWirtBodyState_EventStop = 4,
    cEnemyWirtBodyState_Wait = 5,
    cEnemyWirtBodyState_Round = 6,
    cEnemyWirtBodyState_ToSecond = 7,
    cEnemyWirtBodyState_AttackReady = 8,
    cEnemyWirtBodyState_AttackShot = 9,
    cEnemyWirtBodyState_AttackRecovery = 10,
    cEnemyWirtBodyState_AttackWait = 11,
    cEnemyWirtBodyState_ToJump = 12,
    cEnemyWirtBodyState_Tame = 13,
    cEnemyWirtBodyState_Jump = 14,
    cEnemyWirtBodyState_Ground = 15,
    cEnemyWirtBodyState_ToLaser = 16,
    cEnemyWirtBodyState_LaserReady = 17,
    cEnemyWirtBodyState_LaserShot = 18,
    cEnemyWirtBodyState_Reaction = 19,
    cEnemyWirtBodyState_Die = 20,
};
