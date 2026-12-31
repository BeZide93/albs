#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"

void ToggleButton::turnOn(bool isEnabled)
{
    mTouchArea->reset();
    if (isEnabled) mIsEnabled = true;
    mIsOn = true;
    mStateMachine.change(cState_Idle);
}
