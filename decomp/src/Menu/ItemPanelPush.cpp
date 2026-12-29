#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Menu/ItemPanelTypes.hpp"

void ItemPanel::executePush()
{
    if ((mTouchArea->mFlags & 8) != 0) return;
    mStateMachine.change(cState_Idle);
}
