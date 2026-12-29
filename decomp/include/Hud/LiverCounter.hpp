#pragma once

#include "Hud/CounterWidget.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutWindow;
class NumberCounter;

// The monster parts of the three kinds at the edge of the screen.
// 0x7c bytes
class LiverCounter : public CounterWidget
{
public:
    SEAD_RTTI_OVERRIDE(LiverCounter, CounterWidget);
    LiverCounter(); // 00369EF0
    virtual void startIn(); // 00369B60 v14
    virtual void updateWait(); // 00369AA0 v28
    virtual void initialize(AnimLayout* layout, LayoutWindow* window); // 0036972C v3C
    virtual void reset(); // 00369E50 v40
    virtual s32 isChanged(); // 003696D4 v44
    virtual void setShown(s32 isShown); // 00369E0C v4C
    void setHeldNum(s32 kind); // 00369ED0
    void restart(); // 00369E80

    sead::PtrArrayImpl mCounters; // 3C
    void* mCounterBuffer[3]; // 48
    sead::Vector3f mPositions[3]; // 54
    NumberCounter* mHeldCounter; // 78
};
