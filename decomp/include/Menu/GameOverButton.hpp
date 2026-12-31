#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class GameTextBox;

// One of the two buttons of the game over screen.
// 0x4c bytes
class GameOverButton : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(GameOverButton, LayoutWidget);
    GameOverButton(AnimLayout* parent, const sead::SafeString& name); // 0046A86C
    void setText(const sead::SafeString& label); // 0046A7AC

    LayoutAnim mSelectAnim; // 20
    LayoutAnim mLoopAnim; // 2C
    LayoutAnim mDecideAnim; // 38
    GameTextBox* mText; // 44
    bool mIsSelected; // 48
    bool mIsDecided; // 49
    u8 unk4A[0x2];
};
