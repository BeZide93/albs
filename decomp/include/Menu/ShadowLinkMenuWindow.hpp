#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"

// A window that adds nothing of its own; the only one belongs to the ShadowLinkMenu.
// 0x74 bytes
class C_006F1BC0 : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(C_006F1BC0, LayoutWindow);
    C_006F1BC0(); // 00450134

};
