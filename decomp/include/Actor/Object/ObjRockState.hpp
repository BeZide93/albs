#pragma once

#include "Types.hpp"

enum ObjRockState : u8
{
    cObjRockState_Wait = 0,
    cObjRockState_Lifted = 1,
    cObjRockState_Thrown = 2,
    cObjRockState_Fall = 3,
    cObjRockState_WaterDrop = 4,
    cObjRockState_SinkSand = 5,
};
