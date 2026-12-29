#pragma once

#include "Types.hpp"

enum MediumStunPhase : u8
{
    cMediumStunPhase_None = 0,
    cMediumStunPhase_Started = 1,
    cMediumStunPhase_Running = 2,
    cMediumStunPhase_LimitReached = 3,
};
