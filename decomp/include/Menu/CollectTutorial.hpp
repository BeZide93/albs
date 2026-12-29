#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class GameTextBox;
class MessageWriter;

// Tells on the upper screen what a thing on the gear screen is and what it does.
// 0xa4 bytes
class CollectTutorial : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(CollectTutorial, LayoutWindow);
    CollectTutorial(); // 004382D4
    virtual void startOut(); // 00437F74 v2C
    virtual void onHidden(); // 004382D0 v34
    void show(s32 item, bool isTouched); // 00437F90
    void setItem(s32 item); // 00438078

    LayoutAnim mIconAnim; // 74
    LayoutAnim mChangeAnim; // 80
    MessageWriter* mNameWriter; // 8C
    MessageWriter* mInstructionWriter; // 90
    GameTextBox* mNameText; // 94
    GameTextBox* mInstructionText; // 98
    u8 unk9C[0x8];
};
