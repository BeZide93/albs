#pragma once

#include "Types.hpp"

enum AppletSleepState
{
    cAppletSleepState_AskedForReply = 1,
    cAppletSleepState_Accepted = 2,
    cAppletSleepState_Rejected = 3,
    cAppletSleepState_Asleep = 4,
    cAppletSleepState_Awake = 5,
};
