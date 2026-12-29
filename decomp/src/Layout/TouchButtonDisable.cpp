#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"

void TouchButton::disable()
{
    mTouchArea->reset();
    mIsTouchEnabled = false;
    mStateMachine.change(cState_Invalid);
}
