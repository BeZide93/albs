#pragma once

#include "Types.hpp"

enum MassRockState : u8
{
    cMassRockState_Idle = 0,
    cMassRockState_Shake = 1,
    cMassRockState_Break = 2,
    cMassRockState_Lift = 3,
    cMassRockState_Gone = 4,
};
