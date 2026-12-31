#pragma once

#include "Types.hpp"

enum ActivateCondition : u16
{
    cActivateCondition_All = 0,
    cActivateCondition_InOrder = 1,
    cActivateCondition_Number = 2,
    cActivateCondition_NumberClears = 3,
};
