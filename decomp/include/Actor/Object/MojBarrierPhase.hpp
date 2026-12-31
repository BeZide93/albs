#pragma once

#include "Types.hpp"

enum MojBarrierPhase : u8
{
    cMojBarrierPhase_Wait = 0,
    cMojBarrierPhase_Hit = 3,
    cMojBarrierPhase_Event = 4,
    cMojBarrierPhase_Break = 5,
};
