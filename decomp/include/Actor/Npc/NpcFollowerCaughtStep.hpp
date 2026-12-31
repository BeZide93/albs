#pragma once

#include "Types.hpp"

enum NpcFollowerCaughtStep
{
    cCaughtStep_None = 0,
    cCaughtStep_Hit = 1,
    cCaughtStep_Scene = 2,
    cCaughtStep_SceneEnd = 3,
    cCaughtStep_LeaveStage = 4,
};
