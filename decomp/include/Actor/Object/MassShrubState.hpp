#pragma once

#include "Types.hpp"

enum MassShrubState : u8
{
    cMassShrubState_Idle = 0,
    cMassShrubState_CutWait = 1,
    cMassShrubState_Cut = 2,
    cMassShrubState_Fly = 3,
    cMassShrubState_Frozen = 4,
    cMassShrubState_BreakIce = 5,
    cMassShrubState_Burn = 6,
    cMassShrubState_BurnFade = 7,
    cMassShrubState_Gone = 8,
};
