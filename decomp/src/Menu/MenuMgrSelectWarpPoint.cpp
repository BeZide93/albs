#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Whether the upper screen shows the name of a warp point and can be closed; also true where no name is shown.
bool MenuMgr::isWarpPointReady()
{
    if (func_0058DEF4() != 0 && (u16)mTopSlot.mIndex == 3) {
        LayoutWindow* window = mTopSlot.mWindow;
        if (window) {
            if ((u8)window->mState == 3 && (u8)window->mNextState == 3) {
                s8 v2 = field<s8>(window, 0x78);
                if (v2 == 0 || v2 == 2 || v2 == 1) return true;
            }
            return false;
        }
    }
    return true;
}
