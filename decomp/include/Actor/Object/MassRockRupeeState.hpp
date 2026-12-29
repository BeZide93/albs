#pragma once

#include "Types.hpp"

enum MassRockRupeeState : u8
{
    cMassRockRupeeState_None = 0,
    cMassRockRupeeState_Start = 1,
    cMassRockRupeeState_Wait = 2,
    cMassRockRupeeState_Give = 3,
};
