#pragma once

#include "Types.hpp"

enum MassIceBlockState : u8
{
    cMassIceBlockState_Whole = 0,
    cMassIceBlockState_Lifted = 1,
    cMassIceBlockState_Broken = 2,
    cMassIceBlockState_Melted = 3,
    cMassIceBlockState_Gone = 4,
};
