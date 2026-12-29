#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x80 bytes
class LoadIcon : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(LoadIcon, LayoutWindow);
    LoadIcon(); // 0044578C
    virtual void startIn(); // 00445754 v14
    virtual void onHidden(); // 00445774 v34

    LayoutAnim mLoopAnim; // 74
};
