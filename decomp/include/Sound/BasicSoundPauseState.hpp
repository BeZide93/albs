#pragma once

#include "Types.hpp"

enum BasicSoundPauseState : u8
{
    cPauseState_Normal = 0,
    cPauseState_Pausing = 1,
    cPauseState_Paused = 2,
    cPauseState_Unpausing = 3,
};
