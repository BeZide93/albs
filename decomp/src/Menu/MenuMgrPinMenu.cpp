#include "Menu/MenuMgr.hpp"
#include "Menu/PinMenuWindow.hpp"
#include "Types.hpp"

bool MenuMgr::isPinMenuClosed()
{
    PinMenuWindow* pinMenuWindow = mPinMenuWindow;
    return pinMenuWindow && ((u8)pinMenuWindow->mState != 0 || (u8)pinMenuWindow->mNextState != 0) ? 0 : 1;
}
