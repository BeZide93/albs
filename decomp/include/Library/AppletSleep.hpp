#pragma once

#include "Library/AppletCommand.hpp"
#include "Types.hpp"

struct S_00109014;

// 0x4 bytes, as far as is known
struct S_00109014
{
    s32 unk0; // 0
};

namespace nn { namespace applet { s32 getHomeButtonNotification(); } } // 00108FBC
namespace nn { namespace applet { void setHomeButtonNotification(u8 notification); } } // 00108FCC
namespace nn { namespace applet { void clearHomeButtonNotification(); } } // 00108FDC
namespace nn { namespace applet { void sendSleepNotificationComplete(); } } // 00108FF0
namespace nn { namespace applet { s32 sendParameter(s32 receiver, AppletCommand command, void* parameter, s32 parameterSize, s32 handle, s32 unused, s32 timeoutLow, s32 timeoutHigh); } } // 00109014
namespace nn { namespace applet { s32 cmdSleepSystem(s32 a0, s32 a1); } } // 00109208
