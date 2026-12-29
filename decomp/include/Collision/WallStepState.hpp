#pragma once

#include "Types.hpp"

enum WallStepState
{
    cWallStepState_Done = 0,
    cWallStepState_Stopped = 1,
    cWallStepState_NoWallAbove = 2,
    cWallStepState_Missed = 3,
};
