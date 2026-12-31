#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"

class GameTextBox;
class MessageWriter;

// Tells how to open the shortcut list of the items with the slider.
// 0x7c bytes
class ItemSlideTutorial : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(ItemSlideTutorial, LayoutWindow);
    ItemSlideTutorial(); // 00472E68
    virtual void onHidden(); // 00472E64 v34
    void close(); // 00472E60

    MessageWriter* mMessageWriter; // 74
    GameTextBox* mText; // 78
};
