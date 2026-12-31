#pragma once

#include "Types.hpp"

enum NpcMoveState : u8
{
    cNpcMoveState_None = 0,
    cNpcMoveState_OnRail = 1,
    cNpcMoveState_AtRailEnd = 2,
};
