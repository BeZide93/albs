#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"

class GameTextBox;
class MessageWriter;

// The upper screen's text while the software keyboard is open.
// 0x7c bytes
class KeyBoardGuide : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(KeyBoardGuide, LayoutWindow);
    KeyBoardGuide(); // 00475CC4
    virtual void startIn(); // 00475C24 v14
    virtual void onHidden(); // 00475CC0 v34

    GameTextBox* mText; // 74
    MessageWriter* mWriter; // 78
};
