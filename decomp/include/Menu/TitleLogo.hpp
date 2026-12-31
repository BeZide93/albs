#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/TitleLogoPhase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// The game's logo on the title screen, with the Triforce that lights up when it is there.
// 0x88 bytes
class TitleLogo : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(TitleLogo, LayoutWindow);
    TitleLogo(); // 00489264
    virtual void startIn(); // 00489230 v14
    virtual void updateWait(); // 00489174 v28
    virtual void onHidden(); // 00489248 v34

    LayoutAnim mTriForceAnim; // 74
    TitleLogoPhase mPhase; // 80
    u8 unk84; // 84
    u8 unk85[0x3];
};
