#pragma once

#include "Types.hpp"

enum ObjPotState : u8
{
    cObjPotState_Wait = 0,
    cObjPotState_Carried = 1,
    cObjPotState_Thrown = 2,
    cObjPotState_Fall = 3,
};
