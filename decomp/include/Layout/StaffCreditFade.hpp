#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// The black over the staff credits.
// 0x78 bytes
class StaffCreditFade : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(StaffCreditFade, LayoutWindow);
    StaffCreditFade(); // 004387A4
    virtual void startIn(); // 0023146C v14
    virtual void startOut(); // 00438780 v2C
    void setRate(f32 rate); // 0043879C

    f32 mRate; // 74
};
