#pragma once

#include "Types.hpp"

enum BossDieStep
{
    cBossDieStep_None = 0,
    cBossDieStep_Requested = 1,
    cBossDieStep_LastDamage = 2,
    cBossDieStep_StartCamera = 3,
    cBossDieStep_Explosion = 4,
    cBossDieStep_Ending = 5,
    cBossDieStep_Done = 6,
};
