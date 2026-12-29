#pragma once

#include "Types.hpp"

enum MassYukaPeraState : u8
{
    cMassYukaPeraState_Wait = 0,
    cMassYukaPeraState_Delay = 1,
    cMassYukaPeraState_Fall = 2,
    cMassYukaPeraState_Gone = 3,
};
