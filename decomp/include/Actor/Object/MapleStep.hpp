#pragma once

#include "Types.hpp"

enum MapleStep : u8
{
    cMapleStep_Come = 0,
    cMapleStep_Talk = 1,
    cMapleStep_Rise = 2,
    cMapleStep_FlyOff = 3,
    cMapleStep_WaitForMenu = 4,
    cMapleStep_Arrive = 5,
    cMapleStep_SetDown = 6,
    cMapleStep_Leave = 7,
    cMapleStep_End = 8,
};
