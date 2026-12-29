#pragma once

#include "Hud/CounterWidget.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutWindow;
class LiverNumberCounter;
class NumberWidget;

// The counter of the player's rupees: it runs quickly to one short of the new number, then turns the last one slowly.
// 0x94 bytes
class RupeeCounter : public CounterWidget
{
public:
    enum State {
        cState_Counting = 0,
        cState_LastOne = 1,
        cState_Hold = 2,
        cState_ChangeStandby = 3,
    };

    SEAD_RTTI_OVERRIDE(RupeeCounter, CounterWidget);
    RupeeCounter(LiverNumberCounter** heldLiverCounter); // 0036B150
    virtual void startIn(); // 0036A2B4 v14
    virtual void startWait(); // 0036A20C v24
    virtual void updateWait(); // 0036A0F0 v28
    virtual void onHidden(); // 0036B014 v34
    virtual void initialize(AnimLayout* layout, LayoutWindow* window); // 00369FDC v3C
    virtual void reset(); // 0036A324 v40
    virtual s32 isChanged(); // 00369F34 v44
    virtual void forgetNumber(); // 0036AF9C v48
    void executeCounting(); // 0036A5D8
    bool updateCount(); // 0036A638
    void enterCounting(); // 0036ADB8
    void enterLastOne(); // 0036AC08
    void executeLastOne(); // 0036A370
    void executeHold(); // 0036B06C
    void enterChangeStandby(); // 0036AFA8
    void executeChangeStandby(); // 0036AEEC
    void restart(); // 0036ABF4

    StateMachine<RupeeCounter> mStateMachine; // 3C
    NumberWidget* mNumberWidget; // 60
    LiverNumberCounter** mHeldLiverCounter; // 64
    s32 mRupeeNum; // 68
    s32 mCountGoal; // 6C
    s32 mFramesLeft; // 70
    f32 mShownNumber; // 74
    u8 mChangedDigits; // 78
    u8 mDigitModes[4]; // 79
    u8 unk7D[0x3];
    f32 mShownDigits[4]; // 80
    bool mHasCounted; // 90
    u8 unk91[0x3];
};
