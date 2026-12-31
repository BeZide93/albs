#pragma once

#include "Types.hpp"

enum MassYukaByunState : u8
{
    cMassYukaByunState_Wait = 0,
    cMassYukaByunState_Rise = 1,
    cMassYukaByunState_Aim = 2,
    cMassYukaByunState_Fly = 3,
    cMassYukaByunState_Broken = 4,
};
