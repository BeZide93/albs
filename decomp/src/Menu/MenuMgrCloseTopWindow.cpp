#include "Layout/LayoutWindow.hpp"
#include "Menu/MenuMgr.hpp"

void MenuMgr::closeTopWindow()
{
    LayoutWindow* window = mTopSlot.mWindow;
    if (!window) return;
    window->requestClose();
}
