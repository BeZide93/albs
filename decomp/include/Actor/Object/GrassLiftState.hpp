#pragma once

#include "Types.hpp"

enum GrassLiftState : u8
{
    cGrassLiftState_Wait = 0,
    cGrassLiftState_Lifted = 1,
    cGrassLiftState_Thrown = 2,
    cGrassLiftState_Fall = 3,
    cGrassLiftState_WaterDrop = 4,
};
