#pragma once

#include "Types.hpp"

enum FlowEventResult
{
    cFlowEventResult_Done = 0,
    cFlowEventResult_DoneThisFrame = 1,
    cFlowEventResult_Wait = 2,
};
