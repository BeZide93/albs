#pragma once

#include "Types.hpp"

enum MojDoorKeyStep : u8
{
    cDoorKeyStep_Closed = 0,
    cDoorKeyStep_Opening = 1,
    cDoorKeyStep_EndEvent = 2,
    cDoorKeyStep_Opened = 3,
};
