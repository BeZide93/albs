#pragma once

#include "Types.hpp"

enum AppletCommand
{
    cAppletCommand_WakeUp = 1,
    cAppletCommand_Request = 2,
    cAppletCommand_Response = 3,
    cAppletCommand_Exit = 4,
    cAppletCommand_Message = 5,
    cAppletCommand_HomeButtonSingle = 6,
    cAppletCommand_HomeButtonDouble = 7,
    cAppletCommand_DspSleep = 8,
    cAppletCommand_DspWakeUp = 9,
    cAppletCommand_WakeUpByExit = 10,
    cAppletCommand_WakeUpByPause = 11,
    cAppletCommand_WakeUpByCancel = 12,
    cAppletCommand_WakeUpByCancelAll = 13,
    cAppletCommand_WakeUpByPowerButton = 14,
    cAppletCommand_WakeUpToJumpHome = 15,
    cAppletCommand_RequestForSystemApplet = 16,
    cAppletCommand_WakeUpToLaunchApplication = 17,
};


namespace nn { namespace applet { s32 cmdCancelLibraryApplet(bool isApplicationEnd); } } // 001058EC
namespace nn { namespace applet { s32 cmdSetApplicationCpuTimeLimit(s32 a0, s32 limit); } } // 00105928
