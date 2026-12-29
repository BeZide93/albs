#pragma once

#include "Types.hpp"

enum MassPotState : u8
{
    cMassPotState_Idle = 0,
    cMassPotState_Break = 1,
    cMassPotState_Remove = 2,
    cMassPotState_Shake = 3,
    cMassPotState_Gone = 4,
};
