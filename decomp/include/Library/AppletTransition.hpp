#pragma once

#include "Types.hpp"

enum AppletTransition
{
    cAppletTransition_None = 0,
    cAppletTransition_CancelLibraryApplet = 3,
    cAppletTransition_LibraryApplet = 4,
    cAppletTransition_SystemApplet = 5,
    cAppletTransition_Close = 9,
    cAppletTransition_HomeMenu = 14,
    cAppletTransition_Enable = 98,
};
