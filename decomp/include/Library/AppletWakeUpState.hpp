#pragma once

#include "Types.hpp"

enum AppletWakeUpState
{
    cAppletWakeUpState_Timeout = -1,
    cAppletWakeUpState_Skip = 0,
    cAppletWakeUpState_ToStart = 1,
    cAppletWakeUpState_ByExit = 2,
    cAppletWakeUpState_ByPause = 3,
    cAppletWakeUpState_ByCancel = 4,
    cAppletWakeUpState_ByCancelAll = 5,
    cAppletWakeUpState_ByPowerButton = 6,
    cAppletWakeUpState_ToJumpHome = 7,
    cAppletWakeUpState_ToLaunchApplication = 9,
};
