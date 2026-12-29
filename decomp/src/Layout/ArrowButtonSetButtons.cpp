#include "Layout/ArrowButtonSetButtons.hpp"

#include "Layout/ArrowButton.hpp"
#include "Layout/ToggleButton.hpp"
#include "Types.hpp"

void ArrowButton::setButtons(s32 buttons, u8 priority)
{
    mTouchArea->mButtons = buttons;
    mTouchArea->mShortcutButtons = buttons;
    mTouchArea->mPriority = priority;
}
