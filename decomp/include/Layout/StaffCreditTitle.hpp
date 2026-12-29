#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x2c bytes, as far as is known
class StaffCreditTitle : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(StaffCreditTitle, LayoutWidget);
    StaffCreditTitle(); // 00428DAC
    virtual void startIn(); // 00428D8C v14
    virtual void updateWait(); // 00428D64 v28

    LayoutAnim mInOutAnim; // 20
};
