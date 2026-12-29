#pragma once

#include "Types.hpp"

enum EnemyKnuckleMasterState
{
    cEnemyKnuckleMasterState_Hide = 0,
    cEnemyKnuckleMasterState_FAppear = 1,
    cEnemyKnuckleMasterState_Appear = 2,
    cEnemyKnuckleMasterState_Wait = 3,
    cEnemyKnuckleMasterState_Reaction = 4,
    cEnemyKnuckleMasterState_Disappear = 5,
    cEnemyKnuckleMasterState_SlapAttack = 6,
    cEnemyKnuckleMasterState_KnuckleAttack = 7,
    cEnemyKnuckleMasterState_Down = 8,
    cEnemyKnuckleMasterState_Die = 9,
    cEnemyKnuckleMasterState_LevelUp = 10,
};
