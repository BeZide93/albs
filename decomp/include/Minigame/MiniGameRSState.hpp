#pragma once

#include "Types.hpp"

enum MiniGameRSState : u8
{
    cMiniGameRSState_Init = 0,
    cMiniGameRSState_Start = 1,
    cMiniGameRSState_Interval = 2,
    cMiniGameRSState_FastShot = 3,
    cMiniGameRSState_Shot = 4,
    cMiniGameRSState_LastBall = 6,
    cMiniGameRSState_Finish = 7,
    cMiniGameRSState_Talk = 8,
};
