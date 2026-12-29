#include "Menu/MenuMgrCollectMenu.hpp"

#include "Layout/LayoutWindow.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool MenuMgr::isCollectMenuShown()
{
    s32 window;
    if ((u16)mBottomSlot.mIndex == 3) {
        window = (s32)mBottomSlot.mWindow;
        if (window == 0) return window;
        if (field<u8>(window, 0xD) != 3 || field<u8>(window, 0xE) != 3) return false;
    }
    window = 1;
    return window;
}

bool MenuMgr::isCollectMenuClosed()
{
    s32 v;
    if ((u16)mBottomSlot.mIndex == 3) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}

bool MenuMgr::isMessageDone()
{
    MessageWindow* window = mMessageSlot.mWindow;
    if (window) window = (u8)window->mStateMachine.mState == 4 ? (MessageWindow*)1 : NULL;
    return (s32)window;
}
