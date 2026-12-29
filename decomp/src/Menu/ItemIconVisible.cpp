#include "Layout/ItemIconTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool ItemIcon::isItemVisible()
{
    s32 isVisible = (s32)mItemPane;
    s32 pane = isVisible;
    if (pane != 0) {
        isVisible = field<u8>(isVisible, 0x44) & 1;
        if (isVisible != 0) isVisible = 1;
    }
    return isVisible;
}
