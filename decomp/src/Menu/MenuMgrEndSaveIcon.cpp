#include "Menu/MenuMgr.hpp"
#include "Message/MessageWindow.hpp"

void MenuMgr::endSaveIcon()
{
    MessageWindow* window = mMessageSlot.mWindow;
    if (!window) return;
    window->endSaveIcon();
}
