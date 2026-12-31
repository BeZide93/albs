#pragma once

#include "Types.hpp"

enum FlowBranchKind : u16
{
    cFlowBranchKind_Choice2 = 3,
    cFlowBranchKind_Choice3 = 4,
    cFlowBranchKind_Choice4 = 5,
    cFlowBranchKind_Rupees = 6,
    cFlowBranchKind_Random2 = 7,
    cFlowBranchKind_Random3 = 8,
    cFlowBranchKind_Random4 = 9,
    cFlowBranchKind_EventFlag = 10,
    cFlowBranchKind_MapFlag0 = 11,
    cFlowBranchKind_MapFlag1 = 12,
    cFlowBranchKind_MapFlag2 = 13,
    cFlowBranchKind_MapFlag3 = 14,
    cFlowBranchKind_FlagNum = 15,
};
