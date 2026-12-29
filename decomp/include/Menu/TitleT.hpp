#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

// The upper screen of the title: the black that it fades in from and the copyright line.
// 0x8c bytes
class TitleT : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(TitleT, LayoutWindow);
    TitleT(); // 00487038
    virtual void startIn(); // 00487030 v14

    LayoutAnim mBlackOutAnim; // 74
    LayoutAnim mCopyrightInAnim; // 80
};
