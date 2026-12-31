#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

// The text on an ItemSelectBalloon.
// 0x44 bytes, as far as is known
class ItemSelectText : public InOutWidget
{
public:
    SEAD_RTTI_OVERRIDE(ItemSelectText, InOutWidget);
    ItemSelectText(); // 00475B28
    virtual void startWait(); // 00475B08 v24

    LayoutAnim mLoopAnim; // 38
};
