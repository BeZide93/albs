#include "Menu/MenuMgrWipe.hpp"

#include "Layout/Wipe.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "Types.hpp"

bool MenuMgr::isWipeClosed()
{
    Wipe* wipe = mWipe;
    return (u8)wipe->mState != 3 || (u8)wipe->mNextState != 3 ? 0 : 1;
}

bool MenuMgr::isMessageClosed()
{
    MessageWindow* window = mMessageSlot.mWindow;
    return window && ((u8)window->mState != 0 || (u8)window->mNextState != 0) ? 0 : 1;
}
