#include "Hud/CounterDisplayStates.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool MenuMgr::isItemTutorialClosed()
{
    CounterDisplay* counterDisplay = mCounterDisplay;
    if (counterDisplay) {
        if ((counterDisplay->mFlags & 4) == 0) {
            LayoutWindow* window = mBottomSlot.mWindow;
            if (!window || ((u8)window->mState == 0 && (u8)window->mNextState == 0) || (u16)mBottomSlot.mIndex != 0) return true;
        }
        return false;
    }
    return true;
}

bool MenuMgr::isCollectMenuActive()
{
    s32 v;
    if ((u16)mBottomSlot.mIndex == 3) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0) && field<u8>(window, 0x7C) == 0) {
            v = 1;
            return v;
        }
    }
    v = 0;
    return v;
}
