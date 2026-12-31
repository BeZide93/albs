#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

// Shown when the HOME button can't be used now.
// 0x74 bytes
class HomeButtonIcon : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(HomeButtonIcon, LayoutWindow);
    HomeButtonIcon(); // 004388EC
    virtual void startWait(); // 004388C4 v24

};

extern sead::SafeString sHomeButtonIconLayoutName;
