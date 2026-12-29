#pragma once

#include "Types.hpp"

enum SoldierBaseState
{
    cSoldierBaseState_Wait = 0,
    cSoldierBaseState_Walk = 1,
    cSoldierBaseState_Search = 2,
    cSoldierBaseState_Find = 3,
    cSoldierBaseState_Reaction = 4,
    cSoldierBaseState_Die = 5,
    cSoldierBaseState_Appear = 6,
    cSoldierBaseState_GrassAppear = 7,
    cSoldierBaseState_AppearAfter = 8,
};
