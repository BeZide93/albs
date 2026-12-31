#pragma once

#include "Types.hpp"

namespace nn { namespace applet { void setDspAwake(bool isAwake); } } // 00108DA8
namespace nn { namespace applet { void openSession(); } } // 00108DF8
namespace nn { namespace applet { bool cancelParameter(bool isSenderChecked, s32 sender, bool isReceiverChecked, s32 receiver); } } // 00108E90
namespace nn { namespace applet { s32 getSleepNotification(); } } // 00108EE4
namespace nn { namespace applet { void setShutdownStarted(bool isStarted); } } // 00108EF4
namespace nn { namespace applet { void setSleepNotification(u8 notification); } } // 00108F04
namespace nn { namespace applet { void clearSleepNotification(); } } // 00108F14

extern s32 data_00715828;
extern s32 data_0071582C;
