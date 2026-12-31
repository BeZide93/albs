#pragma once

#include "Types.hpp"

enum FlowNodeType : u8
{
    cFlowNodeType_Message = 1,
    cFlowNodeType_Branch = 2,
    cFlowNodeType_Event = 3,
    cFlowNodeType_Entry = 4,
    cFlowNodeType_Jump = 5,
};
