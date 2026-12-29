#pragma once

#include "Types.hpp"

enum CmdlistParameter
{
    cCmdlistParameter_RunMode = 512,
    cCmdlistParameter_IsRunning = 513,
    cCmdlistParameter_UsedBufferSize = 514,
    cCmdlistParameter_UsedRequestCount = 515,
    cCmdlistParameter_MaxBufferSize = 516,
    cCmdlistParameter_MaxRequestCount = 517,
    cCmdlistParameter_TopBufferAddress = 518,
    cCmdlistParameter_Binding = 519,
    cCmdlistParameter_CurrentBufferAddress = 520,
    cCmdlistParameter_FinishedRequestCount = 522,
    cCmdlistParameter_Requests = 523,
    cCmdlistParameter_RunningRequestType = 524,
    cCmdlistParameter_RunningCommandBuffer = 525,
    cCmdlistParameter_HardwareState = 526,
};
