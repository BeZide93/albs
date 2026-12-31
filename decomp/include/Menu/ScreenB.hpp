#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x74 bytes
class ScreenB : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(ScreenB, LayoutWindow);
    ScreenB(); // 0043B4F0
    virtual void startIn(); // 0043B484 v14
    virtual void startOut(); // 0043B4B8 v2C

};
