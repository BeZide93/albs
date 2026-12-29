#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"

void TouchButton::enterIdle()
{
    if (mIsTouchEnabled) {
        TouchArea* touchArea = mTouchArea;
        touchArea->mFlags |= 64;
    }
    mIsPopInside = false;
    showIdle();
}

void TouchButton::enterPush()
{
    playPush();
}
