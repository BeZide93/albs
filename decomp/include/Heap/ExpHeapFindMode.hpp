#pragma once

#include "Types.hpp"

enum ExpHeapFindMode : u8
{
    cFindMode_FirstFit = 0,
    cFindMode_BestFit = 1,
    cFindMode_MaxSize = 2,
};
