#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Menu/ItemSliderTypes.hpp"

void ItemSlider::executeOpen()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_Idle);
}

void ItemSlider::executePush()
{
    if ((mTouchArea->mFlags & 8) != 0) return;
    mStateMachine.change(cState_Idle);
}
