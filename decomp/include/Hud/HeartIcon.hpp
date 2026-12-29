#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PartsPane;

// One of the hearts of a life gauge that are full or empty.
// 0x34 bytes, as far as is known
class HeartIcon : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(HeartIcon, LayoutWidget);
    void setVisible(bool isVisible); // 004A523C

    PartsPane* mPane; // 20
    LayoutAnim mStateAnim; // 24
    bool mIsFull; // 30
    u8 unk31[0x3];
};
