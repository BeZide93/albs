#pragma once

#include "Types.hpp"

enum NpcGuardManCaughtStep : u8
{
    cGuardCaughtStep_None = 0,
    cGuardCaughtStep_Found = 1,
    cGuardCaughtStep_ChangeScene = 2,
    cGuardCaughtStep_SceneChanged = 3,
};
