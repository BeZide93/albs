#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"
#include "Menu/DungeonMap.hpp"
#include "Menu/DungeonMapArrowButton.hpp"
#include "Menu/DungeonMapFloorButton.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void TouchButton::executePop()
{
    if (!isAnimPlaying()) {
        if (mIsPopInside) mIsDecided = true;
        mStateMachine.change(cState_Idle);
    }
}

void DungeonMap::disableTouch()
{
    mIsTouchDisabled = true;
    s32 i = 0;
    do {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        i++;
        DungeonMapFloorButton* button = *p;
        button->mIsTouchDisabled = true;
        TouchArea* touchArea = button->mTouchArea;
        touchArea->mFlags &= ~64;
    } while (i < 4);
    mUpButton->lockTouch();
    mDownButton->lockTouch();
}

// Unlike disable(), it keeps the state and with it the look of the button.
void TouchButton::lockTouch()
{
    mIsTouchEnabled = false;
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
}
