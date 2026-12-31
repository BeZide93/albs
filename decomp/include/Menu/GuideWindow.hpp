#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class GameTextBox;

// The line of text that says what to do while something is picked on the bottom screen.
// 0x98 bytes
class GuideWindow : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(GuideWindow, LayoutWindow);
    GuideWindow(); // 004445BC
    virtual void startWait(); // 00444160 v24
    virtual void updateWait(); // 004440F0 v28
    virtual void onHidden(); // 00444590 v34
    void updateText(); // 004441E8
    void show(s8 kind); // 00444180
    void hide(); // 004441E4

    LayoutAnim mWaitAnim; // 74
    LayoutAnim mTextChangeAnim; // 80
    GameTextBox* mTextBox; // 8C
    GameTextBox* mShadowTextBox; // 90
    s8 mKind; // 94
    bool mIsTextChanging; // 95
    u8 unk96[0x2];
};
