#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

// 0x74 bytes
class MaskKinstaButton : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(MaskKinstaButton, LayoutWindow);
    MaskKinstaButton(); // 00438AC0

};

extern sead::SafeString sMaskKinstaButtonLayoutName;
