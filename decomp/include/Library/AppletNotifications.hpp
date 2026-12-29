#pragma once

#include "Library/AppletCommand.hpp"
#include "Library/AppletSleepState.hpp"
#include "Types.hpp"

namespace nn { namespace gxlow { s32 cmdSetLcdForceBlack(s32* session, bool isBlack); } } // 00108AA4
namespace nn { namespace os { void initializeHandle(s32* handle); } } // 00108ADC
namespace nn { namespace applet { void setWakeUpCommand(s32 command); } } // 00108AE8
namespace nn { namespace applet { s32 getHomeButtonState(); } } // 00108AF8
namespace nn { namespace applet { void setHomeButtonState(s32 state); } } // 00108B08
namespace nn { namespace applet { void setShutdownNotification(); } } // 00108B18
namespace nn { namespace applet { bool getShutdownNotification(); } } // 00108B2C
namespace nn { namespace applet { void clearShutdownNotification(); } } // 00108B3C
namespace nn { namespace applet { AppletSleepState getSleepState(); } } // 00108B50
namespace nn { namespace applet { void setPowerButtonNotification(); } } // 00108B60
namespace nn { namespace applet { bool getPowerButtonNotification(); } } // 00108B74
namespace nn { namespace applet { void clearPowerButtonNotification(); } } // 00108B84
namespace nn { namespace applet { s32 getAppletId(); } } // 00108B98
namespace nn { namespace applet { s32 tryReceiveParameter(s32* outSender, AppletCommand* outCommand, void* buffer, s32 bufferSize, s32* outReadSize, s32* outHandle, bool isTryOnly); } } // 00108BA8
