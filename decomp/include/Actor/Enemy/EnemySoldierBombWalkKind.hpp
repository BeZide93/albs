#pragma once

#include "Types.hpp"

enum EnemySoldierBombWalkKind : u8
{
    cBombSoldierWalk_ToPlayer = 0,
    cBombSoldierWalk_AwayFromPlayer = 1,
    cBombSoldierWalk_Home = 2,
    cBombSoldierWalk_Random = 3,
    cBombSoldierWalk_None = 4,
};
