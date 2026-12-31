#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The lower screen in the battle tower; its animation Valid runs forward when an event starts and backward when it ends.
// 0x84 bytes
class StadiumBottom : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(StadiumBottom, LayoutWindow);
    StadiumBottom(); // 0046CAF8
    virtual void updateWait(); // 0046CA88 v28

    LayoutAnim mValidAnim; // 74
    s8 mIsInvalid; // 80
    u8 unk81[0x3];
};

extern sead::SafeString sStadiumBLayoutName;
