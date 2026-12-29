#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Menu/MapSwitchButton.hpp"

void MapSwitchButton::executePush()
{
    if ((mTouchArea->mFlags & 8) == 0) {
        mPushAnim.finish();
        mStateMachine.change(cState_Pop);
    }
}
