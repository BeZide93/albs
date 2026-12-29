#pragma once

#include "Types.hpp"

enum BossEventStep
{
    cBossEventStep_None = 0,
    cBossEventStep_Requested = 1,
    cBossEventStep_Running = 2,
    cBossEventStep_EndRequested = 3,
    cBossEventStep_Ending = 4,
    cBossEventStep_Done = 5,
};
