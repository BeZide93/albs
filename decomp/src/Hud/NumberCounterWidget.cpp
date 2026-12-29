#include "Hud/NumberCounterWidget.hpp"

#include "Actor/EventPlayer.hpp"
#include "Hud/NumberCounter.hpp"
#include "Hud/NumberWidget.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 func_001B6C04(void*);

s32 NumberCounterWidget::isChanged()
{
    if (((NumberCounter&)*this).isHeld() == 0) {
        s32 number = ((NumberCounter&)*this).getNumber();
        if (number != -1) {
            s32 shownNumber = NumberCounter::mShownNumber;
            if (shownNumber != -1) {
                if (shownNumber == number) return 0;
                return 1;
            }
        }
        NumberCounter::mShownNumber = number;
        return 0;
    }
    return 1;
}

void NumberCounterWidget::initialize(AnimLayout* layout, LayoutWindow* window)
{
    s32 shareName[11];
    sead::SafeString* paneName = ((NumberCounter&)*this).getPaneName();
    NumberCounter::mNumberWidget->initialize(layout, *paneName);
    window->addWidget(NumberCounter::mNumberWidget);
    if (layout) new (((sead::FormatFixedSafeString<32>*)shareName)) sead::FormatFixedSafeString<32>("share[%s]", layout->mName.cstr());
    mLayout = layout;
    mFlags |= 0x18;
    mPane = layout->findPane(*getWindowPaneName());
    setShown(0);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
}

void NumberCounterWidget::updateWait()
{
    (NumberCounter::mStateMachine.mOwner->*NumberCounter::mStateMachine.mExecute[NumberCounter::mStateMachine.mState])();
    EventPlayer* events = NumberCounter::mStateMachine.mEvents;
    s32 timer = (s32)NumberCounter::mStateMachine.mTimer + 1;
    NumberCounter::mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    if (NumberCounter::mIsDone != 1) return;
    requestOut();
}

void NumberCounterWidget::startIn()
{
    s32 isNewNumber;
    setShown(1);
    f32 x5 = func_001B6C04(this);
    s32 number = ((NumberCounter&)*this).getNumber();
    if (number != -1) {
        s32 shownNumber = NumberCounter::mShownNumber;
        if (shownNumber != -1) {
            isNewNumber = shownNumber != number ? 1 : 0;
            goto L17;
        }
    }
    isNewNumber = 0;
    NumberCounter::mShownNumber = number;
L17:;
    NumberCounter::mStateMachine.change(isNewNumber ^ 1);
}

void NumberCounterWidget::reset()
{
    NumberCounter::mShownNumber = -1;
    NumberCounter::mShownNumber = ((NumberCounter&)*this).getNumber();
}

NumberCounterWidget::NumberCounterWidget(s32 digitNum, s32 maxNumber, s32 stepFrames, s32 holdFrames)
    : NumberCounter(digitNum, maxNumber, stepFrames, holdFrames)
{
    mPane = NULL;
}
