#include "Layout/LayoutWindow.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool MenuMgr::isKinStaWindowReady()
{
    s32 window;
    s16 index = mBottomSlot.mIndex;
    if (index == 4 || index == 5) {
        window = (s32)mBottomSlot.mWindow;
        if (window == 0) return window;
        if (field<u8>(window, 0xD) != 3 || field<u8>(window, 0xE) != 3) return false;
    }
    window = 1;
    return window;
}

bool MenuMgr::isKinStaWindowClosed()
{
    s32 v;
    s16 index = mBottomSlot.mIndex;
    if (index == 4 || index == 5) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}
