#pragma once

#include "Message/MessageWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"

// The text of the story that is told at the beginning.
// 0xe4 bytes
class StoryDemo : public MessageWindow
{
public:
    SEAD_RTTI_OVERRIDE(StoryDemo, MessageWindow);
    StoryDemo(); // 00489050

};
