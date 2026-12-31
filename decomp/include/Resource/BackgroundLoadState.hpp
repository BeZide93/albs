#pragma once

#include "Types.hpp"

enum BackgroundLoadState : u8
{
    cBackgroundLoadState_Idle = 0,
    cBackgroundLoadState_Requested = 1,
    cBackgroundLoadState_Loading = 2,
};
