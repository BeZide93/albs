#include "Menu/MenuMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "Types.hpp"

void MenuMgr::startSaveIcon(u8 loopNum)
{
    MessageWindow* window = mMessageSlot.mWindow;
    if (!window) return;
    window->startSaveIcon(loopNum);
}
