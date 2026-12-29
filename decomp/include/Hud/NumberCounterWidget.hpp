#pragma once

#include "Hud/CounterWidget.hpp"
#include "Hud/NumberCounter.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutWindow;
class NumberCounterWidget;
struct S_C_006E5C48_48;

// 0x4 bytes, as far as is known
struct S_C_006E5C48_48
{
    u8 unk0[0x4];
};

// Counter that appears, counts to the new number and goes away again.
// 0xa0 bytes, as far as is known
class NumberCounterWidget : public CounterWidget, public NumberCounter
{
public:
    SEAD_RTTI_OVERRIDE(NumberCounterWidget, CounterWidget);
    NumberCounterWidget(s32 digitNum, s32 maxNumber, s32 stepFrames, s32 holdFrames); // 0037BAD4
    virtual void startIn(); // 0037BA40 v14
    virtual void updateWait(); // 0037B9B4 v28
    virtual void initialize(AnimLayout* layout, LayoutWindow* window); // 0037B8C0 v3C
    virtual void reset(); // 0037BAAC v40
    virtual s32 isChanged(); // 0037B860 v44
    virtual sead::SafeString* getWindowPaneName() = 0; // v50
    virtual void playEndSE(s32 soundId); // v54
    virtual void holdCountSE(s32 soundId); // v58

    u8 unk90[0x10];
};
