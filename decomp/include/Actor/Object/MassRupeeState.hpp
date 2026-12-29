#pragma once

#include "Types.hpp"

enum MassRupeeState : u8
{
    cMassRupeeState_Wait = 0,
    cMassRupeeState_Taken = 1,
    cMassRupeeState_Gone = 2,
    cMassRupeeState_Hidden = 3,
};
