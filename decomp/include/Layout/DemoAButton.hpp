#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

// Says that A leaves; closes when the player presses it.
// 0x80 bytes
class DemoAButton : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(DemoAButton, LayoutWindow);
    DemoAButton(); // 0047152C
    virtual void startWait(); // 0047150C v24
    virtual void updateWait(); // 004714D8 v28

    LayoutAnim mWaitAnim; // 74
};

extern sead::SafeString sDemoAButtonLayoutName;
extern sead::SafeString sDemoAButtonActionPaneName;
