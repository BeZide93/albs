#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MenuMgr::closeWarpPointArrows()
{
    if (func_0058DEF4() != 0 && (u16)mTopSlot.mIndex == 3) {
        LayoutWindow* window = mTopSlot.mWindow;
        if (window) field<u8>(window, 0x280) = 1;
    }
}
