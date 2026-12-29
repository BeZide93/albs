#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

// The lower screen of the title.
// 0x8c bytes
class TitleB : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(TitleB, LayoutWindow);
    TitleB(); // 00486EE8

    LayoutAnim mShowAnim; // 74
    LayoutAnim mWaitAnim; // 80
};
