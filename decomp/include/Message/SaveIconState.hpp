#pragma once

#include "Types.hpp"

enum SaveIconState : u8
{
    cSaveIconState_None = 0,
    cSaveIconState_In = 1,
    cSaveIconState_Loop = 2,
    cSaveIconState_LoopEnd = 3,
    cSaveIconState_Out = 4,
};
