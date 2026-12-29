#pragma once

#include "Types.hpp"

enum MassGrassState : u8
{
    cMassGrassState_Idle = 0,
    cMassGrassState_CutWait = 1,
    cMassGrassState_Burn = 2,
    cMassGrassState_Frozen = 3,
    cMassGrassState_Lifted = 4,
    cMassGrassState_Gone = 5,
};
