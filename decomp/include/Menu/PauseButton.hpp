#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class GameTextBox;

// A button of the pause screen: the chosen one flashes.
// 0x4c bytes
class PauseButton : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(PauseButton, LayoutWidget);
    PauseButton(AnimLayout* parent, const sead::SafeString& name); // 00441934

    LayoutAnim mSelectAnim; // 20
    LayoutAnim mLoopAnim; // 2C
    LayoutAnim mDecideAnim; // 38
    GameTextBox* mTextPane; // 44
    bool mIsSelected; // 48
    bool mIsDecided; // 49
    u8 unk4A[0x2];
};
