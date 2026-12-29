#pragma once

#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;

// One item in the bar of ItemShortCut.
// 0x8c bytes, as far as is known
class ItemShortCutPanel : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(ItemShortCutPanel, LayoutWidget);
    ItemShortCutPanel(AnimLayout* parent, const sead::SafeString& partName); // 00423158

    ItemIcon mIcon; // 20
    LayoutAnim mScrollAnim; // 70
    LayoutAnim mStateAnim; // 7C
    s8 mItem; // 88
    u8 unk89[0x3];
};
