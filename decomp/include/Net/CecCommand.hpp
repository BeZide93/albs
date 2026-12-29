#pragma once

#include "Types.hpp"

enum CecCommand
{
    cCecCommand_None = 0,
    cCecCommand_Start = 1,
    cCecCommand_ResetStart = 2,
    cCecCommand_ReadyScan = 3,
    cCecCommand_ReadyScanWait = 4,
    cCecCommand_StartScan = 5,
    cCecCommand_Rescan = 6,
    cCecCommand_NdmResume = 7,
    cCecCommand_NdmSuspend = 8,
    cCecCommand_NdmSuspendImmediate = 9,
    cCecCommand_StopWait = 10,
    cCecCommand_Stop = 11,
    cCecCommand_StopForce = 12,
    cCecCommand_StopForceWait = 13,
    cCecCommand_ResetFilter = 14,
};
