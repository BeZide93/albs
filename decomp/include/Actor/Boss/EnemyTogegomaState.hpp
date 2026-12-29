#pragma once

#include "Types.hpp"

enum EnemyTogegomaState
{
    cEnemyTogegomaState_Wait = 0,
    cEnemyTogegomaState_OpeningPre = 1,
    cEnemyTogegomaState_OpeningMain = 2,
    cEnemyTogegomaState_OpeningEnd = 3,
    cEnemyTogegomaState_Ready = 4,
    cEnemyTogegomaState_Move = 5,
    cEnemyTogegomaState_Tornado = 6,
    cEnemyTogegomaState_Stun = 7,
    cEnemyTogegomaState_Spin = 8,
    cEnemyTogegomaState_Ride = 9,
    cEnemyTogegomaState_JumpSt = 10,
    cEnemyTogegomaState_JumpEd = 11,
    cEnemyTogegomaState_Damage = 12,
    cEnemyTogegomaState_Freeze = 13,
    cEnemyTogegomaState_Knockdown = 14,
    cEnemyTogegomaState_Transform = 15,
    cEnemyTogegomaState_Transformdown = 16,
    cEnemyTogegomaState_Die = 17,
};
