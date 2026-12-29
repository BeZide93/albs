#pragma once

#include "Types.hpp"

enum RailWalkResult
{
    cRailWalkResult_OnWay = 0,
    cRailWalkResult_NearPoint = 1,
    cRailWalkResult_AtPoint = 2,
    cRailWalkResult_NearEnd = 3,
    cRailWalkResult_AtEnd = 4,
};
