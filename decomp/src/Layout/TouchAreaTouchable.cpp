#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Types.hpp"

bool TouchArea::canBeTouched()
{
    LayoutWidget* widget = mWidget;
    return (u8)widget->mState == 3 && (u8)widget->mNextState == 3 && (mFlags & 1) == 0 ? 1 : 0;
}
