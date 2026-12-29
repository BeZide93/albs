#pragma once

#include "Types.hpp"

enum FogType : u8
{
    cFogType_Linear = 0,
    cFogType_Exponential = 1,
    cFogType_ExponentialSquared = 2,
    cFogType_ExponentialEndless = 3,
    cFogType_ExponentialSquaredEndless = 4,
};
