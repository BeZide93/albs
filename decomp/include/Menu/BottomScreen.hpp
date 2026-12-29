#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

// 0x74 bytes
class BottomScreen : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(BottomScreen, LayoutWindow);
    BottomScreen(); // 00486E28
    virtual void startIn(); // 00486DDC v14
    virtual void onHidden(); // 00486E00 v34

};

extern sead::SafeString sBottomScreenLayoutName;
