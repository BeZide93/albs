#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// Darkens the item screen except for what the tutorial talks about.
// 0x84 bytes
class ItemGuideMask : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(ItemGuideMask, LayoutWindow);
    ItemGuideMask(); // 004873FC
    virtual void update(); // 00487290 v0C
    virtual void onHidden(); // 004873EC v34

    LayoutAnim mPrevAnim; // 74
    s8 mMode; // 80
    s8 mShownMode; // 81
    u8 unk82[0x2];
};
