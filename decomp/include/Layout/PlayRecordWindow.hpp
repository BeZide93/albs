#pragma once

#include "Message/MessageWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"

// The window with the messages on the player's record after the staff roll.
// 0xe4 bytes
class PlayRecordWindow : public MessageWindow
{
public:
    SEAD_RTTI_OVERRIDE(PlayRecordWindow, MessageWindow);
    PlayRecordWindow(); // 0043898C

};
