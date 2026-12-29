#pragma once

#include "Types.hpp"

enum HipLoopMaskState : u8
{
    cHipLoopMaskState_Worn = 0,
    cHipLoopMaskState_Pulled = 1,
    cHipLoopMaskState_Falling = 2,
    cHipLoopMaskState_Gone = 3,
};
