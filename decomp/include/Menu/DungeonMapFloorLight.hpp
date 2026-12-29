#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

// The light behind the button of the floor that is shown.
// 0x38 bytes
class DungeonMapFloorLight : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(DungeonMapFloorLight, LayoutWidget);
    DungeonMapFloorLight(); // 00482A80

    LayoutAnim mCheckAnim; // 20
    LayoutAnim mBrightAnim; // 2C
};

extern sead::SafeString sFloorButtonBrightLayoutName;
