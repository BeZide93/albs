#pragma once

#include "Types.hpp"

enum InteractDoorState : u8
{
    cInteractDoorState_Closed = 0,
    cInteractDoorState_Opening = 1,
    cInteractDoorState_Closing = 2,
    cInteractDoorState_EndEvent = 3,
    cInteractDoorState_Open = 4,
};
